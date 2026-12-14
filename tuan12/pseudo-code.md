# Mô hình Client–Server truyền file — mã giả

Tài liệu này trình bày mã giả của ba file `protocol.py`, `server.py` và `client.py` trong thư mục `tuan12`. Mã giả giữ nguyên luồng xử lý và giao thức, nhưng rút gọn mọi phần kiểm tra lỗi về dạng đơn giản nhất để dễ đọc.

Quy ước trong mã giả: từ khóa viết hoa, thụt lề bằng bốn dấu cách, mỗi dòng là một bước. Ký hiệu `→` nghĩa là trả về hoặc dẫn đến.

## Giao thức

Máy khách gửi một dòng lệnh UTF-8 kết thúc bằng ký tự xuống dòng. Nếu lệnh có kèm dữ liệu file thì dữ liệu là byte thô gửi ngay sau dòng lệnh đó, đúng số byte đã khai báo.

| Lệnh máy khách gửi | Máy chủ trả lời |
|---|---|
| `LIST` | `OK <số file>` rồi `<số file>` dòng `FILE <tên> <kích thước>` |
| `UPLOAD <tên> <kích thước>` | `READY`, nhận đúng số byte, rồi `OK` |
| `DOWNLOAD <tên>` | `OK <kích thước>` rồi byte thô của file |
| `QUIT` | `BYE` |
| Lệnh khác | `ERR <lý do>` |

## File 1 — protocol.py

```text
HẰNG SỐ
    CHUNK = 64 KiB              kích thước mỗi lần đọc hoặc ghi
    MAX_LINE = 4096            độ dài tối đa của một dòng lệnh
    MAX_FILE = 2 GiB           kích thước tối đa của một file

HÀM gửi_dòng(socket, chuỗi)
    NẾU chuỗi chứa ký tự xuống dòng
        BÁO LỖI "dòng lệnh không được chứa ký tự xuống dòng"
    GỬI socket ← chuỗi mã hóa UTF-8 + ký tự xuống dòng

HÀM đọc_dòng(socket)
    bộ_đệm = rỗng
    LẶP
        ký_tự = NHẬN socket 1 byte
        NẾU ký_tự rỗng
            NẾU bộ_đệm rỗng → TRẢ VỀ "không có gì"     máy kia vừa đóng
            BÁO LỖI "kết nối bị đóng giữa dòng lệnh"
        NẾU ký_tự là ký tự xuống dòng
            TRẢ VỀ bộ_đệm giải mã UTF-8
        thêm ký_tự vào bộ_đệm
        NẾU bộ_đệm dài hơn MAX_LINE
            BÁO LỖI "dòng lệnh quá dài"

HÀM nhận_đủ(socket, số_byte)
    dữ_liệu = rỗng
    LẶP ĐẾN KHI đủ số_byte
        khối = NHẬN socket phần còn thiếu, tối đa CHUNK
        NẾU khối rỗng → BÁO LỖI "kết nối bị đóng khi đang nhận"
        thêm khối vào dữ_liệu
    TRẢ VỀ dữ_liệu

HÀM gửi_luồng(socket, nguồn, số_byte)
    còn_lại = số_byte
    LẶP ĐẾN KHI còn_lại = 0
        khối = ĐỌC nguồn tối đa CHUNK byte
        NẾU khối rỗng → BÁO LỖI "file nguồn ngắn hơn khai báo"
        GỬI socket ← khối
        còn_lại = còn_lại − độ dài khối

HÀM nhận_xuống_luồng(socket, đích, số_byte)
    còn_lại = số_byte
    LẶP ĐẾN KHI còn_lại = 0
        khối = NHẬN socket tối đa CHUNK byte
        NẾU khối rỗng → BÁO LỖI "kết nối bị đóng khi đang nhận"
        GHI khối vào đích
        còn_lại = còn_lại − độ dài khối

HÀM tên_an_toàn(tên)
    tên = cắt khoảng trắng hai đầu
    NẾU tên rỗng HOẶC tên là "." HOẶC tên là ".."
        BÁO LỖI "tên file không hợp lệ"
    NẾU tên chứa "/" HOẶC "\"
        BÁO LỖI "tên file không được chứa đường dẫn"
    NẾU tên dài hơn 255 ký tự
        BÁO LỖI "tên file quá dài"
    TRẢ VỀ tên

HÀM tên_chưa_trùng(thư_mục, tên)
    đường_dẫn = thư_mục + tên
    NẾU đường_dẫn chưa tồn tại → TRẢ VỀ đường_dẫn
    đuôi = phần mở rộng của tên
    gốc = phần tên không có đuôi
    đếm = 1
    LẶP
        đường_dẫn = thư_mục + gốc + "." + đếm + đuôi
        NẾU đường_dẫn chưa tồn tại → TRẢ VỀ đường_dẫn
        đếm = đếm + 1

HÀM cỡ_dễ_đọc(số_byte)
    đổi số_byte lần lượt sang KiB, MiB, GiB cho đến khi nhỏ hơn 1024
    TRẢ VỀ chuỗi số kèm đơn vị
```

## File 2 — server.py

```text
HÀM liệt_kê(thư_mục)
    kết_quả = danh sách rỗng
    VỚI MỖI tên trong thư_mục, sắp xếp theo tên
        NẾU là file thường
            thêm (tên, kích thước) vào kết_quả
    TRẢ VỀ kết_quả

HÀM phục_vụ_list(socket, thư_mục)
    danh_sách = liệt_kê(thư_mục)
    GỬI DÒNG "OK" + số lượng danh_sách
    VỚI MỖI (tên, kích thước) trong danh_sách
        GỬI DÒNG "FILE" + tên + kích thước

HÀM phục_vụ_upload(socket, thư_mục, phần_còn_lại)
    tách phần_còn_lại thành tên và kích_thước, cắt từ khoảng trắng cuối cùng
    tên = tên_an_toàn(tên)
    NẾU kích_thước không phải số HOẶC nhỏ hơn 0 HOẶC lớn hơn MAX_FILE
        GỬI DÒNG "ERR kích thước không hợp lệ" → KẾT THÚC
    đường_dẫn = thư_mục + tên
    đường_dẫn_tạm = đường_dẫn + ".part"
    MỞ đường_dẫn_tạm để ghi
    NẾU mở thất bại
        GỬI DÒNG "ERR không tạo được file" → KẾT THÚC
    GỬI DÒNG "READY"                                        chỉ báo sau khi mở được file
    nhận_xuống_luồng(socket, file_tạm, kích_thước)
    ĐÓNG file_tạm
    ĐỔI TÊN đường_dẫn_tạm thành đường_dẫn
    NẾU có lỗi ở bước nhận hoặc đổi tên
        XÓA đường_dẫn_tạm
        BÁO LỖI
    GỬI DÒNG "OK"

HÀM phục_vụ_download(socket, thư_mục, tên)
    tên = tên_an_toàn(tên)
    đường_dẫn = thư_mục + tên
    NẾU đường_dẫn không phải file
        GỬI DÒNG "ERR không tìm thấy file" → KẾT THÚC
    kích_thước = kích thước đường_dẫn
    GỬI DÒNG "OK" + kích_thước
    MỞ đường_dẫn để đọc
    gửi_luồng(socket, file_nguồn, kích_thước)

HÀM xử_lý_kết_nối(socket, địa_chỉ, thư_mục)
    LẶP
        dòng = đọc_dòng(socket)
        NẾU dòng là "không có gì" → THOÁT VÒNG LẶP
        NẾU dòng rỗng → BỎ QUA
        lệnh = phần trước khoảng trắng đầu tiên, chuyển thành chữ hoa
        phần_còn_lại = phần sau khoảng trắng đó
        NẾU lệnh = "LIST"      → phục_vụ_list(socket, thư_mục)
        NẾU lệnh = "UPLOAD"    → phục_vụ_upload(socket, thư_mục, phần_còn_lại)
        NẾU lệnh = "DOWNLOAD"  → phục_vụ_download(socket, thư_mục, phần_còn_lại)
        NẾU lệnh = "QUIT"
            GỬI DÒNG "BYE"
            THOÁT VÒNG LẶP
        NGƯỢC LẠI
            GỬI DÒNG "ERR lệnh không được hỗ trợ"
    NẾU có lỗi giao thức hoặc lỗi vào ra
        ghi nhật ký lỗi
    ĐÓNG socket

HÀM main()
    đọc tham số host, port, dir
    thư_mục = đường dẫn tuyệt đối của dir
    TẠO thư_mục nếu chưa có
    MỞ socket TCP
    ĐẶT tùy chọn cho phép dùng lại địa chỉ
    GẮN socket vào (host, port)
    LẮNG NGHE, hàng đợi 5
    in "Máy chủ đang nghe tại host:port"
    LẶP
        (kết_nối, địa_chỉ) = CHẤP NHẬN kết nối mới
        TẠO luồng mới chạy xử_lý_kết_nối(kết_nối, địa_chỉ, thư_mục)
        KHỞI CHẠY luồng ở chế độ nền
    NẾU người dùng nhấn Ctrl+C
        in "Dừng máy chủ"
```

## File 3 — client.py

```text
HÀM nhận_phản_hồi(socket)
    dòng = đọc_dòng(socket)
    NẾU dòng là "không có gì"
        BÁO LỖI "máy chủ đã đóng kết nối"
    TRẢ VỀ dòng

HÀM xem_danh_sách(socket)
    GỬI DÒNG "LIST"
    phản_hồi = nhận_phản_hồi(socket)
    NẾU phản_hồi bắt đầu bằng "ERR"
        in lỗi → KẾT THÚC
    số_file = số trong phản_hồi
    NẾU số_file = 0
        in "Máy chủ chưa có file nào" → KẾT THÚC
    in số_file
    VỚI MỖI file trong số_file
        dòng = nhận_phản_hồi(socket)
        tách tên và kích thước
        in kích thước và tên

HÀM gửi_file(socket, đường_dẫn)
    bỏ khoảng trắng và dấu nháy bao quanh đường_dẫn
    NẾU đường_dẫn không phải file
        in "Không tìm thấy file" → KẾT THÚC
    tên = phần tên cuối của đường_dẫn
    kích_thước = kích thước file
    GỬI DÒNG "UPLOAD" + tên + kích_thước
    phản_hồi = nhận_phản_hồi(socket)
    NẾU phản_hồi bắt đầu bằng "ERR"
        in lỗi → KẾT THÚC
    NẾU phản_hồi khác "READY"
        BÁO LỖI "phản hồi không mong đợi"
    MỞ đường_dẫn để đọc
    gửi_luồng(socket, file_nguồn, kích_thước)
    kết_quả = nhận_phản_hồi(socket)
    NẾU kết_quả bắt đầu bằng "OK"
        in "Đã gửi" + tên
    NGƯỢC LẠI
        in lỗi

HÀM tải_file(socket, tên, thư_mục)
    tên = tên_an_toàn(tên)
    GỬI DÒNG "DOWNLOAD" + tên
    phản_hồi = nhận_phản_hồi(socket)
    NẾU phản_hồi bắt đầu bằng "ERR"
        in lỗi → KẾT THÚC
    kích_thước = số trong phản_hồi
    đường_dẫn = tên_chưa_trùng(thư_mục, tên)
    đường_dẫn_tạm = đường_dẫn + ".part"
    MỞ đường_dẫn_tạm để ghi
    nhận_xuống_luồng(socket, file_tạm, kích_thước)
    ĐÓNG file_tạm
    ĐỔI TÊN đường_dẫn_tạm thành đường_dẫn
    NẾU có lỗi ở bước nhận hoặc đổi tên
        XÓA đường_dẫn_tạm
        BÁO LỖI
    in "Đã tải" + tên + đường_dẫn

HÀM vòng_lệnh(socket, thư_mục)
    in hướng dẫn
    LẶP
        dòng = NHẬP "> "
        NẾU không nhập được hoặc nhấn Ctrl+C
            dòng = "quit"
        NẾU dòng rỗng → BỎ QUA
        lệnh = phần trước khoảng trắng, chuyển thành chữ thường
        tham_số = phần sau khoảng trắng
        NẾU lệnh là "quit" hoặc "exit"
            GỬI DÒNG "QUIT"
            nhận_phản_hồi(socket)
            KẾT THÚC
        NẾU lệnh là "help" hoặc "?"
            in hướng dẫn
        NẾU lệnh là "list"
            xem_danh_sách(socket)
        NẾU lệnh là "upload"
            NẾU tham_số rỗng
                in "Cần đường dẫn file"
            NGƯỢC LẠI
                gửi_file(socket, tham_số)
        NẾU lệnh là "download"
            NẾU tham_số rỗng
                in "Cần tên file"
            NGƯỢC LẠI
                tải_file(socket, tham_số, thư_mục)
        NGƯỢC LẠI
            in "Không hiểu lệnh"

HÀM main()
    đọc tham số host, port, dir
    thư_mục = đường dẫn tuyệt đối của dir
    TẠO thư_mục nếu chưa có
    KẾT NỐI tới (host, port) với thời gian chờ 10 giây
    NẾU kết nối thất bại
        in "Không kết nối được tới host:port"
        TRẢ VỀ mã lỗi 1
    BỎ thời gian chờ cho các lần đọc ghi sau
    in "Đã kết nối tới host:port"
    vòng_lệnh(socket, thư_mục)
    NẾU mất kết nối giữa chừng
        in "Mất kết nối"
        TRẢ VỀ mã lỗi 1
    TRẢ VỀ 0
```

## Những chỗ đã đơn giản hóa

Ba file Python thật có thêm các phần sau mà mã giả đã lược bớt hoặc gộp lại. Phần kiểm tra lỗi chi tiết được thay bằng một dòng "NẾU ... BÁO LỖI".

- Mỗi lỗi cụ thể được nêu rõ lý do bằng tiếng Việt, còn mã giả chỉ giữ lại ý chính.
- Các khối `try` và `except` được gộp thành một bước "NẾU có lỗi", dù bản thật phân biệt lỗi giao thức với lỗi vào ra.
- Phần `argparse` được rút gọn thành "đọc tham số host, port, dir".
- Phần ghi nhật ký được rút gọn thành "ghi nhật ký" hoặc bỏ hẳn.
- Hàm `tên_an_toàn` trong bản thật kiểm tra thêm ký tự NUL và so sánh tên với đường dẫn cuối cùng; mã giả chỉ giữ các điều kiện dễ hiểu nhất.
- Hàm `cỡ_dễ_đọc` trong bản thật xử lý riêng đơn vị byte; mã giả chỉ mô tả ý tưởng chung.

Luồng xử lý, thứ tự thông điệp và cách đóng gói dữ liệu trong mã giả khớp với ba file Python, nên có thể dùng làm tài liệu đọc trước khi xem mã nguồn thật.
