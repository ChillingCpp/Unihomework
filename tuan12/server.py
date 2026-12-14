"""Máy chủ nhận và gửi file qua socket TCP.

Chạy:
    python server.py
    python server.py --host 0.0.0.0 --port 5000 --dir server_files
"""

import argparse
import os
import socket
import threading

from protocol import CHUNK_SIZE, MAX_FILE_SIZE, safe_name, send_line


def list_files(folder):
    """Trả về danh sách (tên, kích thước) của các file thường trong thư mục."""
    files = []
    for name in sorted(os.listdir(folder)):
        path = os.path.join(folder, name)
        if os.path.isfile(path):
            files.append((name, os.path.getsize(path)))
    return files


def upload(conn, reader, folder, rest):
    """Nhận một file do máy khách gửi lên, ghi vào file tạm rồi đổi tên."""
    name, _, size = rest.rpartition(" ")
    try:
        name = safe_name(name)
        size = int(size)
        if not 0 <= size <= MAX_FILE_SIZE:
            raise ValueError
    except ValueError:
        return send_line(conn, "ERR tên file hoặc kích thước không hợp lệ")

    target = os.path.join(folder, name)
    temp = target + ".part"
    try:
        with open(temp, "wb") as out:
            # Chỉ báo READY sau khi mở được file, để máy khách không gửi vô ích.
            send_line(conn, "READY")
            left = size
            while left:
                chunk = reader.read(min(CHUNK_SIZE, left))
                if not chunk:
                    raise ConnectionError("kết nối bị đóng khi đang nhận file")
                out.write(chunk)
                left -= len(chunk)
        os.replace(temp, target)
        send_line(conn, "OK")
    except BaseException:
        if os.path.exists(temp):
            os.remove(temp)
        raise


def download(conn, folder, name):
    """Gửi một file cho máy khách."""
    try:
        name = safe_name(name)
    except ValueError:
        return send_line(conn, "ERR tên file không hợp lệ")

    path = os.path.join(folder, name)
    if not os.path.isfile(path):
        return send_line(conn, "ERR không tìm thấy file trên máy chủ")

    send_line(conn, f"OK {os.path.getsize(path)}")
    with open(path, "rb") as src:
        while chunk := src.read(CHUNK_SIZE):
            conn.sendall(chunk)


def handle(conn, folder):
    """Phục vụ một kết nối cho đến khi máy khách đóng hoặc gửi QUIT."""
    reader = conn.makefile("rb")
    try:
        for raw in reader:
            command, _, rest = raw.decode("utf-8", "replace").strip().partition(" ")
            command = command.upper()
            if command == "LIST":
                files = list_files(folder)
                send_line(conn, f"OK {len(files)}")
                for name, size in files:
                    send_line(conn, f"FILE {name} {size}")
            elif command == "UPLOAD":
                upload(conn, reader, folder, rest.strip())
            elif command == "DOWNLOAD":
                download(conn, folder, rest.strip())
            elif command == "QUIT":
                send_line(conn, "BYE")
                break
            elif command:
                send_line(conn, "ERR lệnh không được hỗ trợ")
    finally:
        reader.close()


def serve(conn, addr, folder):
    """Chạy trong một luồng riêng cho mỗi kết nối."""
    try:
        with conn:
            handle(conn, folder)
    except Exception as exc:
        print(f"[{addr[0]}:{addr[1]}] {exc}", flush=True)


def main():
    parser = argparse.ArgumentParser(description="Máy chủ trao đổi file qua socket TCP")
    parser.add_argument("--host", default="0.0.0.0", help="địa chỉ lắng nghe")
    parser.add_argument("--port", type=int, default=5000, help="cổng lắng nghe")
    parser.add_argument("--dir", default="server_files", help="thư mục lưu file")
    args = parser.parse_args()

    folder = os.path.abspath(args.dir)
    os.makedirs(folder, exist_ok=True)

    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as server:
        server.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        server.bind((args.host, args.port))
        server.listen(5)
        print(
            f"Máy chủ đang nghe tại {args.host}:{args.port}, thư mục: {folder}",
            flush=True,
        )
        try:
            while True:
                conn, addr = server.accept()
                threading.Thread(
                    target=serve, args=(conn, addr, folder), daemon=True
                ).start()
        except KeyboardInterrupt:
            print("Dừng máy chủ", flush=True)


if __name__ == "__main__":
    main()
