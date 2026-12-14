"""Giao thức trao đổi file đơn giản trên socket TCP.

Thông điệp điều khiển là một dòng văn bản UTF-8 kết thúc bằng ký tự xuống dòng.
Dữ liệu file được gửi ngay sau thông điệp điều khiển dưới dạng byte thô.

Các lệnh do máy khách gửi:

    LIST                          liệt kê file trên máy chủ
    UPLOAD <tên> <kích thước>     gửi một file lên máy chủ
    DOWNLOAD <tên>                tải một file từ máy chủ
    QUIT                          đóng phiên

Máy chủ trả lời bằng một dòng bắt đầu bằng OK, READY, BYE hoặc ERR.
"""

import os

CHUNK_SIZE = 64 * 1024
MAX_LINE = 4096
MAX_FILE_SIZE = 2 * 1024 * 1024 * 1024  # 2 GiB, giới hạn để tránh lấp đầy đĩa.


class ProtocolError(Exception):
    """Lỗi xảy ra khi luồng giao thức không đúng như mong đợi."""


def send_line(sock, text):
    """Gửi một dòng điều khiển, luôn kết thúc bằng đúng một ký tự xuống dòng."""
    if "\n" in text or "\r" in text:
        raise ValueError("Dòng giao thức không được chứa ký tự xuống dòng")
    sock.sendall(text.encode("utf-8") + b"\n")


def recv_line(sock):
    """Đọc một dòng điều khiển.

    Trả về None nếu phía kia đóng kết nối ngay trước khi gửi byte nào.
    """
    buf = bytearray()
    while True:
        ch = sock.recv(1)
        if not ch:
            if not buf:
                return None
            raise ProtocolError("Kết nối bị đóng giữa dòng điều khiển")
        if ch == b"\n":
            return buf.decode("utf-8", errors="replace")
        buf += ch
        if len(buf) > MAX_LINE:
            raise ProtocolError("Dòng điều khiển quá dài")


def recv_exact(sock, size):
    """Nhận đúng size byte; tự lặp vì recv() có thể trả về ít hơn yêu cầu."""
    if size < 0:
        raise ValueError("Kích thước không hợp lệ")
    data = bytearray()
    while len(data) < size:
        chunk = sock.recv(min(CHUNK_SIZE, size - len(data)))
        if not chunk:
            raise ProtocolError("Kết nối bị đóng khi đang nhận dữ liệu")
        data += chunk
    return bytes(data)


def send_stream(sock, reader, size):
    """Gửi đúng size byte đọc từ reader (đối tượng có phương thức read)."""
    remaining = size
    while remaining > 0:
        chunk = reader.read(min(CHUNK_SIZE, remaining))
        if not chunk:
            raise ProtocolError("Tệp nguồn ngắn hơn kích thước đã khai báo")
        sock.sendall(chunk)
        remaining -= len(chunk)


def recv_to_stream(sock, writer, size):
    """Nhận đúng size byte và ghi dần xuống writer, không giữ cả file trong RAM."""
    remaining = size
    while remaining > 0:
        chunk = sock.recv(min(CHUNK_SIZE, remaining))
        if not chunk:
            raise ProtocolError("Kết nối bị đóng khi đang nhận dữ liệu")
        writer.write(chunk)
        remaining -= len(chunk)


def safe_name(name):
    """Chuẩn hoá tên file do phía kia gửi tới.

    Chỉ chấp nhận tên thuần, không chứa đường dẫn, để phía nhận không bị ghi
    đè ra ngoài thư mục lưu trữ.
    """
    name = name.strip()
    if not name or name in (".", ".."):
        raise ValueError("Tên file rỗng hoặc không hợp lệ")
    if os.path.basename(name) != name:
        raise ValueError("Tên file không được chứa đường dẫn")
    if any(c in name for c in ("/", "\\", "\x00")):
        raise ValueError("Tên file chứa ký tự không hợp lệ")
    if len(name) > 255:
        raise ValueError("Tên file quá dài")
    return name


def unique_path(directory, name):
    """Trả về đường dẫn chưa tồn tại, thêm hậu tố .1, .2, ... nếu cần."""
    path = os.path.join(directory, name)
    if not os.path.exists(path):
        return path
    stem, ext = os.path.splitext(name)
    index = 1
    while True:
        path = os.path.join(directory, f"{stem}.{index}{ext}")
        if not os.path.exists(path):
            return path
        index += 1


def human_size(size):
    """Đổi số byte thành chuỗi dễ đọc."""
    for unit in ("B", "KiB", "MiB", "GiB"):
        if size < 1024 or unit == "GiB":
            if unit == "B":
                return f"{size} B"
            return f"{size:.1f} {unit}"
        size /= 1024
    return f"{size:.1f} GiB"
