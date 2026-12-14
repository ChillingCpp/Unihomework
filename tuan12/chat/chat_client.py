"""Máy khách trò chuyện văn bản.

Luồng chính đọc bàn phím và gửi thông điệp; một luồng phụ nhận thông điệp
từ máy chủ để hiển thị ngay, không phải chờ người dùng gõ xong.

Lưu ý: khi luồng phụ đang in trong lúc người dùng gõ dở một câu, dòng đang gõ
có thể bị xô lệch trên màn hình. Đây là giới hạn của giao diện dòng lệnh
đơn giản; nhấn Enter để tiếp tục.
"""

import argparse
import socket
import sys
import threading

from chat_protocol import MAX_LINE, ChatError, LineReader, clean_name, send_line

DEFAULT_PORT = 5050
CONNECT_TIMEOUT = 10.0


def show(line):
    """Hiển thị một dòng máy chủ gửi về theo tiền tố."""
    kind, _, body = line.partition(" ")
    if kind == "MSG":
        who, _, text = body.partition(" ")
        print(f"{who}: {text}", flush=True)
    elif kind == "PRIV":
        who, _, text = body.partition(" ")
        print(f"[riêng] {who}: {text}", flush=True)
    elif kind == "SYS":
        print(f"* {body}", flush=True)
    elif kind == "OK":
        print(f"* {body}", flush=True)
    elif kind == "ERR":
        print(f"! {body}", flush=True)
    elif kind == "USER":
        print(f"  - {body}", flush=True)
    elif kind == "USERS":
        print(f"Đang có {body} người:", flush=True)
    elif kind == "BYE":
        print(f"* {body}", flush=True)
    else:
        print(line, flush=True)


def receiver(sock, reader, stop):
    """Nhận liên tục cho tới khi máy chủ đóng kết nối."""
    try:
        while not stop.is_set():
            line = reader.read_line()
            if line is None:
                print("\n* máy chủ đã đóng kết nối", flush=True)
                break
            show(line)
            if line.startswith("BYE"):
                break
    except ChatError as exc:
        print(f"\n! {exc}", flush=True)
    except OSError:
        print("\n* mất kết nối với máy chủ", flush=True)
    finally:
        stop.set()


def main():
    if hasattr(sys.stdout, "reconfigure"):
        sys.stdout.reconfigure(encoding="utf-8", errors="replace")
    parser = argparse.ArgumentParser(description="Máy khách trò chuyện văn bản")
    parser.add_argument("--host", default="127.0.0.1", help="địa chỉ máy chủ")
    parser.add_argument("--port", type=int, default=DEFAULT_PORT, help="cổng máy chủ")
    parser.add_argument("--name", default="", help="tên hiển thị, bỏ trống để nhập sau")
    args = parser.parse_args()

    try:
        sock = socket.create_connection((args.host, args.port), timeout=CONNECT_TIMEOUT)
    except OSError as exc:
        print(f"Không kết nối được tới {args.host}:{args.port}: {exc}", file=sys.stderr)
        return 1
    sock.settimeout(None)

    name = clean_name(args.name) if args.name else None
    while name is None:
        try:
            typed = clean_name(input("Tên hiển thị: "))
        except (EOFError, KeyboardInterrupt):
            print("\nkhông có tên, thoát", file=sys.stderr)
            return 1
        if typed is None:
            print("Tên không hợp lệ: cần 1 đến 32 ký tự, không dấu cách, không / \\.")
            continue
        name = typed

    reader = LineReader(sock)
    try:
        send_line(sock, name)
        answer = reader.read_line()
        if answer is None:
            print("máy chủ đóng kết nối ngay sau khi nhận tên", file=sys.stderr)
            return 1
        if answer.startswith("ERR"):
            print(answer[4:], file=sys.stderr)
            return 1
        show(answer)
    except (ChatError, OSError) as exc:
        print(f"lỗi khi đăng nhập: {exc}", file=sys.stderr)
        return 1

    stop = threading.Event()
    threading.Thread(target=receiver, args=(sock, reader, stop), daemon=True).start()
    print("Gõ /help để xem lệnh, /quit để thoát.")
    try:
        while not stop.is_set():
            try:
                text = input()
            except EOFError:
                text = "/quit"
            if len(text) > MAX_LINE:
                print("! thông điệp quá dài, tối đa", MAX_LINE, "byte")
                continue
            try:
                send_line(sock, text)
            except OSError:
                print("* mất kết nối với máy chủ", flush=True)
                break
            if text.strip().lower() in ("/quit", "/exit"):
                # Chờ một chút để luồng nhận kịp in lời tạm biệt của máy chủ.
                stop.wait(1.0)
                break
    except KeyboardInterrupt:
        try:
            send_line(sock, "/quit")
        except OSError:
            pass
        stop.wait(1.0)
    finally:
        stop.set()
        try:
            sock.close()
        except OSError:
            pass
    return 0


if __name__ == "__main__":
    sys.exit(main())
