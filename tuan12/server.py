"""Máy chủ gửi nhận file qua socket TCP.

Chạy: python server.py [--host 0.0.0.0] [--port 5000] [--dir server_files]
"""

import argparse
import os
import socket
import threading

from protocol import CHUNK_SIZE, MAX_FILE_SIZE, safe_name, send_line


def handle(conn, addr, folder):
    """Phục vụ một kết nối: LIST, UPLOAD, DOWNLOAD, QUIT."""
    try:
        with conn, conn.makefile("rb") as reader:
            for raw in reader:
                command, _, rest = raw.decode("utf-8", "replace").strip().partition(" ")
                command, rest = command.upper(), rest.strip()

                if command == "LIST":
                    files = []
                    for name in sorted(os.listdir(folder)):
                        path = os.path.join(folder, name)
                        if os.path.isfile(path):
                            files.append((name, os.path.getsize(path)))
                    send_line(conn, f"OK {len(files)}")
                    for name, size in files:
                        send_line(conn, f"FILE {name} {size}")

                elif command == "UPLOAD":
                    upload(conn, reader, folder, rest)

                elif command == "DOWNLOAD":
                    download(conn, folder, rest)

                elif command == "QUIT":
                    send_line(conn, "BYE")
                    break

                elif command:
                    send_line(conn, "ERR lệnh không được hỗ trợ")

    except Exception as exc:
        print(f"[{addr[0]}:{addr[1]}] {exc}", flush=True)


def upload(conn, reader, folder, rest):
    """Nhận file vào <tên>.part, xong thì đổi thành tên thật."""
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
            send_line(conn, "READY")          # chỉ báo sau khi mở được file
            while size:
                chunk = reader.read1(min(CHUNK_SIZE, size))
                if not chunk:
                    raise ConnectionError("kết nối đóng giữa file")
                out.write(chunk)
                size -= len(chunk)
        os.replace(temp, target)
        send_line(conn, "OK")
    except BaseException:
        if os.path.exists(temp):
            os.remove(temp)
        raise


def download(conn, folder, name):
    """Gửi một file cho máy khách."""
    try:
        path = os.path.join(folder, safe_name(name))
    except ValueError:
        return send_line(conn, "ERR tên file không hợp lệ")
    if not os.path.isfile(path):
        return send_line(conn, "ERR không tìm thấy file trên máy chủ")

    send_line(conn, f"OK {os.path.getsize(path)}")
    with open(path, "rb") as src:
        while chunk := src.read(CHUNK_SIZE):
            conn.sendall(chunk)


def main():
    parser = argparse.ArgumentParser(description="Máy chủ trao đổi file qua socket TCP")
    parser.add_argument("--host", default="0.0.0.0")
    parser.add_argument("--port", type=int, default=5000)
    parser.add_argument("--dir", default="server_files")
    args = parser.parse_args()

    folder = os.path.abspath(args.dir)
    os.makedirs(folder, exist_ok=True)

    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as server:
        server.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        server.bind((args.host, args.port))
        server.listen(5)
        print(f"Máy chủ nghe tại {args.host}:{args.port}, thư mục: {folder}", flush=True)
        try:
            while True:
                conn, addr = server.accept()
                threading.Thread(target=handle, args=(conn, addr, folder), daemon=True).start()
        except KeyboardInterrupt:
            print("Dừng máy chủ", flush=True)


if __name__ == "__main__":
    main()
