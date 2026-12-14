"""Máy khách gửi và nhận file qua socket TCP.

Chạy:
    python client.py
    python client.py --host 192.168.1.10 --port 5000 --dir client_files

Trong phiên làm việc:

    list                 xem danh sách file trên máy chủ
    upload <đường dẫn>   gửi một file lên máy chủ
    download <tên>       tải một file từ máy chủ
    help                 in hướng dẫn
    quit                 thoát
"""

import argparse
import os
import socket

import protocol

HELP_TEXT = """Các lệnh:
  list                 xem danh sách file trên máy chủ
  upload <đường dẫn>   gửi một file lên máy chủ
  download <tên>       tải một file từ máy chủ
  help                 in hướng dẫn này
  quit                 thoát"""


def recv_reply(sock):
    """Đọc một dòng phản hồi của máy chủ, báo lỗi nếu kết nối đã đóng."""
    line = protocol.recv_line(sock)
    if line is None:
        raise ConnectionError("Máy chủ đã đóng kết nối")
    return line


def do_list(sock):
    protocol.send_line(sock, "LIST")
    reply = recv_reply(sock)
    if reply.startswith("ERR"):
        print(f"Máy chủ báo lỗi: {reply[3:].strip()}")
        return
    if not reply.startswith("OK "):
        raise protocol.ProtocolError(f"Phản hồi không mong đợi: {reply}")

    count = int(reply[3:])
    if count == 0:
        print("Máy chủ chưa có file nào.")
        return

    print(f"{count} file trên máy chủ:")
    total = 0
    for _ in range(count):
        line = recv_reply(sock)
        body = line[5:] if line.startswith("FILE ") else ""
        name, _, size_text = body.rpartition(" ")
        size = int(size_text)
        total += size
        print(f"  {protocol.human_size(size):>10}  {name}")
    print(f"  {'':>10}  ------")
    print(f"  {protocol.human_size(total):>10}  tổng cộng")


def do_upload(sock, path):
    # Cho phép dán đường dẫn kèm dấu nháy như "Copy as path" của Windows.
    path = path.strip().strip('"').strip("'")
    if not os.path.isfile(path):
        print(f"Không tìm thấy file: {path}")
        return

    name = os.path.basename(path)
    size = os.path.getsize(path)
    protocol.send_line(sock, f"UPLOAD {name} {size}")

    reply = recv_reply(sock)
    if reply.startswith("ERR"):
        print(f"Máy chủ từ chối: {reply[3:].strip()}")
        return
    if reply != "READY":
        raise protocol.ProtocolError(f"Phản hồi không mong đợi: {reply}")

    with open(path, "rb") as reader:
        protocol.send_stream(sock, reader, size)

    result = recv_reply(sock)
    if result.startswith("OK"):
        print(f"Đã gửi {name} ({protocol.human_size(size)})")
    else:
        print(f"Máy chủ báo lỗi: {result[3:].strip()}")


def do_download(sock, name, directory):
    try:
        name = protocol.safe_name(name)
    except ValueError as exc:
        print(f"Tên file không hợp lệ: {exc}")
        return

    protocol.send_line(sock, f"DOWNLOAD {name}")
    reply = recv_reply(sock)
    if reply.startswith("ERR"):
        print(f"Máy chủ báo lỗi: {reply[3:].strip()}")
        return
    if not reply.startswith("OK "):
        raise protocol.ProtocolError(f"Phản hồi không mong đợi: {reply}")

    size = int(reply[3:])
    target = protocol.unique_path(directory, name)
    temp = target + ".part"
    try:
        with open(temp, "wb") as writer:
            protocol.recv_to_stream(sock, writer, size)
        os.replace(temp, target)
    except BaseException:
        try:
            os.remove(temp)
        except OSError:
            pass
        raise

    print(f"Đã tải {name} ({protocol.human_size(size)}) -> {target}")


def repl(sock, directory):
    print(HELP_TEXT)
    while True:
        try:
            line = input("> ").strip()
        except (EOFError, KeyboardInterrupt):
            print()
            line = "quit"

        if not line:
            continue
        command, _, argument = line.partition(" ")
        command = command.lower()
        argument = argument.strip()

        if command in ("quit", "exit"):
            try:
                protocol.send_line(sock, "QUIT")
                recv_reply(sock)
            except (OSError, ConnectionError):
                pass
            return
        if command in ("help", "?"):
            print(HELP_TEXT)
        elif command == "list":
            do_list(sock)
        elif command == "upload":
            if not argument:
                print("Cần đường dẫn file: upload <đường dẫn>")
            else:
                do_upload(sock, argument)
        elif command == "download":
            if not argument:
                print("Cần tên file: download <tên>")
            else:
                do_download(sock, argument, directory)
        else:
            print(f"Không hiểu lệnh '{command}'. Gõ help để xem hướng dẫn.")


def main():
    parser = argparse.ArgumentParser(description="Máy khách trao đổi file qua socket TCP")
    parser.add_argument("--host", default="127.0.0.1", help="địa chỉ máy chủ")
    parser.add_argument("--port", type=int, default=5000, help="cổng máy chủ")
    parser.add_argument("--dir", default="client_files", help="thư mục nhận file")
    args = parser.parse_args()

    directory = os.path.abspath(args.dir)
    os.makedirs(directory, exist_ok=True)

    try:
        sock = socket.create_connection((args.host, args.port), timeout=10)
    except OSError as exc:
        print(f"Không kết nối được tới {args.host}:{args.port}: {exc}")
        return 1

    print(f"Đã kết nối tới {args.host}:{args.port}, thư mục nhận file: {directory}")
    sock.settimeout(None)
    try:
        with sock:
            repl(sock, directory)
    except (OSError, protocol.ProtocolError) as exc:
        print(f"Mất kết nối: {exc}")
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
