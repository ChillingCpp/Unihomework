"""Máy khách gửi và nhận file qua socket TCP.

Chạy: python client.py [--host 127.0.0.1] [--port 5000] [--dir client_files]
Trong phiên: list, upload <đường dẫn>, download <tên>, help, quit
"""

import argparse
import os
import socket

import protocol

HELP = """list                 xem danh sách file trên máy chủ
upload <đường dẫn>   gửi một file lên máy chủ
download <tên>       tải một file từ máy chủ
help                 in hướng dẫn này
quit                 thoát"""


def reply(sock):
    """Đọc một dòng phản hồi, báo lỗi nếu máy chủ đã đóng kết nối."""
    line = protocol.recv_line(sock)
    if line is None:
        raise ConnectionError("máy chủ đã đóng kết nối")
    return line


def do_list(sock):
    protocol.send_line(sock, "LIST")
    answer = reply(sock)
    if answer.startswith("ERR"):
        print(f"Máy chủ báo lỗi: {answer[3:].strip()}")
        return

    count = int(answer[3:])
    if count == 0:
        print("Máy chủ chưa có file nào.")
        return

    print(f"{count} file trên máy chủ:")
    total = 0
    for _ in range(count):
        name, _, size_text = reply(sock)[5:].rpartition(" ")
        size = int(size_text)
        total += size
        print(f"  {protocol.human_size(size):>10}  {name}")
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

    answer = reply(sock)
    if answer.startswith("ERR"):
        print(f"Máy chủ từ chối: {answer[3:].strip()}")
        return
    if answer != "READY":
        raise protocol.ProtocolError(f"phản hồi không mong đợi: {answer}")

    with open(path, "rb") as src:
        protocol.send_stream(sock, src, size)

    result = reply(sock)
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
    answer = reply(sock)
    if answer.startswith("ERR"):
        print(f"Máy chủ báo lỗi: {answer[3:].strip()}")
        return

    size = int(answer[3:])
    target = protocol.unique_path(directory, name)
    temp = target + ".part"
    try:
        with open(temp, "wb") as out:
            protocol.recv_to_stream(sock, out, size)
        os.replace(temp, target)
    except BaseException:
        if os.path.exists(temp):
            os.remove(temp)
        raise

    print(f"Đã tải {name} ({protocol.human_size(size)}) -> {target}")


def repl(sock, directory):
    print(HELP)
    while True:
        try:
            line = input("> ").strip()
        except (EOFError, KeyboardInterrupt):
            print()
            break
        if not line:
            continue

        command, _, argument = line.partition(" ")
        command, argument = command.lower(), argument.strip()
        if command in ("quit", "exit"):
            break
        if command in ("help", "?"):
            print(HELP)
        elif command == "list":
            do_list(sock)
        elif command == "upload" and argument:
            do_upload(sock, argument)
        elif command == "download" and argument:
            do_download(sock, argument, directory)
        elif command in ("upload", "download"):
            print(f"Thiếu tham số: {command} <{'đường dẫn' if command == 'upload' else 'tên'}>")
        else:
            print(f"Không hiểu lệnh '{command}'. Gõ help để xem hướng dẫn.")

    try:
        protocol.send_line(sock, "QUIT")
        reply(sock)
    except (OSError, protocol.ProtocolError, ConnectionError):
        pass


def main():
    parser = argparse.ArgumentParser(description="Máy khách trao đổi file qua socket TCP")
    parser.add_argument("--host", default="127.0.0.1")
    parser.add_argument("--port", type=int, default=5000)
    parser.add_argument("--dir", default="client_files")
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
