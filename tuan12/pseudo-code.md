# Mô hình Client–Server truyền file - mã giả

Tài liệu này trình bày mã giả của ba file `protocol.py`, `server.py` và `client.py` theo phong cách pseudo Python. Cú pháp giữ hình thức của Python (`def`, khối lệnh thụt lề, `if`/`while`/`for`) nhưng bỏ qua chi tiết triển khai không quan trọng. Tên hàm và biến viết bằng tiếng Anh; mọi biểu thức trong `if` được tách thành một hàm kiểm tra riêng, tên của hàm nói rõ nó đang kiểm tra điều gì, nhờ vậy phần xử lý chính đọc như một câu văn.

## Giao thức

Mọi thông điệp điều khiển là một dòng UTF-8 kết thúc bằng ký tự xuống dòng. Dữ liệu file đi ngay sau dòng điều khiển dưới dạng byte thô, độ dài đã khai báo trước nên không cần thêm khung phân cách.

command_handler
| Máy khách gửi | Máy chủ trả lời |
|---|---|
| `LIST` | `OK <số file>` rồi từng dòng `FILE <tên> <kích thước>` |
| `UPLOAD <tên> <kích thước>` | `READY` rồi nhận byte thô, kết thúc bằng `OK` |
| `DOWNLOAD <tên>` | `OK <kích thước>` rồi gửi byte thô, hoặc `ERR ...` |
| `QUIT` | `BYE` |

## File 1 - protocol.py

```python
CHUNK_SIZE    = 64 * 1024         # mỗi lần đọc hoặc ghi 64 KiB
MAX_LINE      = 4096              # độ dài tối đa một dòng điều khiển
MAX_FILE_SIZE = 2 * 1024 ** 3     # 2 GiB, chặn máy khách ghi lấp đầy đĩa

class ProtocolError(Exception): pass

def send_line(sock, text):
    if not is_valid_line(text): raise ProtocolError("dòng chứa ký tự xuống dòng")
    sock.sendall(text.encode("utf-8") + b"\n")

def recv_line(sock):
    buf = b""
    while not is_complete_line(buf):
        byte = sock.recv(1)
        if is_closed(byte):
            if is_empty(buf): return None           # đóng ngay đầu dòng: kết thúc bình thường
            raise ProtocolError("đóng kết nối giữa dòng")
        buf += byte
        if is_too_long(buf): raise ProtocolError("dòng điều khiển quá dài")
    return buf[:-1].decode("utf-8", "replace")

def send_stream(sock, source, size):
    while size > 0:
        chunk = source.read(min(CHUNK_SIZE, size))
        if is_closed(chunk): raise ProtocolError("file nguồn ngắn hơn khai báo")
        sock.sendall(chunk)
        size -= len(chunk)

def recv_to_stream(sock, sink, size):
    while size > 0:
        chunk = sock.recv(min(CHUNK_SIZE, size))
        if is_closed(chunk): raise ProtocolError("đóng kết nối khi đang nhận")
        sink.write(chunk)
        size -= len(chunk)

def safe_name(name):
    name = name.strip()
    if not is_valid_name(name): raise ValueError("tên file không hợp lệ")
    return name
```

## File 2 - server.py

```python
# Các hàm kiểm tra và hằng số được import từ protocol.py trong mã thật.

def handle(conn, address, folder):
    try:
        reader = conn.makefile("rb")                # đóng khối cũng đóng conn
        for raw in reader:
            command_handler(reader)
    except Exception as error:
        print(f"[{address}] {error}")               # một phiên hỏng không làm chết máy chủ

def list_files(folder):
    return sorted((name, size_of(join(folder, name))) for name in os.listdir(folder)
                  if is_regular_file(join(folder, name)))

def receive_file(conn, reader, folder, rest):
    name, _, size = rest.rpartition(" ")            # giữ nguyên dấu cách trong tên
    if not is_valid_upload_request(name, size):
        return send_line(conn, "ERR tên file hoặc kích thước không hợp lệ")

    target, temp = join(folder, name), join(folder, name) + ".part"
    try:
        out = open(temp, "wb")                      # mở được mới báo READY
        send_line(conn, "READY")
        while size > 0:
            chunk = reader.read1(min(CHUNK_SIZE, size))
            if is_closed(chunk): raise ConnectionError("đóng kết nối giữa file")
            out.write(chunk)
            size -= len(chunk)
        close(out)
        os.replace(temp, target)                    # chỉ hiện tên thật khi file đã trọn vẹn
        send_line(conn, "OK")
    except BaseException:
        if path_exists(temp): remove(temp)          # dọn rác rồi để tầng trên đóng phiên
        raise

def send_file(conn, folder, name):
    if not is_valid_name(name):  return send_line(conn, "ERR tên file không hợp lệ")
    path = join(folder, name)
    if not is_regular_file(path): return send_line(conn, "ERR không tìm thấy file trên máy chủ")

    send_line(conn, f"OK {size_of(path)}")
    source = open(path, "rb")
    while chunk := read(source, CHUNK_SIZE):
        conn.sendall(chunk)

def main():
    options = parse_options("--host 0.0.0.0", "--port 5000", "--dir server_files")
    folder = absolute_path(options.dir)
    make_directory(folder)

    server = socket(AF_INET, SOCK_STREAM)
    server.setsockopt(SOL_SOCKET, SO_REUSEADDR, 1)
    server.bind((options.host, options.port))
    server.listen(5)
    print(f"Máy chủ nghe tại {options.host}:{options.port}")
    for conn, address in server.accept():
        Thread(target=handle, args=(conn, address, folder), daemon=True).start()
```

## File 3 - client.py

```python
HELP = "list / upload <đường dẫn> / download <tên> / help / quit"

def read_reply(sock):
    line = recv_line(sock)
    if is_missing(line): raise ConnectionError("máy chủ đã đóng kết nối")
    return line

def show_list(sock):
    send_line(sock, "LIST")
    answer = read_reply(sock)
    if is_error_reply(answer): return print(f"Máy chủ báo lỗi: {answer[3:].strip()}")

    count = int(answer[3:])
    if has_no_file(count): return print("Máy chủ chưa có file nào.")

    print(f"{count} file trên máy chủ:")
    total = 0
    for _ in range(count):
        name, _, size_text = read_reply(sock)[5:].rpartition(" ")
        total += int(size_text)
        print(f"  {human_size(int(size_text)):>10}  {name}")
    print(f"  {human_size(total):>10}  tổng cộng")

def upload_file(sock, path):
    path = path.strip().strip('"').strip("'")        # cho phép dán kiểu "Copy as path"
    if not is_regular_file(path): return print(f"Không tìm thấy file: {path}")

    name, size = basename(path), size_of(path)
    send_line(sock, f"UPLOAD {name} {size}")

    answer = read_reply(sock)
    if is_error_reply(answer):     return print(f"Máy chủ từ chối: {answer[3:].strip()}")
    if not is_ready_reply(answer): raise ProtocolError(f"phản hồi không mong đợi: {answer}")

    send_stream(sock, open(path, "rb"), size)
    result = read_reply(sock)
    print(f"Đã gửi {name} ({human_size(size)})" if is_ok_reply(result)
          else f"Máy chủ báo lỗi: {result[3:].strip()}")

def download_file(sock, name, folder):
    if not is_valid_name(name): return print(f"Tên file không hợp lệ: {name}")

    send_line(sock, f"DOWNLOAD {name}")
    answer = read_reply(sock)
    if is_error_reply(answer): return print(f"Máy chủ báo lỗi: {answer[3:].strip()}")

    size   = int(answer[3:])
    target = unique_path(folder, name)               # không ghi đè file đã có
    temp   = target + ".part"
    try:
        out = open(temp, "wb")
        recv_to_stream(sock, out, size)
        close(out)
        os.replace(temp, target)
    except BaseException:
        if path_exists(temp): remove(temp)

    print(f"Đã tải {name} ({human_size(size)}) -> {target}")

def command_loop(sock, folder):
    print(HELP)
    while True:
        try: line = input("> ").strip()
        except (EOFError, KeyboardInterrupt):
            print(); break
        if is_empty_line(line): continue

        command_handler(line)
    try:
        send_line(sock, "QUIT")
        read_reply(sock)                             # dòng BYE, cố ý bỏ qua
    except (OSError, ProtocolError, ConnectionError):
        pass

def main():
    options = parse_options("--host 127.0.0.1", "--port 5000", "--dir client_files")
    create_dir(options.dir)

    sock = create_connection((options.host, options.port), timeout=10)
    print(f"Đã kết nối tới {options.host}:{options.port}, thư mục nhận file: {folder}")
    sock.settimeout(None)
    command_loop(sock, folder)
    close(sock)
```

## Những chỗ đã đơn giản hóa

Các khối `try/except` được rút gọn về dạng `except BaseException` vì mã giả chỉ cần cho thấy bước nào có thể hỏng và phải dọn gì sau đó. Phần đọc tham số dòng lệnh gom vào `parse_options` với ba giá trị mặc định. Các hàm thư viện giữ tên ngắn như `open`, `close`, `remove`, `size_of`, `join`, `read` thay vì đường dẫn đầy đủ trong `os` và `socket`. Mỗi điều kiện trong `if` đều là một hàm kiểm tra có tên trong bảng phía trên, nên người đọc thấy ngay ý nghĩa của phép kiểm tra thay vì phải giải mã một biểu thức ghép tại chỗ, còn thông báo lỗi đặt ngay cạnh đó để nói rõ đã sai ở đâu.
