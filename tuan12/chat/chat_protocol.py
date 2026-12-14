"""Phần dùng chung cho máy chủ và máy khách trò chuyện.

Giao thức: mỗi thông điệp là một dòng UTF-8 kết thúc bằng ký tự xuống dòng.
Máy khách gửi văn bản thuần; máy chủ trả về dòng có tiền tố cho biết loại
thông điệp (OK, MSG, PRIV, SYS, USERS, USER, ERR, BYE).
"""

MAX_LINE = 4096
MAX_NAME = 32
CHUNK = 4096


class ChatError(Exception):
    """Lỗi giao thức, nội dung có thể hiển thị cho người dùng."""


def send_line(sock, text):
    """Gửi một dòng UTF-8. Ký tự xuống dòng trong nội dung bị thay bằng dấu cách."""
    if not isinstance(text, str):
        raise TypeError("nội dung phải là str")
    safe = text.replace("\r", " ").replace("\n", " ")
    sock.sendall((safe + "\n").encode("utf-8"))


class LineReader:
    """Đọc từng dòng UTF-8 từ socket, có bộ đệm riêng cho từng kết nối."""

    def __init__(self, sock):
        self.sock = sock
        self.buf = b""

    def read_line(self):
        """Trả về một dòng đã bỏ ký tự xuống dòng, hoặc None nếu kết nối đã đóng."""
        while b"\n" not in self.buf:
            chunk = self.sock.recv(CHUNK)
            if not chunk:
                if self.buf:
                    raise ChatError("kết nối bị đóng giữa thông điệp")
                return None
            self.buf += chunk
            if len(self.buf) > MAX_LINE * 2:
                raise ChatError("thông điệp quá dài")
        raw, _, self.buf = self.buf.partition(b"\n")
        if len(raw) > MAX_LINE:
            raise ChatError("thông điệp quá dài")
        return raw.decode("utf-8", errors="replace").rstrip("\r")


def clean_name(raw):
    """Chuẩn hóa tên hiển thị, trả về None nếu tên không hợp lệ."""
    name = raw.strip()
    if not name or len(name) > MAX_NAME:
        return None
    for ch in name:
        if ch.isspace() or ch in "/\\" or ord(ch) < 32:
            return None
    return name
