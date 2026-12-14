"""Máy chủ trò chuyện văn bản.

Mô hình: TCP, mỗi kết nối một luồng riêng. Máy chủ giữ danh sách người đang
kết nối, chuyển tiếp thông điệp cho mọi người và hỗ trợ vài lệnh đơn giản.
Giao thức được mô tả trong chat_protocol.py.
"""

import argparse
import os
import socket
import sys
import threading
import time

from chat_protocol import ChatError, LineReader, clean_name, send_line

BACKLOG = 16
DEFAULT_PORT = 5050


def log(text):
    """In một dòng nhật ký có thời gian."""
    print(time.strftime("[%H:%M:%S]"), text, flush=True)


class ChatServer:
    """Trạng thái dùng chung của máy chủ."""

    def __init__(self):
        self.clients = {}  # socket -> tên hiển thị
        self.lock = threading.Lock()

    def names(self):
        with self.lock:
            return list(self.clients.values())

    def broadcast_line(self, line, exclude=None):
        """Gửi nguyên một dòng cho mọi người, bỏ qua kết nối `exclude` nếu có."""
        data = (line + "\n").encode("utf-8")
        with self.lock:
            targets = [sock for sock in self.clients if sock is not exclude]
        for sock in targets:
            try:
                sock.sendall(data)
            except OSError:
                pass  # Luồng phụ trách kết nối đó sẽ tự dọn dẹp.

    def broadcast(self, text, exclude=None):
        """Gửi một thông báo hệ thống cho mọi người."""
        self.broadcast_line("SYS " + text, exclude)

    def handle_client(self, conn, addr):
        reader = LineReader(conn)
        name = None
        try:
            raw = reader.read_line()
            if raw is None:
                return
            name = clean_name(raw)
            if name is None:
                send_line(conn, "ERR tên không hợp lệ")
                return
            with self.lock:
                taken = any(existing.lower() == name.lower() for existing in self.clients.values())
                if not taken:
                    self.clients[conn] = name
            if taken:
                send_line(conn, "ERR tên đã được dùng")
                return
            send_line(conn, "OK chào " + name)
            log(f"{name} ({addr[0]}:{addr[1]}) đã tham gia")
            self.broadcast(f"{name} đã tham gia", exclude=conn)
            while True:
                line = reader.read_line()
                if line is None:
                    break
                if not self.dispatch(conn, name, line):
                    break
        except ChatError as exc:
            self.try_send(conn, "ERR " + str(exc))
        except OSError as exc:
            log(f"lỗi kết nối với {name or addr[0]}: {exc}")
        finally:
            with self.lock:
                left = self.clients.pop(conn, None)
            if left is not None:
                log(f"{left} đã rời đi")
                self.broadcast(f"{left} đã rời đi")
            try:
                conn.close()
            except OSError:
                pass

    def dispatch(self, conn, name, line):
        """Xử lý một dòng máy khách gửi lên. Trả về False nếu cần đóng kết nối."""
        text = line.strip()
        if not text:
            return True
        if not text.startswith("/"):
            self.broadcast_line(f"MSG {name} {text}")
            return True
        parts = text.split(maxsplit=2)
        command = parts[0].lower()
        if command in ("/quit", "/exit"):
            send_line(conn, "BYE tạm biệt")
            return False
        if command == "/users":
            current = self.names()
            send_line(conn, f"USERS {len(current)}")
            for item in sorted(current):
                send_line(conn, "USER " + item)
            return True
        if command == "/msg" and len(parts) >= 3:
            target, body = parts[1], parts[2]
            with self.lock:
                destination = next(
                    (sock for sock, who in self.clients.items() if who.lower() == target.lower()),
                    None,
                )
            if destination is None:
                send_line(conn, f"ERR không có người tên {target}")
            else:
                self.try_send(destination, f"PRIV {name} {body}")
            return True
        if command == "/help":
            send_line(conn, "SYS gõ văn bản để gửi cho mọi người")
            send_line(conn, "SYS /users xem danh sách, /msg <tên> <nội dung> gửi riêng")
            send_line(conn, "SYS /quit thoát")
            return True
        send_line(conn, "ERR lệnh không được hỗ trợ, /help để xem hướng dẫn")
        return True

    @staticmethod
    def try_send(conn, text):
        try:
            send_line(conn, text)
        except OSError:
            pass


def serve(host, port):
    server = ChatServer()
    listener = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    if os.name == "nt":
        # Trên Windows, SO_REUSEADDR cho phép chiếm cổng đang được dùng.
        # Dùng cờ loại trừ để việc mở trùng cổng bị báo lỗi rõ ràng.
        if hasattr(socket, "SO_EXCLUSIVEADDRUSE"):
            listener.setsockopt(socket.SOL_SOCKET, socket.SO_EXCLUSIVEADDRUSE, 1)
    else:
        listener.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    listener.bind((host, port))
    listener.listen(BACKLOG)
    log(f"đang lắng nghe trên {host}:{port}")
    try:
        while True:
            conn, addr = listener.accept()
            threading.Thread(
                target=server.handle_client,
                args=(conn, addr),
                daemon=True,
            ).start()
    except KeyboardInterrupt:
        log("nhận tín hiệu dừng")
    finally:
        listener.close()


def main():
    parser = argparse.ArgumentParser(description="Máy chủ trò chuyện văn bản đơn giản")
    parser.add_argument("--host", default="0.0.0.0", help="địa chỉ lắng nghe")
    parser.add_argument("--port", type=int, default=DEFAULT_PORT, help="cổng lắng nghe")
    args = parser.parse_args()
    if not 0 < args.port < 65536:
        parser.error("cổng phải nằm trong khoảng 1 đến 65535")
    try:
        serve(args.host, args.port)
    except OSError as exc:
        print("Không mở được cổng:", exc, file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
