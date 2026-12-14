"""Giao thức trao đổi file đơn giản trên socket TCP.

Mỗi thông điệp điều khiển là một dòng UTF-8 kết thúc bằng ký tự xuống dòng.
Dữ liệu file được gửi ngay sau thông điệp dưới dạng byte thô, độ dài đã khai trước.

Máy khách gửi: LIST, UPLOAD <tên> <kích thước>, DOWNLOAD <tên>, QUIT.
Máy chủ trả lời bằng một dòng bắt đầu bằng OK, READY, BYE hoặc ERR.
"""

import os

CHUNK_SIZE = 64 * 1024
MAX_LINE = 4096
MAX_FILE_SIZE = 2 * 1024 * 1024 * 1024  # 2 GiB, tránh bị ghi lấp đầy đĩa.


class ProtocolError(Exception):
    """Luồng giao thức không đúng như mong đợi."""


def send_line(sock, text):
    """Gửi một dòng điều khiển, luôn kết thúc bằng đúng một ký tự xuống dòng."""
    if "\n" in text or "\r" in text:
        raise ValueError("dòng giao thức không được chứa ký tự xuống dòng")
    sock.sendall(text.encode("utf-8") + b"\n")


def recv_line(sock):
    """Đọc một dòng điều khiển, trả về None nếu kết nối đóng ngay khi chưa có byte nào."""
    buf = b""
    while not buf.endswith(b"\n"):
        byte = sock.recv(1)
        if not byte:
            if not buf:
                return None
            raise ProtocolError("kết nối bị đóng giữa dòng điều khiển")
        buf += byte
        if len(buf) > MAX_LINE:
            raise ProtocolError("dòng điều khiển quá dài")
    return buf[:-1].decode("utf-8", errors="replace")


def send_stream(sock, reader, size):
    """Gửi đúng size byte đọc từ reader, không nạp cả file vào bộ nhớ."""
    while size > 0:
        chunk = reader.read(min(CHUNK_SIZE, size))
        if not chunk:
            raise ProtocolError("file nguồn ngắn hơn kích thước đã khai báo")
        sock.sendall(chunk)
        size -= len(chunk)


def recv_to_stream(sock, writer, size):
    """Nhận đúng size byte và ghi dần xuống writer."""
    while size > 0:
        chunk = sock.recv(min(CHUNK_SIZE, size))
        if not chunk:
            raise ProtocolError("kết nối bị đóng khi đang nhận dữ liệu")
        writer.write(chunk)
        size -= len(chunk)


def safe_name(name):
    """Chỉ chấp nhận tên thuần trong một thư mục, chặn đường dẫn như ../."""
    name = name.strip()
    if (not name or name in (".", "..") or len(name) > 255
            or os.path.basename(name) != name or "\x00" in name):
        raise ValueError("tên file không hợp lệ")
    return name


def unique_path(directory, name):
    """Trả về đường dẫn chưa tồn tại, thêm .1, .2, ... nếu tên đã có."""
    stem, ext = os.path.splitext(name)
    path = os.path.join(directory, name)
    index = 0
    while os.path.exists(path):
        index += 1
        path = os.path.join(directory, f"{stem}.{index}{ext}")
    return path


def human_size(size):
    """Đổi số byte thành chuỗi dễ đọc."""
    for unit in ("B", "KiB", "MiB"):
        if size < 1024:
            return f"{size} {unit}" if unit == "B" else f"{size:.1f} {unit}"
        size /= 1024
    return f"{size:.1f} GiB"
