# Network Programming

Tài liệu này trình bày các nguyên lý nền tảng của mạng máy tính và kỹ thuật lập trình mạng, hướng đến người đọc đã có nền tảng lập trình C++ và cấu trúc dữ liệu nhưng chưa nghiên cứu chuyên sâu về truyền thông giữa các máy tính. Trọng tâm của tài liệu là cơ chế hoạt động, quan hệ giữa các thành phần và lý do kỹ thuật đằng sau mỗi thiết kế, không phải hướng dẫn sử dụng API hay xây dựng một dự án cụ thể.

## Table of Contents

- [PART I: Computer Networking Fundamentals](#part-i-computer-networking-fundamentals)
  - [1.1. Tổng quan về mạng máy tính](#11-tổng-quan-về-mạng-máy-tính)
  - [1.2. Network Architecture](#12-network-architecture)
  - [1.3. Network Addressing](#13-network-addressing)
  - [1.4. Network Infrastructure](#14-network-infrastructure)
  - [1.5. Network Communication Mechanisms](#15-network-communication-mechanisms)
  - [1.6. Các vấn đề cơ bản trong truyền dữ liệu](#16-các-vấn-đề-cơ-bản-trong-truyền-dữ-liệu)
- [PART II: Network Protocols](#part-ii-network-protocols)
  - [2.1. Tổng quan về Network Protocol](#21-tổng-quan-về-network-protocol)
  - [2.2. TCP (Transmission Control Protocol)](#22-tcp-transmission-control-protocol)
  - [2.3. UDP (User Datagram Protocol)](#23-udp-user-datagram-protocol)
  - [2.4. So sánh TCP và UDP](#24-so-sánh-tcp-và-udp)
  - [2.5. QUIC](#25-quic)
  - [2.6. HTTP và HTTPS](#26-http-và-https)
  - [2.7. WebSocket](#27-websocket)
  - [2.8. Các giao thức ứng dụng khác](#28-các-giao-thức-ứng-dụng-khác)
- [PART III: Socket Programming](#part-iii-socket-programming)
  - [3.1. Socket là gì](#31-socket-là-gì)
  - [3.2. Socket API](#32-socket-api)
  - [3.3. TCP Socket và UDP Socket](#33-tcp-socket-và-udp-socket)
  - [3.4. Client Socket và Server Socket](#34-client-socket-và-server-socket)
  - [3.5. Socket Address](#35-socket-address)
  - [3.6. Socket Lifecycle](#36-socket-lifecycle)
  - [3.7. Blocking Socket và Non-blocking Socket](#37-blocking-socket-và-non-blocking-socket)
  - [3.8. Blocking I/O và Non-blocking I/O](#38-blocking-io-và-non-blocking-io)
  - [3.9. Send và Receive](#39-send-và-receive)
  - [3.10. Partial Send và Partial Receive](#310-partial-send-và-partial-receive)
  - [3.11. Socket Buffer](#311-socket-buffer)
  - [3.12. Socket Options](#312-socket-options)
  - [3.13. Connection Management](#313-connection-management)
  - [3.14. Graceful Shutdown](#314-graceful-shutdown)
- [PART IV: Concurrent and Asynchronous Network Programming](#part-iv-concurrent-and-asynchronous-network-programming)
  - [4.1. Concurrent Network Programming](#41-concurrent-network-programming)
  - [4.2. I/O Models](#42-io-models)
  - [4.3. I/O Multiplexing](#43-io-multiplexing)
  - [4.4. Event-driven Architecture](#44-event-driven-architecture)
  - [4.5. Comparison](#45-comparison)
- [PART V: Network Engineering and Backend](#part-v-network-engineering-and-backend)
  - [5.1. Reliability](#51-reliability)
  - [5.2. Performance](#52-performance)
  - [5.3. Network Security](#53-network-security)
  - [5.4. Backend Network Architecture](#54-backend-network-architecture)
  - [5.5. Network Debugging](#55-network-debugging)
- [References](#references)

# PART I: Computer Networking Fundamentals

## 1.1. Tổng quan về mạng máy tính

Mạng máy tính (computer network) là một tập hợp các thiết bị đầu cuối được kết nối với nhau thông qua các phương tiện truyền dẫn và các thiết bị trung gian, tuân theo những quy tắc chung để có thể trao đổi dữ liệu. Mỗi thiết bị tham gia vào mạng được gọi là một nút (node) hoặc một host, và mỗi host sở hữu ít nhất một giao diện mạng (network interface) với một địa chỉ riêng, nhờ đó các gói dữ liệu có thể được định tuyến đến đúng đích.

Mục đích cơ bản nhất của mạng máy tính là chia sẻ tài nguyên và mở rộng khả năng tính toán vượt ra khỏi giới hạn vật lý của một máy đơn lẻ. Tài nguyên ở đây bao gồm dữ liệu, thiết bị ngoại vi, năng lực xử lý và cả các dịch vụ phần mềm. Khi máy tính được kết nối, một chương trình trên máy A có thể yêu cầu một chương trình trên máy B thực hiện công việc thay mình, hoặc có thể đọc dữ liệu mà máy B đang lưu trữ. Chính khả năng này tạo ra các mô hình ứng dụng phân tán, trong đó logic của hệ thống không nằm trọn trong một tiến trình duy nhất.

Một lý do kỹ thuật quan trọng khác khiến mạng ra đời là nhu cầu chia sẻ đường truyền đắt tiền và nhu cầu dự phòng. Trong giai đoạn đầu của máy tính, mỗi máy là một hệ thống độc lập, muốn trao đổi dữ liệu phải chép qua phương tiện lưu trữ ngoài. Mạng chuyển mạch gói (packet switching) cho phép nhiều cặp máy dùng chung một hạ tầng vật lý và cho phép dữ liệu đi theo nhiều đường khác nhau, nhờ đó hệ thống vẫn hoạt động khi một đường truyền bị hỏng.

### 1.1.1. Kiến trúc Client-Server

Kiến trúc máy khách – máy chủ (client-server architecture) chia các thực thể tham gia giao tiếp thành hai vai trò không đối xứng. Máy chủ (server) là bên cung cấp dịch vụ, luôn ở trạng thái chờ yêu cầu tại một địa chỉ và cổng xác định; máy khách (client) là bên khởi tạo giao tiếp, gửi yêu cầu và chờ kết quả. Tính không đối xứng thể hiện ở ba điểm: bên nào chủ động mở kết nối, bên nào sở hữu địa chỉ ổn định và bên nào chịu trách nhiệm về tài nguyên dùng chung.

Kiến trúc này cần thiết vì nó tập trung dữ liệu và quyền kiểm soát vào một nơi, giúp việc bảo trì, sao lưu và phân quyền trở nên khả thi. Tuy nhiên nó cũng tạo ra điểm phụ thuộc: khi máy chủ ngừng hoạt động, toàn bộ máy khách mất dịch vụ. Đó là lý do trong thực tế người ta thường đặt nhiều máy chủ giống nhau phía sau một bộ cân bằng tải (load balancer) để loại bỏ điểm hỏng đơn lẻ.

```mermaid
sequenceDiagram
    participant C as Client
    participant S as Server
    Note over S: bind() + listen()
    C->>S: Yêu cầu kết nối
    S->>C: Chấp nhận kết nối
    C->>S: Request
    S->>C: Response
    Note over C,S: Trao đổi theo mô hình hỏi - đáp
```

### 1.1.2. Kiến trúc Peer-to-Peer

Trong kiến trúc ngang hàng (peer-to-peer, P2P), mọi nút đều bình đẳng về vai trò: mỗi nút vừa có thể cung cấp dữ liệu cho nút khác, vừa có thể yêu cầu dữ liệu từ nút khác. Không có một máy chủ trung tâm nắm toàn bộ dữ liệu, do đó hệ thống không có điểm hỏng đơn lẻ và có thể mở rộng theo chiều ngang một cách tự nhiên, vì mỗi nút mới vừa là người tiêu thụ vừa là người cung cấp tài nguyên.

Cái giá của mô hình này là tính nhất quán và khả năng kiểm soát. Khi dữ liệu nằm rải rác trên nhiều nút, việc bảo đảm mọi nút thấy cùng một trạng thái trở thành bài toán khó, đồng thời việc xác định danh tính và quyền hạn của từng nút cũng phức tạp hơn. Nhiều hệ thống thực tế dùng mô hình lai (hybrid): một máy chủ nhẹ chỉ làm nhiệm vụ trao đổi thông tin về sự hiện diện và vị trí các nút, còn dữ liệu lớn được truyền trực tiếp giữa các nút với nhau.

### 1.1.3. Network Topology

Cấu trúc liên kết mạng (network topology) mô tả cách các nút và đường truyền được sắp xếp trong mạng. Cần phân biệt cấu trúc vật lý, tức là cách dây dẫn và thiết bị thực sự được nối, với cấu trúc logic, tức là đường đi mà dữ liệu thực sự chọn. Một mạng có thể đấu dây theo hình sao nhưng lưu lượng lại chảy theo vòng logic.

Trong cấu trúc dạng bus, tất cả các nút chia sẻ một đường truyền chung; cách này rẻ nhưng khi đường chung hỏng thì toàn mạng hỏng và hiệu năng giảm khi số nút tăng vì phải tranh chấp đường truyền. Trong cấu trúc dạng sao (star), mọi nút nối vào một thiết bị trung tâm là switch; cách này phổ biến nhất trong mạng cục bộ hiện nay vì lỗi ở một nhánh không ảnh hưởng nhánh khác, dù thiết bị trung tâm trở thành điểm phụ thuộc. Cấu trúc dạng vòng (ring) nối các nút thành chu trình, dữ liệu đi theo một chiều; ưu điểm là xác định được thứ tự truy cập nhưng một nút hỏng có thể làm đứt vòng nếu không có cơ chế dự phòng. Cấu trúc dạng lưới (mesh) nối nhiều nút với nhiều đường dự phòng, độ tin cậy cao nhất nhưng chi phí dây dẫn và độ phức tạp định tuyến cũng cao nhất; Internet là một ví dụ về lưới không hoàn chỉnh ở quy mô toàn cầu. Cấu trúc dạng cây (tree) là sự kết hợp phân cấp của nhiều hình sao, thường gặp trong mạng doanh nghiệp nhiều tầng.

### 1.1.4. LAN, WAN, MAN và Internet

Mạng cục bộ (local area network, LAN) là mạng có phạm vi địa lý nhỏ, thường trong một tòa nhà hoặc một khuôn viên, do một tổ chức duy nhất quản lý. Đặc trưng kỹ thuật của LAN là băng thông cao, độ trễ thấp và tỷ lệ mất gói gần như bằng không. Mạng đô thị (metropolitan area network, MAN) bao phủ một thành phố, thường được xây dựng bằng cáp quang của nhà cung cấp dịch vụ. Mạng diện rộng (wide area network, WAN) bao phủ khoảng cách lớn giữa các địa điểm khác nhau, thường phải thuê đường truyền từ nhà mạng; độ trễ và giá thành cao hơn nhiều so với LAN.

Internet không phải là một mạng vật lý đơn lẻ mà là mạng của các mạng (network of networks): hàng chục nghìn hệ thống tự trị (autonomous system) do các tổ chức khác nhau vận hành, kết nối với nhau theo các thỏa thuận trao đổi lưu lượng và cùng sử dụng bộ giao thức TCP/IP. Chính đặc điểm liên mạng này giải thích vì sao địa chỉ IP phải có tính toàn cầu và vì sao định tuyến phải hoạt động theo cơ chế phân cấp.

### 1.1.5. Public Network và Private Network

Mạng công cộng (public network) là mạng mà bất kỳ ai cũng có thể gửi gói tin đến nếu biết địa chỉ, tiêu biểu là Internet. Mạng riêng (private network) là mạng chỉ những thiết bị trong cùng phạm vi quản trị mới truy cập được, tiêu biểu là mạng nội bộ sau một router có cơ chế biên dịch địa chỉ.

Sự phân biệt này không chỉ mang tính tổ chức mà còn mang tính kỹ thuật, bởi vì dải địa chỉ riêng được quy định riêng và không được định tuyến trên Internet công cộng. Nhờ đó nhiều tổ chức có thể dùng lại cùng một dải địa chỉ mà không xung đột, và chỉ cần một lượng nhỏ địa chỉ công cộng để làm giao diện ra ngoài.

## 1.2. Network Architecture

Kiến trúc mạng (network architecture) là cách phân chia toàn bộ bài toán truyền thông thành các tầng (layer), trong đó mỗi tầng chỉ giải quyết một nhóm vấn đề và chỉ dựa vào dịch vụ của tầng bên dưới. Cách phân tầng cần thiết vì bài toán truyền dữ liệu giữa hai máy tính bao gồm quá rất nhiều vấn đề khác nhau về bản chất: biểu diễn tín hiệu trên đường truyền, đánh địa chỉ phần cứng, định tuyến giữa các mạng, truyền lại khi mất gói, mã hóa, và định dạng dữ liệu cho ứng dụng. Nếu gộp tất cả vào một khối, mỗi thay đổi ở một khía cạnh sẽ buộc phải sửa toàn bộ hệ thống.

Phân tầng mang lại hai lợi ích cốt lõi. Thứ nhất là trừu tượng hóa: một tầng không cần biết tầng dưới thực hiện công việc bằng cách nào, chỉ cần biết giao diện mà tầng dưới cung cấp. Thứ hai là khả năng thay thế độc lập: có thể thay Ethernet bằng Wi-Fi ở tầng liên kết dữ liệu mà không phải sửa giao thức tầng ứng dụng, miễn là dịch vụ mà tầng liên kết cung cấp vẫn giữ nguyên.

### 1.2.1. OSI Model

Mô hình OSI (Open Systems Interconnection) do ISO ban hành trong tiêu chuẩn ISO/IEC 7498-1, chia truyền thông thành bảy tầng. Đây là mô hình tham chiếu dùng để mô tả và giảng dạy, không phải là một bộ giao thức được triển khai nguyên vẹn trong thực tế.

**Tầng vật lý (physical layer)** định nghĩa cách biểu diễn bit thành tín hiệu điện, quang hoặc sóng điện từ, cùng các đặc tính như mức điện áp, tốc độ truyền, loại đầu nối và mã hóa đường truyền. Tầng này không hiểu ý nghĩa của bit, chỉ quan tâm đến việc một bit 0 hoặc 1 có được truyền qua môi trường vật lý một cách chính xác hay không.

**Tầng liên kết dữ liệu (data link layer)** đóng gói dữ liệu thành khung (frame), thêm địa chỉ vật lý dạng MAC, phát hiện lỗi bằng mã kiểm tra và điều khiển truy cập vào môi trường chia sẻ. Tầng này chỉ có ý nghĩa trong phạm vi một miền quảng bá (broadcast domain), nghĩa là giữa các thiết bị có thể nhận khung của nhau mà không cần qua router.

**Tầng mạng (network layer)** chịu trách nhiệm đánh địa chỉ logic và định tuyến gói tin giữa các mạng khác nhau. Ở đây xuất hiện khái niệm địa chỉ IP, bảng định tuyến và quyết định chuyển tiếp từng gói theo đường đi tốt nhất.

**Tầng giao vận (transport layer)** tạo ra kênh giao tiếp đầu-cuối (end-to-end) giữa hai tiến trình, phân biệt các ứng dụng bằng số hiệu cổng và cung cấp các mức đảm bảo khác nhau về độ tin cậy, thứ tự và điều khiển luồng.

**Tầng phiên (session layer)** quản lý việc thiết lập, duy trì và kết thúc các phiên trao đổi, bao gồm cơ chế đồng bộ hóa và điểm kiểm tra để khôi phục khi gián đoạn. Trong thực tế chức năng này thường được các thư viện ứng dụng đảm nhiệm.

**Tầng trình diễn (presentation layer)** chuyển đổi dữ liệu giữa biểu diễn nội bộ của máy và biểu diễn chuẩn trên mạng, đồng thời xử lý mã hóa và nén. Ví dụ việc chuyển số nguyên giữa các kiến trúc có thứ tự byte khác nhau thuộc phạm vi tầng này.

**Tầng ứng dụng (application layer)** là nơi các giao thức mà người dùng tương tác trực tiếp được định nghĩa, chẳng hạn HTTP, SMTP, DNS. Tầng này không phải là bản thân chương trình ứng dụng, mà là quy tắc trao đổi thông điệp mà chương trình sử dụng.

```mermaid
flowchart TB
    subgraph OSI
        A7["7. Application"]
        A6["6. Presentation"]
        A5["5. Session"]
        A4["4. Transport"]
        A3["3. Network"]
        A2["2. Data Link"]
        A1["1. Physical"]
    end
    subgraph TCPIP
        B4["Application"]
        B3["Transport"]
        B2["Internet"]
        B1["Network Access"]
    end
    A7 --> B4
    A6 --> B4
    A5 --> B4
    A4 --> B3
    A3 --> B2
    A2 --> B1
    A1 --> B1
```

### 1.2.2. TCP/IP Model

Mô hình TCP/IP được mô tả trong RFC 1122 và là mô hình mà Internet thực sự vận hành. Mô hình này gộp ba tầng trên của OSI thành một tầng ứng dụng và gộp hai tầng dưới thành một tầng truy cập mạng, tạo ra bốn tầng: tầng ứng dụng (application), tầng giao vận (transport), tầng liên mạng (internet) và tầng truy cập mạng (network access, đôi khi gọi là link).

Việc gộp như vậy phản ánh thực tế triển khai. Tầng phiên và tầng trình diễn hiếm khi tồn tại như những thực thể độc lập; chức năng của chúng thường được đưa vào thư viện hoặc giao thức ứng dụng. Tương tự, tầng liên kết dữ liệu và tầng vật lý thường gắn chặt với phần cứng đến mức khó tách rời trong phần mềm.

Một biến thể giảng dạy thường dùng là mô hình năm tầng, tách tầng truy cập mạng thành tầng liên kết dữ liệu và tầng vật lý để dễ phân tích hơn. Mô hình năm tầng này không phải là tiêu chuẩn chính thức nhưng thuận tiện khi cần mô tả chính xác vị trí của frame và tín hiệu.

### 1.2.3. So sánh OSI và TCP/IP

| Tiêu chí | OSI | TCP/IP |
|---|---|---|
| Số tầng | 7 | 4 |
| Bản chất | Mô hình tham chiếu lý thuyết | Mô hình triển khai thực tế |
| Cơ sở hình thành | Thiết kế từ nguyên lý, ban hành trước khi có triển khai phổ biến | Đúc kết từ giao thức đã chạy được trong thực tế |
| Ranh giới giao vận | Tách biệt phiên và trình diễn | Gộp vào tầng ứng dụng |
| Tầng dưới cùng | Tách vật lý và liên kết dữ liệu | Gộp thành truy cập mạng |
| Mức độ sử dụng | Dùng để phân tích, giảng dạy, đối chiếu | Dùng để mô tả hệ thống thật |
| Tính độc lập giao thức | Định nghĩa theo chức năng, không gắn giao thức | Gắn trực tiếp với IP, TCP, UDP |

Điểm khác biệt có ý nghĩa thực tiễn nhất là OSI mô tả trách nhiệm theo chức năng còn TCP/IP mô tả theo giao thức cụ thể. Khi phân tích sự cố, người ta thường dùng cách chia của OSI để xác định lỗi nằm ở tầng nào, nhưng khi đọc cấu hình và viết code thì phải dùng cách chia của TCP/IP.

### 1.2.4. Encapsulation và Decapsulation

Đóng gói (encapsulation) là quá trình mỗi tầng nhận dữ liệu từ tầng trên, thêm phần điều khiển của riêng mình vào phía trước dữ liệu đó và chuyển xuống tầng dưới. Phần điều khiển này được gọi là tiêu đề (header). Ở một số tầng còn có thêm phần đuôi (trailer) chứa mã kiểm tra.

Cơ chế này cần thiết vì mỗi tầng phải mang theo thông tin phục vụ công việc riêng của nó. Tầng giao vận cần số hiệu cổng và số thứ tự byte, tầng mạng cần địa chỉ IP nguồn và đích, tầng liên kết dữ liệu cần địa chỉ MAC và mã kiểm tra khung. Nếu không đóng gói theo tầng, mỗi giao thức sẽ phải tự định nghĩa lại toàn bộ thông tin điều khiển, gây trùng lặp và khó tương thích.

```mermaid
flowchart LR
    D["Application Data"] --> T["TCP Header + Data"]
    T --> N["IP Header + TCP Segment"]
    N --> L["Frame Header + IP Packet + FCS"]
    L --> P["Bits on the wire"]
```

Kích thước tiêu đề cộng dồn quyết định chi phí phụ trội (overhead) của việc truyền dữ liệu. Với một gói tin IPv4 chạy trên Ethernet, phần tiêu đề điển hình gồm 14 byte tiêu đề Ethernet, 20 byte tiêu đề IPv4 và 20 byte tiêu đề TCP, tổng cộng 54 byte trước khi đến phần dữ liệu thực. Nếu ứng dụng chỉ gửi một byte, hiệu suất sử dụng đường truyền rất thấp; đó là một trong những lý do giao thức ứng dụng thường gộp nhiều yêu cầu nhỏ lại hoặc dùng kết nối lâu dài.

Giải đóng gói (decapsulation) là quá trình ngược lại ở phía nhận. Mỗi tầng đọc tiêu đề do tầng tương ứng bên gửi tạo ra, kiểm tra tính hợp lệ, xử lý theo thông tin đó rồi bóc tiêu đề và chuyển phần còn lại lên tầng trên. Nếu một tầng phát hiện lỗi, gói tin có thể bị hủy bỏ mà không cần các tầng trên biết, hoặc được báo lỗi tùy giao thức.

### 1.2.5. Quan hệ giữa các tầng

Mỗi tầng giao tiếp logic với tầng tương ứng ở phía đối tác, nhưng trên thực tế dữ liệu chỉ di chuyển vật lý qua các tầng của cùng một máy rồi qua môi trường truyền. Ví dụ tầng giao vận của máy A không gửi trực tiếp cho tầng giao vận của máy B; nó tạo ra một đoạn (segment) rồi chuyển xuống tầng mạng, và chỉ có phần tiêu đề của nó được tầng giao vận của máy B đọc khi gói tin đến nơi. Cách hiểu này rất quan trọng vì nó giải thích vì sao cùng một cơ chế có thể chạy trên nhiều công nghệ truyền dẫn khác nhau.

Đơn vị dữ liệu tại mỗi tầng có tên riêng. Ở tầng ứng dụng là thông điệp (message), ở tầng giao vận là đoạn đối với TCP hoặc datagram đối với UDP, ở tầng mạng là gói (packet), ở tầng liên kết dữ liệu là khung (frame), và ở tầng vật lý là bit. Việc dùng đúng tên gọi giúp tránh nhầm lẫn khi phân tích sự cố, chẳng hạn phân biệt mất gói ở tầng mạng với lỗi khung ở tầng liên kết dữ liệu.

Mỗi tầng cũng chỉ thấy một phần thông tin của gói tin. Router chỉ đọc tiêu đề IP và không cần đọc tiêu đề TCP, nhờ đó router có thể chuyển tiếp với tốc độ cao. Tường lửa hoặc bộ cân bằng tải ở tầng bảy thì phải đọc toàn bộ nội dung, đổi lại chúng xử lý chậm hơn. Đây là cơ sở của khái niệm thiết bị hoạt động ở tầng nào.

### 1.2.6. Data Flow giữa hai ứng dụng

Khi một chương trình trên máy A gửi dữ liệu cho một chương trình trên máy B, trình tự diễn ra như sau. Tầng ứng dụng tạo thông điệp theo định dạng của giao thức, chẳng hạn một yêu cầu HTTP. Tầng giao vận chia thông điệp thành các đoạn, gắn số hiệu cổng nguồn, cổng đích và số thứ tự byte. Tầng mạng thêm địa chỉ IP nguồn, địa chỉ IP đích, thời gian sống và các trường điều khiển khác. Tầng liên kết dữ liệu đóng gói thành khung, thêm địa chỉ MAC của chặng kế tiếp và mã kiểm tra. Tầng vật lý chuyển các bit thành tín hiệu.

Gói tin đi qua switch trong mạng cục bộ, được chuyển đến router biên, rồi đi qua chuỗi router của nhà cung cấp dịch vụ và các mạng trung gian cho đến mạng của B. Ở mỗi chặng, tiêu đề liên kết dữ liệu bị bóc ra và tạo lại với địa chỉ MAC của chặng mới, còn tiêu đề IP và tiêu đề TCP được giữ nguyên từ đầu đến cuối. Khi đến máy B, các tầng bóc dần tiêu đề, kiểm tra tính toàn vẹn, rồi chuyển dữ liệu đến đúng tiến trình dựa vào cổng đích.

Một điểm cần ghi nhớ là địa chỉ IP đích có thể thay đổi trên đường đi nếu có cơ chế biên dịch địa chỉ, còn địa chỉ MAC chắc chắn thay đổi ở mỗi chặng. Ngược lại, thông tin đầu-cuối mà tầng giao vận dựa vào, gồm cặp địa chỉ và cặp cổng, được gọi là bộ bốn (four-tuple) và được giữ ổn định trong suốt thời gian tồn tại của kết nối.

## 1.3. Network Addressing

Địa chỉ mạng là cách xác định một thực thể trong hệ thống truyền thông. Ba loại địa chỉ được sử dụng đồng thời trong mỗi gói tin, mỗi loại trả lời một câu hỏi khác nhau: địa chỉ MAC trả lời câu hỏi "thiết bị nào trên đoạn mạng này", địa chỉ IP trả lời câu hỏi "máy nào trên toàn bộ liên mạng", và số hiệu cổng trả lời câu hỏi "tiến trình nào bên trong máy đó". Việc phân biệt rõ ba lớp địa chỉ này là điều kiện cần để hiểu toàn bộ phần còn lại của tài liệu.

### 1.3.1. MAC Address

Địa chỉ MAC (media access control address) là địa chỉ được gán cho giao diện mạng ở tầng liên kết dữ liệu. Với Ethernet và phần lớn công nghệ mạng cục bộ hiện nay, địa chỉ này dài 48 bit, thường viết dưới dạng sáu nhóm hai chữ số thập lục phân, ví dụ `00:1A:2B:3C:4D:5E`. Ba byte đầu là mã nhà sản xuất (organizationally unique identifier) do tổ chức IEEE quản lý, ba byte sau do nhà sản xuất tự gán, nhờ đó địa chỉ được kỳ vọng là duy nhất trên toàn cầu.

Địa chỉ MAC cần thiết vì tầng mạng cần một cách để chuyển khung đến đúng giao diện vật lý trên một đoạn mạng chia sẻ. Tầng mạng làm việc với địa chỉ logic có cấu trúc phân cấp để định tuyến, nhưng khi đã xác định được chặng kế tiếp, việc giao khung cho đúng cổng vật lý lại là công việc của tầng liên kết dữ liệu.

Cần hiểu rõ hai tính chất của địa chỉ MAC. Thứ nhất, nó không có cấu trúc phân cấp theo vị trí địa lý, nên không thể dùng để định tuyến trên phạm vi lớn; nếu dùng MAC để định tuyến thì mọi router phải biết toàn bộ địa chỉ của toàn thế giới, điều này không khả thi. Thứ hai, địa chỉ MAC không nhất thiết cố định vĩnh viễn: nhiều hệ điều hành và phần mềm cho phép thay đổi địa chỉ này, và trong mạng ảo hóa, địa chỉ MAC được cấp phát động nên không còn phản ánh phần cứng thực.

### 1.3.2. IP Address

Địa chỉ IP (Internet Protocol address) là địa chỉ logic ở tầng mạng, có cấu trúc phân cấp gồm phần mạng và phần máy chủ, nhờ đó việc định tuyến có thể hoạt động theo nguyên tắc gộp nhóm. Một router không cần biết vị trí của từng máy trong mạng đích; nó chỉ cần biết đường đến mạng chứa máy đó.

Khác với địa chỉ MAC, địa chỉ IP được gán theo vị trí trong cấu trúc liên kết mạng, không theo phần cứng. Khi một máy được chuyển sang mạng khác, địa chỉ IP của nó phải thay đổi. Đây là lý do vì sao máy xách tay nhận được địa chỉ khác nhau khi kết nối vào các mạng Wi-Fi khác nhau.

### 1.3.3. IPv4 và IPv6

IPv4 sử dụng địa chỉ 32 bit, cho không gian địa chỉ khoảng 4,29 tỷ giá trị. Địa chỉ thường được viết dưới dạng bốn số thập phân cách nhau bằng dấu chấm, mỗi số trong khoảng 0 đến 255, ví dụ `192.168.1.10`. Cấu trúc địa chỉ bao gồm phần mạng xác định bởi mặt nạ và phần máy chủ xác định bởi các bit còn lại. Định dạng và cách xử lý gói tin IPv4 được quy định trong RFC 791.

Sự thiếu hụt địa chỉ IPv4 đã được dự đoán từ sớm và trở thành hiện thực khi Internet mở rộng. Các biện pháp tạm thời gồm dải địa chỉ riêng, biên dịch địa chỉ mạng và cấp phát theo nhu cầu thực tế (CIDR) đã kéo dài tuổi thọ của IPv4 nhưng không giải quyết tận gốc. IPv6 được thiết kế để loại bỏ giới hạn này.

IPv6 sử dụng địa chỉ 128 bit, viết dưới dạng tám nhóm bốn chữ số thập lục phân cách nhau bằng dấu hai chấm, ví dụ `2001:0db8:85a3:0000:0000:8a2e:0370:7334`, với quy ước nén các nhóm bằng không liên tiếp thành `::`. Không gian địa chỉ lớn đến mức có thể cấp địa chỉ toàn cầu cho từng thiết bị mà không cần biên dịch địa chỉ. Định dạng gói tin IPv6 được quy định trong RFC 8200.

| Tiêu chí | IPv4 | IPv6 |
|---|---|---|
| Độ dài địa chỉ | 32 bit | 128 bit |
| Ký hiệu | Bốn số thập phân | Tám nhóm thập lục phân |
| Không gian địa chỉ | Khoảng 4,29 tỷ | Khoảng 3,4 × 10^38 |
| Cấu hình địa chỉ | Thường thủ công hoặc DHCP | Hỗ trợ tự cấu hình không trạng thái (SLAAC) |
| Tiêu đề | 20 byte cơ bản, nhiều trường tùy chọn | 40 byte cố định, tùy chọn tách thành tiêu đề mở rộng |
| Kiểm tra tiêu đề | Có checksum ở tiêu đề | Không có checksum ở tiêu đề |
| Phân mảnh | Router có thể phân mảnh | Chỉ nút nguồn phân mảnh |
| Biên dịch địa chỉ | Cần thiết do thiếu địa chỉ | Không cần về mặt nguyên tắc |
| Hỗ trợ multicast | Có | Có, và là cơ chế cơ bản thay cho broadcast |

Sự khác biệt về phân mảnh có ý nghĩa thực tiễn. Trong IPv4, một router trên đường đi có thể phải chia gói tin lớn thành nhiều mảnh nếu chặng kế tiếp có MTU nhỏ hơn, và việc chia ở giữa đường làm giảm hiệu năng cũng như tăng khả năng mất toàn bộ gói khi một mảnh bị mất. Trong IPv6, nút nguồn phải tự phát hiện MTU của đường đi và chia gói trước khi gửi, nhờ đó router không phải xử lý thêm.

Trong thực tế, IPv4 và IPv6 cùng tồn tại. Các kỹ thuật chuyển đổi gồm chạy song song hai ngăn xếp giao thức trên cùng máy, đường hầm hóa IPv6 trong IPv4, và biên dịch địa chỉ giữa hai phiên bản.

### 1.3.4. Public IP và Private IP

Địa chỉ IP công cộng là địa chỉ được định tuyến trên Internet và phải duy nhất toàn cầu. Địa chỉ IP riêng là địa chỉ chỉ có ý nghĩa trong một miền quản trị và không được các router trên Internet chuyển tiếp.

RFC 1918 dành riêng ba khối địa chỉ IPv4 cho mạng riêng: `10.0.0.0/8`, `172.16.0.0/12` và `192.168.0.0/16`. Ngoài ra còn có khối `100.64.0.0/10` dùng cho biên dịch địa chỉ cấp nhà cung cấp, và `169.254.0.0/16` dùng cho tự cấu hình khi không có máy chủ cấp phát địa chỉ.

Cơ chế này cần thiết vì hai lý do. Một mặt nó tiết kiệm địa chỉ công cộng: hàng trăm máy trong một văn phòng có thể dùng chung một địa chỉ công cộng khi ra ngoài. Mặt khác nó tạo ra một lớp che chắn tự nhiên, vì máy bên ngoài không thể khởi tạo kết nối trực tiếp đến địa chỉ riêng khi chưa có quy tắc chuyển tiếp được cấu hình.

Trong IPv6, khái niệm địa chỉ riêng vẫn tồn tại dưới dạng địa chỉ cục bộ duy nhất (unique local address) trong khối `fc00::/7`, nhưng vì không gian địa chỉ dồi dào nên mỗi thiết bị thường có cả địa chỉ toàn cầu lẫn địa chỉ cục bộ liên kết.

### 1.3.5. Subnet Mask

Mặt nạ mạng con (subnet mask) là một dãy bit có độ dài bằng địa chỉ IP, trong đó các bit 1 liên tiếp ở bên trái đánh dấu phần mạng và các bit 0 ở bên phải đánh dấu phần máy chủ. Với `255.255.255.0`, 24 bit đầu thuộc phần mạng và 8 bit cuối thuộc phần máy chủ.

Mặt nạ cần thiết vì địa chỉ IP tự nó không cho biết đâu là ranh giới giữa phần mạng và phần máy chủ. Trong thời kỳ đầu, ranh giới được suy ra từ lớp địa chỉ (lớp A, B, C), nhưng cách này lãng phí vì một tổ chức cần 300 địa chỉ sẽ được cấp cả một khối lớp B gồm 65536 địa chỉ. Mặt nạ cho phép chia nhỏ linh hoạt.

Phép toán xác định mạng là phép AND theo bit giữa địa chỉ và mặt nạ. Ví dụ địa chỉ `192.168.10.37` với mặt nạ `255.255.255.0` cho kết quả `192.168.10.0`, đó là địa chỉ mạng chứa máy này. Hai máy được coi là cùng mạng con khi kết quả AND của chúng bằng nhau; nếu khác nhau, dữ liệu phải đi qua default gateway.

### 1.3.6. CIDR

Định tuyến liên miền không phân lớp (classless inter-domain routing, CIDR) là cách viết gộp mặt nạ và địa chỉ thành một biểu thức, ví dụ `192.168.10.0/24` nghĩa là địa chỉ mạng `192.168.10.0` với tiền tố 24 bit. Số sau dấu gạch chéo chính là số bit 1 liên tiếp của mặt nạ. Cơ chế này được quy định trong RFC 1519.

CIDR ra đời để giải quyết hai vấn đề của hệ thống lớp cũ: lãng phí không gian địa chỉ và bùng nổ kích thước bảng định tuyến. Nhờ CIDR, một nhà cung cấp dịch vụ có thể được cấp một khối lớn rồi chia nhỏ cho khách hàng, đồng thời các khối liên tiếp của cùng một nhà cung cấp có thể được gộp thành một mục duy nhất trong bảng định tuyến, kỹ thuật gọi là tổng hợp tuyến (route aggregation).

| Tiền tố | Mặt nạ tương ứng | Số địa chỉ khả dụng cho máy chủ |
|---|---|---|
| /8 | 255.0.0.0 | 16 777 214 |
| /16 | 255.255.0.0 | 65 534 |
| /24 | 255.255.255.0 | 254 |
| /25 | 255.255.255.128 | 126 |
| /26 | 255.255.255.192 | 62 |
| /30 | 255.255.255.252 | 2 |
| /31 | 255.255.255.254 | 2, dùng cho liên kết điểm-điểm theo RFC 3021 |
| /32 | 255.255.255.255 | 1, biểu diễn một máy đơn lẻ |

Số địa chỉ khả dụng nhỏ hơn số địa chỉ trong khối vì hai địa chỉ đầu và cuối của mỗi mạng con được dành riêng, trừ trường hợp đặc biệt `/31` và `/32` được quy định riêng trong RFC 3021 và trong ngữ cảnh định tuyến.

### 1.3.7. Network Address và Broadcast Address

Địa chỉ mạng (network address) là địa chỉ có toàn bộ bit phần máy chủ bằng 0. Địa chỉ này đại diện cho cả mạng con và không được gán cho một giao diện cụ thể. Ví dụ với `192.168.10.0/24`, địa chỉ `192.168.10.0` là địa chỉ mạng.

Địa chỉ quảng bá (broadcast address) là địa chỉ có toàn bộ bit phần máy chủ bằng 1, dùng để gửi dữ liệu đến mọi máy trong mạng con. Với `192.168.10.0/24`, đó là `192.168.10.255`. Gói tin gửi đến địa chỉ này được tầng liên kết dữ liệu chuyển thành khung quảng bá với địa chỉ MAC đích `FF:FF:FF:FF:FF:FF`.

Việc hiểu hai địa chỉ này cần thiết khi cấu hình thiết bị và khi chẩn đoán sự cố. Gán địa chỉ mạng hoặc địa chỉ quảng bá cho một máy là lỗi cấu hình phổ biến, và nhiều hệ điều hành sẽ từ chối hoặc gây hành vi không xác định.

IPv6 không có broadcast; chức năng tương đương được thực hiện bằng multicast đến nhóm `ff02::1` là tất cả các nút trên liên kết cục bộ.

### 1.3.8. Default Gateway

Cổng mặc định (default gateway) là địa chỉ của router mà máy gửi gói tin đến khi đích không nằm trong mạng con của mình. Máy không cần biết toàn bộ bảng định tuyến của Internet; nó chỉ cần biết hai điều: các đích trong cùng mạng con thì gửi trực tiếp, mọi đích khác thì gửi cho cổng mặc định.

Cơ chế này là biểu hiện của nguyên tắc định tuyến mặc định (default route) trong bảng định tuyến, ký hiệu là `0.0.0.0/0` với IPv4. Router biên của một tổ chức cũng dùng nguyên tắc tương tự: nếu không có tuyến cụ thể hơn cho đích, gói tin được đẩy lên nhà cung cấp dịch vụ.

Điều quan trọng là cổng mặc định phải nằm trong cùng mạng con với máy. Lý do là để gửi gói tin cho gateway, máy phải đóng gói nó vào một khung ở tầng liên kết dữ liệu, mà việc này đòi hỏi địa chỉ MAC của gateway, được tìm thông qua giao thức phân giải địa chỉ. Nếu gateway nằm ngoài mạng con, máy sẽ không thể gửi khung trực tiếp đến nó.

### 1.3.9. Port Number

Số hiệu cổng (port number) là một số nguyên 16 bit nằm trong tiêu đề của tầng giao vận, dùng để phân biệt các tiến trình trên cùng một máy. Trong khi địa chỉ IP đưa gói tin đến đúng máy, số hiệu cổng đưa dữ liệu đến đúng chương trình bên trong máy đó.

Không có cơ chế cổng thì một máy không thể chạy đồng thời nhiều dịch vụ mạng, vì tầng giao vận không biết dữ liệu đến thuộc về tiến trình nào. Cổng tạo ra không gian tên riêng cho từng tiến trình, và cặp địa chỉ cùng cổng tạo thành một điểm cuối duy nhất.

Không gian cổng được chia thành ba dải theo quy ước của IANA. Dải từ 0 đến 1023 là cổng hệ thống (well-known port), dành cho các dịch vụ chuẩn như HTTP trên 80, HTTPS trên 443, DNS trên 53, SSH trên 22. Dải từ 1024 đến 49151 là cổng đăng ký (registered port), dùng cho các ứng dụng đã đăng ký với IANA. Dải từ 49152 đến 65535 là cổng động hoặc cổng tạm thời (ephemeral port), được hệ điều hành cấp cho phía máy khách khi khởi tạo kết nối.

| Dải cổng | Tên gọi | Đặc điểm sử dụng |
|---|---|---|
| 0 – 1023 | Well-known | Cần quyền đặc biệt để lắng nghe trên phần lớn hệ điều hành Unix |
| 1024 – 49151 | Registered | Dùng cho dịch vụ ứng dụng, không cần quyền đặc biệt |
| 49152 – 65535 | Dynamic / Ephemeral | Cấp tạm thời cho phía khởi tạo kết nối |

Một điểm dễ nhầm là cổng phía máy chủ và cổng phía máy khách có vai trò khác nhau. Máy chủ lắng nghe trên một cổng cố định để máy khách biết đường tìm đến, còn máy khách dùng cổng tạm thời do hệ điều hành cấp, có thể khác nhau mỗi lần kết nối.

### 1.3.10. Socket Address

Địa chỉ socket (socket address) là cấu trúc dữ liệu kết hợp địa chỉ IP và số hiệu cổng, đủ để xác định duy nhất một điểm cuối của giao tiếp. Trong lập trình, cấu trúc này xuất hiện dưới dạng `struct sockaddr_in` cho IPv4, `struct sockaddr_in6` cho IPv6 và `struct sockaddr_storage` đủ lớn cho mọi loại.

Một kết nối TCP được xác định bởi bộ bốn gồm địa chỉ và cổng nguồn cùng địa chỉ và cổng đích. Điều này giải thích vì sao một máy chủ có thể phục vụ hàng nghìn kết nối đồng thời trên cùng một cổng: mỗi kết nối có bộ bốn khác nhau, và hệ điều hành phân biệt chúng bằng thành phần cổng nguồn hoặc địa chỉ nguồn khác nhau.

### 1.3.11. So sánh MAC Address, IP Address và Port Number

| Tiêu chí | MAC Address | IP Address | Port Number |
|---|---|---|---|
| Tầng hoạt động | Liên kết dữ liệu | Mạng | Giao vận |
| Độ dài | 48 bit thường dùng | 32 bit với IPv4, 128 bit với IPv6 | 16 bit |
| Phạm vi duy nhất | Trong một miền quảng bá | Toàn bộ liên mạng | Trong một máy |
| Có phân cấp | Không | Có, theo tiền tố mạng | Không, chỉ là chỉ số tiến trình |
| Thay đổi khi di chuyển | Giữ nguyên theo giao diện | Thay đổi theo mạng kết nối | Không áp dụng |
| Do ai gán | Nhà sản xuất hoặc phần mềm | Quản trị viên hoặc DHCP | Hệ điều hành hoặc ứng dụng |
| Mục đích chính | Giao khung cho đúng cổng vật lý | Định tuyến giữa các mạng | Phân biệt tiến trình |

Sự khác biệt cốt lõi nằm ở phạm vi hiệu lực. Địa chỉ MAC chỉ có ý nghĩa trong một đoạn mạng mà các thiết bị nhận được khung của nhau; địa chỉ IP có ý nghĩa xuyên suốt liên mạng; số hiệu cổng chỉ có ý nghĩa bên trong một máy. Vì vậy cùng một gói dữ liệu mang cả ba loại thông tin, và mỗi tầng chỉ sử dụng loại địa chỉ thuộc phạm vi của mình.

## 1.4. Network Infrastructure

Hạ tầng mạng (network infrastructure) là tập hợp thiết bị vật lý và giao diện phần mềm biến các kết nối điểm-điểm thành một hệ thống truyền thông hoàn chỉnh. Mỗi thành phần đảm nhận một phần việc theo tầng hoạt động của nó, và hiểu vai trò của từng thành phần giúp xác định chính xác nơi xảy ra sự cố.

### 1.4.1. Network Interface Card

Card giao diện mạng (network interface card, NIC) là phần cứng hoặc phần mềm mô phỏng phần cứng kết nối máy tính với môi trường truyền dẫn. Card này chịu trách nhiệm chuyển dữ liệu giữa bộ nhớ của máy và tín hiệu trên đường truyền, thực hiện đóng khung, tính mã kiểm tra và lọc khung theo địa chỉ MAC.

Một điểm kỹ thuật quan trọng là card mạng thường có bộ đệm riêng và có khả năng xử lý ngắt. Khi nhận được khung, card ghi dữ liệu vào bộ đệm rồi phát ngắt để hệ điều hành biết có dữ liệu mới. Cơ chế gộp ngắt (interrupt coalescing) được dùng để giảm số lần ngắt khi lưu lượng lớn, đổi lại làm tăng độ trễ nhỏ.

Các tính năng nâng cao thường được chuyển xuống card để giảm tải cho CPU gồm tính checksum, phân đoạn gói lớn (large send offload) và phân tán lưu lượng theo nhiều hàng đợi (receive side scaling). Những tính năng này giải thích vì sao khi phân tích gói tin bằng công cụ bắt gói trên máy, đôi khi thấy checksum sai hoặc gói lớn hơn MTU: đó là dữ liệu trước khi card xử lý.

### 1.4.2. Switch

Switch là thiết bị hoạt động chủ yếu ở tầng liên kết dữ liệu, có nhiệm vụ chuyển khung từ cổng nhận sang đúng cổng chứa thiết bị đích. Switch duy trì một bảng địa chỉ MAC ánh xạ địa chỉ MAC sang số hiệu cổng, được xây dựng bằng cách ghi nhận địa chỉ nguồn của các khung đi qua.

Cơ chế này thay thế hub, thiết bị chỉ sao chép tín hiệu ra mọi cổng. Với hub, mọi thiết bị chia sẻ một miền va chạm và phải tranh chấp đường truyền theo giao thức phát hiện va chạm; với switch, mỗi cổng là một miền va chạm riêng và các cặp thiết bị có thể truyền đồng thời. Đây là lý do switch trở thành thiết bị chuẩn trong mạng cục bộ.

Một khái niệm cần phân biệt là miền quảng bá (broadcast domain). Switch chuyển tiếp khung quảng bá ra mọi cổng, do đó toàn bộ các thiết bị nối vào một switch hoặc một chuỗi switch không có chia tách sẽ nằm trong cùng miền quảng bá. Mạng LAN ảo (VLAN) được dùng để chia một switch vật lý thành nhiều miền quảng bá logic độc lập.

Khi switch chưa biết địa chỉ MAC đích, nó tạm thời chuyển khung ra mọi cổng, kỹ thuật gọi là flooding. Nếu đích đã có trong bảng, switch chỉ chuyển ra cổng tương ứng, gọi là forwarding. Nếu khung đến và đi trên cùng một cổng, switch hủy khung, gọi là filtering.

### 1.4.3. Router

Router là thiết bị hoạt động ở tầng mạng, có nhiệm vụ chuyển gói tin giữa các mạng khác nhau dựa trên địa chỉ IP đích. Router duy trì bảng định tuyến gồm các mục là tiền tố mạng cùng cổng ra và chặng kế tiếp, và với mỗi gói tin đến, nó thực hiện tra cứu theo nguyên tắc khớp dài nhất (longest prefix match).

Nguyên tắc khớp dài nhất cần thiết vì có nhiều tuyến có thể cùng khớp với một địa chỉ đích. Ví dụ bảng có tuyến mặc định `/0` và tuyến `192.168.0.0/16`; gói tin đến `192.168.10.5` khớp cả hai, nhưng router chọn tuyến `/16` vì tiền tố dài hơn, tức là cụ thể hơn.

Router thực hiện hai chức năng khác nhau cần phân biệt. Định tuyến (routing) là quá trình xây dựng bảng định tuyến, có thể do quản trị viên cấu hình tĩnh hoặc do giao thức định tuyến động thực hiện, và diễn ra ở thang thời gian giây đến phút. Chuyển tiếp (forwarding) là quá trình tra bảng và đẩy gói tin ra cổng ra, diễn ra cho từng gói tin ở thang thời gian micro giây.

Mỗi lần chuyển tiếp, router giảm trường thời gian sống (time to live, TTL) trong tiêu đề IP đi một đơn vị. Khi TTL về 0, gói tin bị hủy và router gửi thông điệp lỗi về nguồn. Cơ chế này ngăn gói tin lặp vô hạn khi bảng định tuyến có lỗi tạo thành vòng.

### 1.4.4. Gateway

Gateway là khái niệm chỉ thiết bị hoặc chức năng làm điểm chuyển tiếp giữa hai hệ thống khác nhau về giao thức hoặc kiến trúc. Trong ngữ cảnh mạng IP, từ gateway thường được dùng để chỉ router mặc định của một máy hoặc của một mạng.

Cần phân biệt ba nghĩa thường gặp. Cổng mặc định (default gateway) là router mà máy gửi gói tin khi đích nằm ngoài mạng con. Cổng biên (border gateway) là router kết nối mạng của tổ chức với nhà cung cấp dịch vụ. Cổng giao thức (protocol gateway) là thành phần chuyển đổi giữa hai giao thức khác nhau, ví dụ một thành phần nhận yêu cầu HTTP và chuyển thành lời gọi đến một hệ thống cũ dùng giao thức riêng.

Điểm chung của mọi nghĩa là vai trò trung gian: gateway không chỉ chuyển tiếp dữ liệu mà còn có thể thay đổi hình thức của dữ liệu để hai bên không tương thích vẫn giao tiếp được.

### 1.4.5. Modem

Modem (modulator-demodulator) là thiết bị chuyển đổi giữa tín hiệu số của máy tính và tín hiệu phù hợp với môi trường truyền dẫn của nhà cung cấp dịch vụ. Với đường điện thoại truyền thống, modem chuyển bit thành âm thanh trong dải tần cho phép. Với cáp đồng trục hoặc cáp quang, modem thực hiện điều chế tín hiệu ở tần số cao để truyền đồng thời nhiều kênh.

Trong các kết nối hiện đại, modem thường được tích hợp chung với router trong một thiết bị, khiến người dùng khó phân biệt. Sự khác biệt về chức năng vẫn rõ ràng: modem làm việc ở tầng vật lý và tầng liên kết dữ liệu để đưa tín hiệu ra đường truyền của nhà mạng, còn router làm việc ở tầng mạng để chia sẻ kết nối đó cho nhiều thiết bị trong nhà.

### 1.4.6. Firewall

Tường lửa (firewall) là thành phần kiểm soát lưu lượng dựa trên tập hợp quy tắc, quyết định cho phép, từ chối hoặc ghi nhật ký từng gói tin hoặc từng kết nối. Tường lửa cần thiết vì không phải mọi lưu lượng đến máy đều hợp lệ; các cổng không dùng đến nên bị chặn để giảm bề mặt tấn công.

Tường lửa lọc gói (packet filter) làm việc ở tầng mạng và tầng giao vận, ra quyết định dựa trên địa chỉ, cổng, giao thức và trạng thái kết nối. Tường lửa có trạng thái (stateful firewall) ghi nhớ các kết nối đã thiết lập để tự động cho phép gói tin phản hồi mà không cần quy tắc riêng. Tường lửa ở tầng ứng dụng (application firewall) đọc nội dung để phát hiện mẫu tấn công, đổi lại chi phí xử lý cao hơn nhiều.

Một điểm cần lưu ý là tường lửa không phải là cơ chế bảo mật duy nhất và không thể thay thế việc xác thực ứng dụng. Tường lửa chỉ kiểm soát việc đến được hay không, không kiểm tra người gửi có quyền hay không.

### 1.4.7. Access Point

Điểm truy cập (access point) là thiết bị cầu nối giữa mạng không dây và mạng có dây. Nó nhận khung từ các thiết bị không dây qua sóng vô tuyến và chuyển chúng vào mạng Ethernet, đồng thời làm ngược lại cho chiều ngược.

Về mặt logic, access point hoạt động như một switch ở tầng liên kết dữ liệu, vì các thiết bị không dây và thiết bị có dây nối vào cùng access point thường nằm trong cùng một miền quảng bá. Về mặt vật lý, access point phải giải quyết bài toán truy cập môi trường chia sẻ, vì sóng vô tuyến là môi trường mà nhiều thiết bị cùng dùng và không thể phát đồng thời mà không gây nhiễu.

Một điểm khác biệt so với mạng có dây là tính không ổn định của đường truyền. Tín hiệu không dây bị suy hao theo khoảng cách, bị vật cản và bị nhiễu từ các nguồn khác, nên tỷ lệ mất khung ở tầng liên kết dữ liệu cao hơn nhiều so với cáp. Tầng liên kết dữ liệu không dây vì vậy có cơ chế xác nhận và truyền lại riêng ở cấp khung.

### 1.4.8. Network Interface

Giao diện mạng (network interface) là điểm mà phần mềm truy cập vào mạng, biểu hiện dưới dạng một tên logic như `eth0`, `wlan0` trên Unix hoặc một tên dài trong danh sách giao diện trên Windows. Mỗi giao diện có địa chỉ MAC, có thể có nhiều địa chỉ IP và có các tham số riêng như MTU, chế độ hoạt động và thống kê lưu lượng.

Cần phân biệt giao diện với card mạng vật lý. Giao diện là thực thể phần mềm do hệ điều hành quản lý; một card mạng vật lý có thể tương ứng với một giao diện, nhưng nhiều giao diện có thể không gắn với phần cứng nào. Giao diện loopback (`lo` trên Unix, cũng tồn tại trên Windows) là ví dụ điển hình: nó cho phép máy tự giao tiếp với chính mình, thường dùng địa chỉ `127.0.0.1` hoặc `::1`, và lưu lượng trên giao diện này không bao giờ ra khỏi máy.

Giao diện ảo (virtual interface) còn được dùng cho nhiều mục đích khác, gồm giao diện đường hầm, giao diện cầu nối và giao diện cho máy ảo. Với ứng dụng, sự khác biệt giữa các loại giao diện thường không quan trọng, vì tất cả đều được truy cập qua cùng một giao diện lập trình.

### 1.4.9. Vai trò của từng thành phần trong quá trình truyền dữ liệu

Để thấy rõ sự phối hợp, có thể xét một máy tính gửi yêu cầu đến một máy chủ nằm ngoài mạng cục bộ. Card mạng của máy chuyển dữ liệu từ bộ nhớ thành tín hiệu. Switch trong mạng cục bộ nhận khung, tra bảng MAC và chuyển đến cổng nối với router. Router nhận gói tin, tra bảng định tuyến, giảm TTL, tạo khung mới với địa chỉ MAC của chặng kế tiếp và đẩy ra giao diện hướng về nhà cung cấp dịch vụ. Modem chuyển tín hiệu sang dạng phù hợp với đường truyền của nhà mạng. Các router trung gian tiếp tục quá trình này cho đến khi gói tin vào mạng của đích, qua switch của đích và đến card mạng của máy chủ.

Tường lửa có thể can thiệp ở bất kỳ điểm nào trên đường đi và có thể chặn gói tin. Access point tham gia khi một trong hai phía dùng kết nối không dây. Gateway giao thức chỉ tham gia khi hai phía dùng giao thức ứng dụng khác nhau. Mỗi thành phần vì vậy có phạm vi trách nhiệm rõ ràng, và khi chẩn đoán sự cố, việc xác định lỗi nằm ở thành phần nào thường quan trọng hơn việc xác định lỗi thuộc tầng nào.

## 1.5. Network Communication Mechanisms

Các cơ chế truyền thông là những quy tắc biến tập hợp thiết bị rời rạc thành một hệ thống có khả năng đưa dữ liệu từ nguồn đến đích một cách hiệu quả. Mỗi cơ chế giải quyết một vấn đề riêng, và nhiều cơ chế phải phối hợp để một gói tin có thể đi từ một máy tính ở Hà Nội đến một máy chủ ở Frankfurt.

### 1.5.1. Circuit Switching và Packet Switching

Chuyển mạch kênh (circuit switching) là phương pháp thiết lập một đường truyền vật lý hoặc logic dành riêng cho toàn bộ thời gian của phiên giao tiếp. Mạng điện thoại truyền thống là ví dụ điển hình: khi gọi điện, tổng đài thiết lập một đường nối xuyên suốt, và đường nối này giữ nguyên tài nguyên dù hai bên có im lặng hay không.

Ưu điểm của phương pháp này là chất lượng ổn định: băng thông và độ trễ được bảo đảm vì không có ai tranh chấp tài nguyên đã dành riêng. Nhược điểm là lãng phí: khi hai bên không nói gì, tài nguyên vẫn bị chiếm, và số kết nối đồng thời bị giới hạn bởi số kênh vật lý sẵn có.

Chuyển mạch gói (packet switching) chia dữ liệu thành các gói độc lập, mỗi gói mang địa chỉ đích và có thể đi theo đường khác nhau. Các gói dùng chung đường truyền theo kiểu thống kê, nghĩa là tài nguyên được cấp khi có dữ liệu cần gửi chứ không được giữ trước.

| Tiêu chí | Circuit Switching | Packet Switching |
|---|---|---|
| Cấp phát tài nguyên | Dành riêng cho suốt phiên | Chia sẻ theo nhu cầu từng gói |
| Độ trễ | Ổn định, thấp | Thay đổi tùy tải mạng |
| Hiệu quả sử dụng đường truyền | Thấp khi lưu lượng thưa | Cao nhờ dùng chung |
| Khả năng chịu lỗi | Kém, đứt một chặng là mất kết nối | Tốt, gói tin tự đi đường khác |
| Chi phí thiết lập | Cao, cần thiết lập trước | Thấp, gửi ngay được |
| Ví dụ | Mạng điện thoại truyền thống | Internet, mạng IP |

Cái giá của chuyển mạch gói là mất mát và biến động. Khi nhiều luồng cùng dùng một đường truyền, hàng đợi tại router có thể đầy và gói tin bị hủy. Đây chính là lý do cần có các cơ chế phát hiện và xử lý mất gói ở tầng trên, như truyền lại trong TCP hay bù trừ trong các giao thức thời gian thực.

### 1.5.2. Routing

Định tuyến (routing) là quá trình xác định đường đi cho gói tin qua liên mạng. Định tuyến có thể là tĩnh, do quản trị viên cấu hình bảng định tuyến bằng tay, hoặc động, do các giao thức định tuyến tự trao đổi thông tin về cấu trúc mạng.

Định tuyến tĩnh đơn giản và dễ kiểm soát nhưng không thích ứng khi liên kết hỏng hoặc cấu trúc mạng thay đổi. Định tuyến động giải quyết vấn đề đó bằng cách để các router trao đổi thông tin và tự tính lại đường đi.

Các giao thức định tuyến nội miền (interior gateway protocol) hoạt động trong phạm vi một hệ thống tự trị. OSPF là giao thức trạng thái liên kết, trong đó mỗi router xây dựng bản đồ đầy đủ của miền và tính đường đi ngắn nhất bằng thuật toán Dijkstra. RIP là giao thức vectơ khoảng cách, trong đó mỗi router chỉ biết khoảng cách đến các đích và học dần từ hàng xóm. EIGRP là giao thức lai của Cisco, kết hợp đặc điểm của cả hai cách tiếp cận.

Giao thức định tuyến ngoại miền (exterior gateway protocol) hoạt động giữa các hệ thống tự trị. BGP là giao thức duy nhất được dùng phổ biến cho mục đích này. BGP không chọn đường theo tiêu chí ngắn nhất mà theo chính sách thương mại: mỗi hệ thống tự trị quyết định quảng bá tuyến nào và chấp nhận tuyến nào dựa trên thỏa thuận với các bên. Đây là lý do vì sao đường đi trên Internet không nhất thiết là đường ngắn nhất về mặt địa lý.

```mermaid
flowchart LR
    A["Host A<br/>10.1.1.5"] --> R1["Router 1<br/>default route"]
    R1 --> R2["Router 2<br/>ISP"]
    R2 --> R3["Router 3<br/>Destination AS"]
    R3 --> B["Host B<br/>203.0.113.7"]
```

### 1.5.3. Forwarding

Chuyển tiếp (forwarding) là hành động cụ thể của router đối với từng gói tin: tra bảng định tuyến, chọn cổng ra, giảm TTL, tính lại checksum tiêu đề và tạo khung mới cho chặng kế tiếp.

Cần phân biệt rõ định tuyến và chuyển tiếp vì chúng khác nhau về bản chất và thang thời gian. Định tuyến là quá trình phân tán xây dựng tri thức về cấu trúc mạng, diễn ra chậm và có thể mất hàng chục giây đến hàng phút để hội tụ sau một thay đổi. Chuyển tiếp là thao tác trên từng gói tin, phải hoàn thành trong vài micro giây để đạt tốc độ hàng triệu gói mỗi giây.

Để tăng tốc chuyển tiếp, nhiều router dùng bộ nhớ đệm chuyển tiếp nhanh (fast path cache) lưu kết quả tra cứu gần nhất, hoặc dùng bảng chuyển tiếp phần cứng chuyên dụng. Các bộ chuyển mạch trung tâm dữ liệu hiện đại dùng phần cứng chuyên dụng để chuyển tiếp ở tốc độ đường truyền mà không cần CPU can thiệp.

### 1.5.4. ARP

Giao thức phân giải địa chỉ (address resolution protocol, ARP) giải quyết bài toán chuyển từ địa chỉ IP sang địa chỉ MAC trong phạm vi một mạng cục bộ, và được quy định trong RFC 826. Vấn đề đặt ra là tầng mạng biết địa chỉ IP đích, nhưng để đóng gói thành khung, tầng liên kết dữ liệu cần địa chỉ MAC của chặng kế tiếp.

Cơ chế hoạt động như sau. Máy gửi kiểm tra bộ nhớ đệm ARP cục bộ. Nếu không có mục tương ứng, nó phát một khung quảng bá chứa địa chỉ IP cần tìm. Mọi máy trong mạng con nhận được khung; máy nào có địa chỉ IP đó trả lời trực tiếp bằng địa chỉ MAC của mình. Máy gửi lưu kết quả vào bộ nhớ đệm kèm thời hạn rồi dùng địa chỉ MAC đó để đóng gói khung.

```mermaid
sequenceDiagram
    participant A as Host A
    participant N as Broadcast (all hosts)
    participant B as Host B
    A->>N: ARP Request: Ai giữ 192.168.1.20?
    N->>B: Chuyển quảng bá đến mọi máy
    B->>A: ARP Reply: Tôi giữ, MAC là 00:1A:2B:3C:4D:5E
    Note over A: Lưu vào ARP cache có thời hạn
```

Cần hiểu rõ hai giới hạn của ARP. Thứ nhất, ARP chỉ hoạt động trong phạm vi một mạng con; nếu đích nằm ngoài, máy sẽ tìm MAC của cổng mặc định chứ không tìm MAC của đích. Thứ hai, ARP không có cơ chế xác thực, nên kẻ tấn công có thể gửi trả lời giả để chuyển hướng lưu lượng, kỹ thuật gọi là đầu độc bộ nhớ đệm ARP (ARP cache poisoning). Các biện pháp phòng vệ gồm bảng ARP tĩnh cho các thiết bị quan trọng và tính năng bảo vệ trên switch.

### 1.5.5. NAT

Biên dịch địa chỉ mạng (network address translation, NAT) là cơ chế thay đổi địa chỉ IP trong tiêu đề gói tin khi gói tin đi qua một thiết bị biên, được mô tả trong RFC 3022. Dạng phổ biến nhất là biên dịch địa chỉ và cổng (network address and port translation, NAPT), trong đó nhiều máy trong mạng riêng chia sẻ một địa chỉ IP công cộng, và mỗi kết nối được phân biệt bằng cổng nguồn khác nhau.

Cơ chế cần thiết vì số địa chỉ IPv4 có hạn trong khi số thiết bị cần kết nối Internet tăng nhanh. Khi một máy trong mạng riêng gửi gói tin ra ngoài, router biên thay địa chỉ nguồn bằng địa chỉ công cộng của mình và thay cổng nguồn bằng một cổng do nó cấp, đồng thời ghi lại ánh xạ. Khi nhận được gói tin phản hồi, router dùng cổng đích để tra bảng ánh xạ và trả gói tin về đúng máy nội bộ.

| Loại NAT | Mô tả | Trường hợp dùng |
|---|---|---|
| Static NAT | Ánh xạ cố định một địa chỉ riêng sang một địa chỉ công cộng | Máy chủ cần truy cập từ ngoài |
| Dynamic NAT | Ánh xạ từ một nhóm địa chỉ riêng sang một nhóm địa chỉ công cộng theo nhu cầu | Mạng có nhiều địa chỉ công cộng |
| PAT / NAPT | Nhiều máy riêng chia sẻ một địa chỉ công cộng, phân biệt bằng cổng | Kết nối Internet gia đình, văn phòng |
| Port forwarding | Chuyển tiếp gói tin đến một cổng cụ thể vào một máy nội bộ | Chạy máy chủ sau router gia đình |

NAT có những hệ quả kỹ thuật quan trọng cần biết khi lập trình. Thứ nhất, một máy bên ngoài không thể chủ động khởi tạo kết nối vào máy bên trong nếu chưa có quy tắc chuyển tiếp, do đó các ứng dụng cần nhận kết nối phải dùng kỹ thuật đảo ngược kết nối hoặc dịch vụ trung gian. Thứ hai, NAT làm hỏng các giao thức nhúng địa chỉ IP trong phần dữ liệu, vì router không sửa được địa chỉ nằm ngoài tiêu đề. Thứ ba, trạng thái NAT phải được duy trì, nên khi router khởi động lại, các kết nối đang mở bị mất.

### 1.5.6. DHCP

Giao thức cấu hình máy chủ động (dynamic host configuration protocol, DHCP) tự động cấp phát địa chỉ IP và các tham số cấu hình mạng cho thiết bị khi chúng tham gia mạng. Các tham số này gồm địa chỉ IP, mặt nạ mạng con, cổng mặc định, địa chỉ máy chủ DNS và thời hạn sử dụng địa chỉ.

Cơ chế hoạt động gồm bốn bước thường được mô tả bằng bốn chữ cái DORA. Máy khách phát hiện mạng (discover) bằng cách gửi quảng bá tìm máy chủ DHCP. Máy chủ đề nghị (offer) một địa chỉ cụ thể. Máy khách yêu cầu (request) địa chỉ đó. Máy chủ xác nhận (acknowledge) và ghi nhận việc cấp phát.

Địa chỉ được cấp có thời hạn gọi là thời gian thuê (lease time). Trước khi hết hạn, máy khách xin gia hạn. Nếu không gia hạn được, máy phải ngừng sử dụng địa chỉ. Cơ chế này cho phép tái sử dụng địa chỉ của các thiết bị không còn kết nối, đồng thời tránh việc địa chỉ bị chiếm giữ vô thời hạn.

DHCP cần thiết vì cấu hình thủ công không khả thi ở quy mô lớn. Việc gõ sai một trong bốn tham số sẽ khiến máy không vào được mạng, và khi máy di chuyển giữa các mạng, cấu hình phải thay đổi theo. Trong thực tế, địa chỉ tĩnh vẫn được dùng cho máy chủ, router và thiết bị mạng quan trọng để bảo đảm địa chỉ không thay đổi.

Trong IPv6, DHCPv6 tồn tại song song với cơ chế tự cấu hình địa chỉ không trạng thái (stateless address autoconfiguration, SLAAC), trong đó thiết bị tự tạo địa chỉ từ tiền tố do router quảng bá và định danh giao diện của mình.

### 1.5.7. DNS

Hệ thống tên miền (domain name system, DNS) là hệ thống phân tán chuyển đổi tên miền dễ nhớ thành địa chỉ IP và cung cấp các thông tin khác về tên miền. Con người ghi nhớ tên như `example.com`, nhưng tầng mạng chỉ làm việc với địa chỉ IP, nên cần một cơ chế ánh xạ giữa hai dạng.

DNS hoạt động theo cấu trúc phân cấp. Ở đỉnh là các máy chủ gốc (root server) biết địa chỉ của máy chủ quản lý từng tên miền cấp cao nhất như `.com`, `.vn`. Máy chủ cấp cao nhất biết máy chủ có thẩm quyền cho từng tên miền cấp hai. Máy chủ có thẩm quyền giữ bản ghi thật của tên miền.

Khi một máy khách cần phân giải tên, nó hỏi máy chủ DNS được cấu hình. Máy chủ này có thể trả lời từ bộ nhớ đệm nếu đã có kết quả, hoặc thực hiện truy vấn đệ quy qua các cấp. Kết quả được lưu trong bộ nhớ đệm theo thời gian sống (time to live, TTL) do máy chủ có thẩm quyền quy định.

Các loại bản ghi quan trọng gồm bản ghi A ánh xạ tên sang địa chỉ IPv4, bản ghi AAAA ánh xạ sang địa chỉ IPv6, bản ghi CNAME tạo bí danh, bản ghi MX chỉ định máy chủ thư, bản ghi NS chỉ định máy chủ có thẩm quyền và bản ghi TXT chứa văn bản tùy ý.

Một điểm cần nhớ khi lập trình là DNS có độ trễ riêng và có thể thất bại độc lập với kết nối mạng. Kết quả phân giải cũng có thể thay đổi giữa các lần tra cứu do cân bằng tải hoặc do bộ nhớ đệm, nên không nên giả định một tên miền luôn ứng với một địa chỉ cố định. Thư viện chuẩn cung cấp hàm phân giải đồng bộ, và việc gọi hàm này trong luồng xử lý sự kiện có thể gây chặn toàn bộ vòng lặp.

### 1.5.8. MTU

Đơn vị truyền tối đa (maximum transmission unit, MTU) là kích thước lớn nhất của một đơn vị dữ liệu mà một liên kết có thể mang trong một khung. Với Ethernet, MTU phổ biến là 1500 byte, không tính tiêu đề của khung.

MTU là giới hạn vật lý và cấu hình, không phải giới hạn logic. Nếu dữ liệu cần truyền lớn hơn MTU, nó phải được chia nhỏ hoặc phải được đóng gói ở tầng trên theo cách phù hợp. Kích thước tối đa của datagram IP là 65535 byte, nhưng không liên kết nào có thể truyền một đơn vị lớn như vậy trong một khung, nên phân mảnh là điều không thể tránh khỏi với dữ liệu lớn.

Một khái niệm liên quan là MTU của đường đi (path MTU), tức là MTU nhỏ nhất trên toàn bộ đường đi giữa hai đầu. Đường đi có thể đi qua các liên kết có MTU nhỏ hơn, ví dụ đường hầm hoặc kết nối PPPoE thường có MTU nhỏ hơn 1500.

Với TCP, kích thước phân đoạn tối đa (maximum segment size, MSS) được thương lượng khi thiết lập kết nối, thường bằng MTU trừ đi kích thước tiêu đề IP và tiêu đề TCP. Trên Ethernet với IPv4, MSS điển hình là 1460 byte. Việc chọn MSS đúng giúp tránh phân mảnh IP, vì TCP đã chia dữ liệu thành các đoạn vừa với MTU.

### 1.5.9. Fragmentation

Phân mảnh (fragmentation) là quá trình chia một gói tin lớn thành nhiều mảnh nhỏ hơn để có thể truyền qua liên kết có MTU nhỏ hơn kích thước gói tin.

Trong IPv4, router trên đường đi có thể phân mảnh gói tin khi chặng kế tiếp không chứa được. Mỗi mảnh mang trường độ lệch (fragment offset) xác định vị trí của mảnh trong gói gốc và cờ chỉ ra còn mảnh phía sau hay không. Máy đích tập hợp các mảnh lại thành gói gốc. Nếu bất kỳ mảnh nào bị mất, toàn bộ gói tin bị hủy vì không thể tái tạo đủ dữ liệu.

Trong IPv6, router không được phép phân mảnh. Nút nguồn phải tự phát hiện MTU của đường đi bằng cách gửi gói tin có kích thước tăng dần và nhận thông điệp lỗi khi quá lớn, kỹ thuật gọi là phát hiện MTU đường đi (path MTU discovery), được quy định trong RFC 1191 cho IPv4 và RFC 8201 cho IPv6. Cách này hiệu quả hơn vì việc chia nhỏ được thực hiện một lần ở nguồn, có thể kết hợp với phân đoạn của TCP để tránh phân mảnh IP hoàn toàn.

| Tiêu chí | IPv4 | IPv6 |
|---|---|---|
| Router được phân mảnh | Có | Không |
| Nơi phân mảnh | Router hoặc nguồn | Chỉ nguồn |
| Thông tin tập hợp | Trường offset và cờ more fragments | Tiêu đề mở rộng phân mảnh |
| Hệ quả khi một mảnh mất | Hủy toàn bộ gói | Hủy toàn bộ gói |

Phân mảnh là nguyên nhân của nhiều vấn đề thực tế. Nó làm tăng chi phí xử lý vì mỗi mảnh mang tiêu đề riêng, làm tăng khả năng mất toàn bộ gói, và gây khó khăn cho các thiết bị trung gian như tường lửa hoặc NAT vì chúng phải xử lý từng mảnh độc lập.

### 1.5.10. Packet và Frame

Gói tin (packet) và khung (frame) thường bị dùng lẫn lộn, nhưng chúng là đơn vị dữ liệu của hai tầng khác nhau và có phạm vi tồn tại khác nhau.

Gói tin là đơn vị dữ liệu của tầng mạng, gồm tiêu đề IP và phần dữ liệu. Gói tin tồn tại từ nguồn đến đích và không bị tạo lại ở các router, dù một số trường như TTL và checksum tiêu đề bị sửa.

Khung là đơn vị dữ liệu của tầng liên kết dữ liệu, gồm tiêu đề của tầng liên kết dữ liệu, gói tin bên trong và mã kiểm tra ở cuối. Khung chỉ tồn tại trên một chặng. Ở mỗi router, khung cũ bị bóc ra và khung mới được tạo với địa chỉ MAC của chặng kế tiếp.

| Tiêu chí | Packet | Frame |
|---|---|---|
| Tầng | Mạng | Liên kết dữ liệu |
| Địa chỉ mang theo | Địa chỉ IP | Địa chỉ MAC |
| Phạm vi tồn tại | Từ nguồn đến đích | Chỉ một chặng |
| Có bị tạo lại trên đường | Không, chỉ sửa vài trường | Có, ở mỗi router |
| Kích thước giới hạn bởi | Kích thước datagram IP | MTU của liên kết |

Sự phân biệt này có ý nghĩa khi phân tích sự cố. Nếu bảng thống kê trên switch báo lỗi khung (frame error), vấn đề nằm ở tầng liên kết dữ liệu như cáp hỏng, nhiễu hoặc tốc độ không khớp. Nếu bảng thống kê trên router báo gói tin bị hủy do TTL hết hạn, vấn đề nằm ở tầng mạng như vòng định tuyến.

### 1.5.11. Hành trình của một gói tin từ nguồn đến đích

Xét một máy tính có địa chỉ `192.168.1.10/24` gửi yêu cầu đến máy chủ `203.0.113.7`. Máy xác định đích không nằm trong mạng con của mình vì `203.0.113.7` AND `255.255.255.0` cho `203.0.113.0`, khác `192.168.1.0`. Máy chọn cổng mặc định `192.168.1.1` và tra bộ nhớ đệm ARP để tìm MAC của gateway.

Tầng ứng dụng tạo yêu cầu, tầng giao vận thêm cổng nguồn tạm thời và cổng đích 443, tầng mạng thêm địa chỉ IP nguồn và đích cùng TTL ban đầu, tầng liên kết dữ liệu đóng gói thành khung với MAC đích là MAC của gateway. Khung được đưa xuống card mạng và phát lên cáp.

Switch trong mạng cục bộ nhận khung, tra bảng MAC và chuyển ra cổng nối với gateway. Gateway nhận khung, kiểm tra mã kiểm tra, bóc tiêu đề liên kết dữ liệu, đọc địa chỉ IP đích, tra bảng định tuyến và tìm được tuyến đến nhà cung cấp dịch vụ. Router giảm TTL, tính lại checksum, tra ARP cho địa chỉ chặng kế tiếp, tạo khung mới và phát ra giao diện hướng về nhà cung cấp.

Tại mạng của nhà cung cấp, gói tin đi qua nhiều router, mỗi lần được đóng gói lại vào khung mới. Nếu có NAT, router biên của nhà cung cấp hoặc của mạng đích có thể thay địa chỉ. Cuối cùng gói tin đến router biên của mạng đích, được chuyển vào switch của mạng đó, rồi đến card mạng của máy chủ.

Máy chủ nhận khung, kiểm tra mã kiểm tra, bóc tiêu đề liên kết dữ liệu, kiểm tra địa chỉ IP đích có thuộc về mình không, bóc tiêu đề IP, kiểm tra checksum, chuyển đến tầng giao vận. Tầng giao vận dùng cổng đích để xác định tiến trình nhận, kiểm tra số thứ tự và gửi xác nhận. Tầng ứng dụng nhận dữ liệu và xử lý yêu cầu.

Chiều phản hồi diễn ra tương tự với địa chỉ nguồn và đích đảo lại. Điểm cần ghi nhớ là địa chỉ MAC thay đổi ở mỗi chặng, trong khi địa chỉ IP và cổng được giữ nguyên trừ khi có NAT hoặc proxy can thiệp.

## 1.6. Các vấn đề cơ bản trong truyền dữ liệu

Các đại lượng dưới đây mô tả chất lượng của một đường truyền. Chúng thường bị dùng lẫn lộn trong giao tiếp hằng ngày, nhưng mỗi đại lượng phản ánh một khía cạnh khác nhau và ảnh hưởng đến ứng dụng theo cách khác nhau.

### 1.6.1. Latency

Độ trễ (latency) là tổng thời gian để dữ liệu đi từ nguồn đến đích. Độ trễ gồm nhiều thành phần cộng lại: thời gian xử lý tại các thiết bị, thời gian xếp hàng trong bộ đệm, thời gian truyền dữ liệu lên đường truyền và thời gian tín hiệu lan truyền qua môi trường.

Độ trễ được đo bằng đơn vị thời gian, thường là mili giây. Trong mạng cục bộ, độ trễ điển hình dưới một mili giây. Trong mạng diện rộng, độ trễ thường từ vài chục đến vài trăm mili giây, phụ thuộc khoảng cách địa lý và số chặng trung gian.

Độ trễ ảnh hưởng trực tiếp đến ứng dụng tương tác. Mỗi thao tác của người dùng cần ít nhất một vòng khứ hồi, và vòng khứ hồi đó cộng dồn với thời gian xử lý. Với giao thức có nhiều bước bắt tay, chẳng hạn thiết lập kết nối TCP rồi bắt tay TLS rồi gửi yêu cầu, tổng thời gian có thể là nhiều lần độ trễ khứ hồi. Đây là lý do các giao thức hiện đại cố gắng giảm số vòng khứ hồi cần thiết trước khi dữ liệu được gửi.

### 1.6.2. Bandwidth

Băng thông (bandwidth) là lượng dữ liệu tối đa có thể truyền qua một liên kết trong một đơn vị thời gian, đo bằng bit trên giây hoặc các bội số như megabit, gigabit. Băng thông là giới hạn của đường truyền, không phải kết quả đo thực tế của một lần truyền.

Băng thông bị giới hạn bởi nhiều yếu tố: băng tần của môi trường truyền, khả năng xử lý của card mạng, cấu hình của nhà cung cấp dịch vụ và chính sách giới hạn lưu lượng. Cần phân biệt băng thông danh định với băng thông thực tế, vì phần tiêu đề, khoảng lặng giữa các gói tin và lưu lượng điều khiển đều chiếm một phần đường truyền.

### 1.6.3. Throughput

Thông lượng (throughput) là lượng dữ liệu thực sự được truyền thành công trong một đơn vị thời gian. Thông lượng luôn nhỏ hơn hoặc bằng băng thông, và khoảng cách giữa hai đại lượng cho biết hiệu quả sử dụng đường truyền.

Thông lượng thấp hơn băng thông vì nhiều lý do. Phần tiêu đề của các tầng chiếm chỗ mà không mang dữ liệu ứng dụng. Giao thức cần thời gian chờ xác nhận, và trong khoảng chờ đó đường truyền có thể không được dùng hết. Cơ chế điều khiển tắc nghẽn chủ động giảm tốc độ khi phát hiện mất gói. Ngoài ra, nếu một luồng TCP duy nhất bị giới hạn bởi cửa sổ hoặc bởi độ trễ, việc tăng băng thông không làm tăng thông lượng.

Mối liên hệ giữa thông lượng, cửa sổ và độ trễ được mô tả bằng tích băng thông – độ trễ (bandwidth-delay product), tức là lượng dữ liệu cần có trên đường truyền để lấp đầy liên kết. Với liên kết 100 megabit và độ trễ khứ hồi 100 mili giây, sản phẩm này khoảng 1,25 megabyte. Nếu cửa sổ nhỏ hơn giá trị này, thông lượng của một kết nối không thể đạt băng thông tối đa dù đường truyền còn trống.

### 1.6.4. Jitter

Biến động độ trễ (jitter) là mức độ thay đổi của độ trễ giữa các gói tin liên tiếp. Nếu mọi gói tin đều đến với độ trễ như nhau, jitter bằng không. Nếu gói tin thứ nhất đến sau 20 mili giây, gói thứ hai sau 60 mili giây, gói thứ ba sau 25 mili giây, đường truyền có jitter cao.

Jitter gây ra vấn đề cho các ứng dụng cần thời gian thực vì chúng phải tái tạo lại nhịp thời gian của dữ liệu. Với âm thanh, jitter cao làm âm thanh bị ngắt quãng hoặc méo. Với video, jitter làm hình ảnh bị giật. Với dữ liệu, jitter thường không quan trọng bằng mất gói vì thời hạn không chặt như âm thanh.

Biện pháp xử lý jitter là bộ đệm jitter (jitter buffer), trong đó dữ liệu nhận được được giữ lại một khoảng thời gian trước khi phát để làm phẳng sự biến động. Đổi lại, bộ đệm này làm tăng độ trễ, nên cần cân nhắc giữa độ mượt và độ trễ.

### 1.6.5. Packet Loss

Mất gói (packet loss) là hiện tượng gói tin không đến được đích. Nguyên nhân gồm hủy gói do bộ đệm đầy khi tắc nghẽn, lỗi đường truyền làm hỏng dữ liệu, lỗi cấu hình và tấn công từ chối dịch vụ.

Mất gói ảnh hưởng đến các giao thức theo cách khác nhau. Với TCP, mất gói được hiểu là dấu hiệu tắc nghẽn nên bộ gửi giảm tốc độ đáng kể, làm thông lượng giảm mạnh dù chỉ một phần nhỏ gói tin bị mất. Với UDP, mất gói nghĩa là mất dữ liệu, và ứng dụng phải tự quyết định cách xử lý như bỏ qua, bù trừ hoặc yêu cầu gửi lại.

Tỷ lệ mất gói được biểu diễn bằng phần trăm. Trong mạng cục bộ, tỷ lệ này gần như bằng không. Trong mạng diện rộng chất lượng tốt, tỷ lệ dưới 0,1 phần trăm. Trong mạng không dây hoặc đường truyền vệ tinh, tỷ lệ có thể cao hơn nhiều.

### 1.6.6. Network Congestion

Tắc nghẽn mạng (network congestion) là trạng thái mà lưu lượng đến một liên kết vượt quá khả năng phục vụ của nó, khiến bộ đệm tại thiết bị chuyển tiếp đầy và gói tin bị hủy hoặc bị trì hoãn.

Tắc nghẽn không giống như băng thông thấp. Băng thông thấp là giới hạn cố định của liên kết, còn tắc nghẽn là trạng thái động do lưu lượng vượt nhu cầu. Một liên kết băng thông cao vẫn có thể bị tắc nghẽn nếu nhiều luồng cùng dồn lưu lượng vào một thời điểm.

Khi tắc nghẽn xảy ra, độ trễ tăng do phải xếp hàng lâu hơn, jitter tăng và tỷ lệ mất gói tăng. TCP phản ứng bằng cách giảm tốc độ, giúp giảm tải nhưng cũng làm thông lượng của các luồng giảm. Các giao thức không có điều khiển tắc nghẽn như UDP tiếp tục gửi với tốc độ cố định, có thể làm tình trạng tồi tệ hơn.

Các biện pháp kiểm soát gồm hàng đợi thông minh có khả năng phân biệt luồng, cơ chế báo tắc nghẽn tường minh và chính sách giới hạn tốc độ ở phía người gửi.

### 1.6.7. Transmission Delay

Thời gian truyền dữ liệu (transmission delay) là thời gian cần để đẩy toàn bộ bit của một đơn vị dữ liệu lên đường truyền. Đại lượng này phụ thuộc kích thước dữ liệu và tốc độ của liên kết, theo công thức thời gian truyền bằng kích thước dữ liệu chia cho tốc độ liên kết.

Ví dụ với khung 1500 byte truyền trên liên kết 1 gigabit mỗi giây, thời gian truyền là 12 micro giây, không tính tiêu đề của tầng vật lý. Với liên kết 10 megabit mỗi giây, thời gian truyền là 1,2 mili giây.

Thời gian truyền là thành phần độ trễ do thiết bị gửi, không phụ thuộc khoảng cách. Khi nói đường truyền "nhanh" trong mạng cục bộ, thường là nói thời gian truyền thấp nhờ tốc độ bit cao.

### 1.6.8. Propagation Delay

Thời gian lan truyền (propagation delay) là thời gian tín hiệu lan truyền qua môi trường vật lý từ đầu gửi đến đầu nhận. Đại lượng này phụ thuộc khoảng cách và tốc độ lan truyền của sóng trong môi trường, theo công thức thời gian lan truyền bằng khoảng cách chia tốc độ lan truyền.

Trong cáp quang, tốc độ lan truyền khoảng hai phần ba tốc độ ánh sáng trong chân không, tương đương khoảng 200 nghìn kilômét mỗi giây. Trong cáp đồng, tốc độ thấp hơn một chút. Trong không khí, tín hiệu vô tuyến gần bằng tốc độ ánh sáng.

| Thành phần | Phụ thuộc vào | Có giảm khi nâng cấp đường truyền không |
|---|---|---|
| Transmission delay | Kích thước dữ liệu và tốc độ liên kết | Có, giảm khi tốc độ bit tăng |
| Propagation delay | Khoảng cách và môi trường | Không, bị giới hạn bởi tốc độ ánh sáng |
| Queueing delay | Tải lưu lượng tại thiết bị | Không trực tiếp, phụ thuộc mức tắc nghẽn |
| Processing delay | Khả năng xử lý thiết bị | Có thể giảm với phần cứng tốt hơn |

Sự phân biệt này giải thích một hiện tượng thực tế quan trọng. Khi truyền dữ liệu lớn qua đường truyền xa, thời gian truyền chiếm ưu thế và việc nâng băng thông giúp ích rõ rệt. Khi thực hiện nhiều yêu cầu nhỏ qua đường truyền xa, thời gian lan truyền chiếm ưu thế và việc nâng băng thông gần như không cải thiện gì, vì mỗi yêu cầu vẫn phải đi hết vòng khứ hồi. Đây là lý do tối ưu hóa độ trễ trong hệ thống phân tán thường tập trung vào giảm số vòng khứ hồi và đặt máy chủ gần người dùng, chứ không chỉ vào băng thông.

### 1.6.9. Ảnh hưởng tổng hợp đến ứng dụng

Các đại lượng trên không độc lập mà tác động lẫn nhau theo cách phức tạp. Tăng tải lưu lượng làm tăng thời gian xếp hàng, làm tăng độ trễ và jitter, và khi bộ đệm đầy thì gây mất gói; mất gói kích hoạt giảm tốc độ trong TCP, làm giảm thông lượng. Vì vậy một thay đổi nhỏ về lưu lượng có thể gây suy giảm không tuyến tính về chất lượng dịch vụ.

Với ứng dụng, cần xác định đại lượng nào quan trọng nhất. Ứng dụng truyền tệp quan tâm đến thông lượng và có thể chấp nhận độ trễ cao. Ứng dụng hội thoại thời gian thực quan tâm đến độ trễ và jitter, có thể chấp nhận mất một phần nhỏ dữ liệu. Ứng dụng giao dịch tài chính quan tâm đến độ trễ ở mức mili giây và yêu cầu độ tin cậy tuyệt đối. Việc chọn giao thức, chọn cơ chế truyền và chọn vị trí đặt máy chủ phải xuất phát từ yêu cầu này.

# PART II: Network Protocols

## 2.1. Tổng quan về Network Protocol

Giao thức mạng (network protocol) là một tập hợp quy tắc quy định chính xác cách hai thực thể trao đổi thông tin: định dạng của thông điệp, thứ tự trao đổi, ý nghĩa của từng trường và cách xử lý khi xảy ra tình huống bất thường. Không có giao thức, hai máy tính được nối bằng cáp chỉ là hai thiết bị điện độc lập; chúng nhận được chuỗi bit nhưng không thống nhất được ý nghĩa của chuỗi bit đó.

Giao thức cần thiết vì nhiều lý do. Thứ nhất, cùng một chức năng có thể được thực hiện theo nhiều cách khác nhau; giao thức chọn một cách và loại bỏ sự mơ hồ. Thứ hai, thông điệp phải được đóng gói theo định dạng cố định để bên nhận biết được đâu là phần đầu của thông điệp tiếp theo. Thứ ba, các tình huống bất thường như mất gói, trùng lặp hay đến sai thứ tự phải được xử lý theo cách hai bên đều hiểu.

### 2.1.1. Protocol Specification

Đặc tả giao thức (protocol specification) là văn bản kỹ thuật mô tả đầy đủ giao thức, thường được công bố dưới dạng tài liệu RFC của IETF đối với giao thức Internet, hoặc tiêu chuẩn của các tổ chức khác như IEEE hay W3C. Đặc tả phải đủ chính xác để hai lập trình viên độc lập có thể viết hai chương trình tương tác được với nhau dù không liên lạc trực tiếp.

Một đặc tả tốt quy định bốn khía cạnh. Cú pháp (syntax) quy định định dạng và kích thước của từng trường. Ngữ nghĩa (semantics) quy định ý nghĩa của giá trị từng trường. Thứ tự thời gian (timing) quy định thời điểm gửi, thời gian chờ và điều kiện chuyển trạng thái. Quy tắc xử lý lỗi quy định điều gì xảy ra khi nhận được thông điệp không hợp lệ.

Cần hiểu rằng đặc tả không phải là bản mô tả cách cài đặt. Đặc tả quy định hành vi quan sát được từ bên ngoài, không quy định cấu trúc dữ liệu bên trong hay thuật toán cụ thể. Nhiều chương trình khác nhau có thể cùng tuân theo một đặc tả với hiệu năng và mức độ bảo mật rất khác nhau. Đây là lý do khi gặp sự cố tương tác giữa hai phần mềm, cần kiểm tra xem bên nào thực sự tuân thủ đặc tả và bên nào chỉ tuân thủ theo cách hiểu cục bộ.

### 2.1.2. Protocol Stack

Ngăn xếp giao thức (protocol stack) là tập hợp các giao thức ở các tầng khác nhau phối hợp để cung cấp dịch vụ truyền thông hoàn chỉnh. Mỗi tầng có thể có nhiều giao thức lựa chọn, và ứng dụng chọn tổ hợp phù hợp với nhu cầu.

Ví dụ với một yêu cầu web thông thường, ngăn xếp gồm Ethernet ở tầng liên kết dữ liệu, IP ở tầng mạng, TCP ở tầng giao vận và HTTP ở tầng ứng dụng. Với một tên miền cần phân giải, ngăn xếp gồm Ethernet, IP, UDP và DNS. Với một cuộc gọi video, ngăn xếp có thể gồm Wi-Fi, IP, UDP và RTP.

Việc chọn giao thức ở mỗi tầng là quyết định độc lập nhưng có hệ quả dây chuyền. Chọn UDP ở tầng giao vận nghĩa là tầng ứng dụng phải tự xử lý mất mát và thứ tự nếu cần. Chọn TCP nghĩa là có sẵn các đảm bảo đó nhưng phải chấp nhận chi phí thiết lập và cơ chế điều khiển tắc nghẽn. Hiểu ngăn xếp giúp xác định chính xác tầng nào đang chịu trách nhiệm cho hành vi quan sát được.

### 2.1.3. Protocol Header và Payload

Mỗi đơn vị dữ liệu trong giao thức được chia thành hai phần. Tiêu đề (header) chứa thông tin điều khiển mà giao thức cần để xử lý đơn vị dữ liệu đó. Phần dữ liệu (payload) chứa nội dung thực sự cần chuyển, thường là đơn vị dữ liệu của tầng trên.

Cách chia này cần thiết vì bên nhận phải xác định được ranh giới giữa hai phần trước khi diễn giải nội dung. Tiêu đề có kích thước cố định hoặc có trường độ dài cho biết độ dài thân, nhờ đó bên nhận biết được cần đọc bao nhiêu byte.

Một số giao thức có thêm phần đuôi (trailer) sau thân, thường chứa mã kiểm tra tính toàn vẹn. Việc đặt mã kiểm tra ở cuối thay vì ở đầu có lý do: bên gửi có thể tính mã trong khi truyền dữ liệu và chỉ nối thêm ở cuối, trong khi bên nhận chỉ kiểm tra được sau khi đã nhận đủ dữ liệu.

### 2.1.4. Control Information và Data Information

Thông tin điều khiển (control information) là dữ liệu phục vụ công việc của giao thức, không phải nội dung mà người dùng muốn truyền. Ví dụ về thông tin điều khiển gồm số thứ tự, số xác nhận, cờ trạng thái, cửa sổ nhận và các tùy chọn.

Thông tin dữ liệu (data information) là nội dung thực sự cần chuyển, tức là phần người dùng hoặc tầng trên quan tâm. Việc phân biệt hai loại này quan trọng vì thông tin điều khiển tạo ra chi phí phụ trội, và mọi thiết kế giao thức đều phải cân nhắc giữa lượng thông tin điều khiển đủ dùng và hiệu quả sử dụng đường truyền.

Nhiều cải tiến giao thức trong thực tế là nỗ lực giảm thông tin điều khiển mà vẫn giữ đủ chức năng. Ví dụ nén tiêu đề trong HTTP/2 và QUIC giảm kích thước phần điều khiển bằng cách lưu các tiêu đề đã dùng và chỉ gửi chỉ số tham chiếu. Tương tự, TCP chọn kích thước tiêu đề tối thiểu 20 byte và chỉ thêm tùy chọn khi cần.

### 2.1.5. Quan hệ giữa các giao thức

Các giao thức quan hệ theo hai cách: theo tầng và theo chức năng phụ trợ.

Quan hệ theo tầng là quan hệ phụ thuộc, trong đó giao thức tầng trên dùng dịch vụ của giao thức tầng dưới. HTTP dùng dịch vụ của TCP, TCP dùng dịch vụ của IP, IP dùng dịch vụ của Ethernet hoặc Wi-Fi. Quan hệ này có thể thay đổi: HTTP có thể chạy trên TCP lẫn QUIC, và IP có thể chạy trên nhiều công nghệ liên kết dữ liệu khác nhau.

Quan hệ phụ trợ là quan hệ không theo tầng nhưng cần thiết để ngăn xếp hoạt động. DNS giúp ứng dụng tìm địa chỉ IP trước khi kết nối. DHCP giúp máy có địa chỉ IP trước khi gửi gói tin. ARP giúp tầng mạng tìm địa chỉ MAC. Các giao thức này không nằm trên đường truyền chính nhưng tạo tiền đề cho nó.

```mermaid
flowchart TB
    subgraph App["Application Layer"]
        HTTP["HTTP / HTTPS"]
        WS["WebSocket"]
        DNS2["DNS"]
    end
    subgraph Transport["Transport Layer"]
        TCP["TCP"]
        UDP["UDP"]
        QUIC["QUIC"]
    end
    subgraph Net["Internet Layer"]
        IP["IP"]
        ICMP["ICMP"]
    end
    subgraph Link["Link Layer"]
        ETH["Ethernet"]
        WIFI["Wi-Fi"]
    end
    HTTP --> TCP
    WS --> TCP
    HTTP --> QUIC
    QUIC --> UDP
    DNS2 --> UDP
    TCP --> IP
    UDP --> IP
    IP --> ETH
    IP --> WIFI
```

## 2.2. TCP (Transmission Control Protocol)

TCP (transmission control protocol) là giao thức tầng giao vận hướng kết nối, được định nghĩa trong RFC 9293 (bản trước là RFC 793), cung cấp kênh truyền byte tin cậy, có thứ tự và có điều khiển luồng giữa hai tiến trình.

### 2.2.1. Đặc điểm của TCP

TCP cung cấp một dòng byte tin cậy theo hai chiều trên một kết nối đã được thiết lập. Để làm được điều đó, giao thức kết hợp nhiều cơ chế: thiết lập kết nối ba bước để đồng bộ trạng thái hai đầu, đánh số thứ tự từng byte để phát hiện mất mát và sắp xếp lại, xác nhận để báo đã nhận, truyền lại khi hết thời gian chờ, điều khiển luồng để không làm tràn bộ đệm bên nhận và điều khiển tắc nghẽn để thích ứng với khả năng của mạng.

TCP cũng cung cấp cơ chế kiểm tra tính toàn vẹn thông qua checksum trên toàn bộ đoạn, bao gồm cả tiêu đề giả lập chứa địa chỉ IP nguồn và đích. Cơ chế này phát hiện lỗi bit trong quá trình truyền nhưng không phát hiện được lỗi ngữ nghĩa hay sửa đổi có chủ đích.

### 2.2.2. Connection-oriented Communication

Truyền thông hướng kết nối (connection-oriented communication) nghĩa là hai đầu phải thiết lập trạng thái chung trước khi trao đổi dữ liệu, duy trì trạng thái đó trong suốt phiên và giải phóng nó khi kết thúc. Trạng thái này gồm số thứ tự khởi đầu, kích thước cửa sổ, các tùy chọn đã thương lượng và các bộ đệm.

TCP cần thiết lập kết nối vì nhiều lý do kỹ thuật. Thứ nhất, hai bên cần thống nhất số thứ tự khởi đầu để mỗi bên biết chính xác đâu là byte đầu tiên của dòng dữ liệu và đâu là dữ liệu cũ còn sót lại từ kết nối trước. Thứ hai, hai bên cần trao đổi kích thước cửa sổ ban đầu để biết có thể gửi bao nhiêu dữ liệu trước khi nhận xác nhận. Thứ ba, cần thương lượng các tùy chọn như kích thước phân đoạn tối đa và mở rộng tỷ lệ cửa sổ.

Nếu không thiết lập kết nối, một đoạn dữ liệu đến có thể thuộc về kết nối cũ đã đóng, hoặc có thể là đoạn giả mạo. Việc bắt tay cung cấp một mức kiểm tra nhẹ rằng bên gửi thực sự nhận được phản hồi từ địa chỉ nguồn và có khả năng gửi nhận hai chiều.

Một điểm cần lưu ý là kết nối TCP chỉ là trạng thái phần mềm tại hai đầu, không phải một đường dây dành riêng. Các gói tin của nhiều kết nối vẫn dùng chung đường truyền, và việc "kết nối" chỉ có nghĩa là hai bên cùng ghi nhớ một bộ bốn và một bộ tham số.

### 2.2.3. TCP Three-way Handshake

Bắt tay ba bước (three-way handshake) là quy trình thiết lập kết nối TCP. Quy trình cần ba bước chứ không phải hai vì phải đồng bộ số thứ tự theo cả hai chiều và xác nhận rằng cả hai bên đều sẵn sàng.

```mermaid
sequenceDiagram
    participant C as Client
    participant S as Server
    Note over C: Trạng thái CLOSED
    Note over S: Trạng thái LISTEN
    C->>S: SYN, seq = x
    Note over C: SYN_SENT
    Note over S: SYN_RECEIVED
    S->>C: SYN + ACK, seq = y, ack = x + 1
    C->>S: ACK, ack = y + 1
    Note over C,S: ESTABLISHED
```

Bước thứ nhất, máy khách gửi đoạn có cờ SYN được bật và số thứ tự khởi đầu là `x`. Đoạn này không mang dữ liệu ứng dụng mà chỉ báo ý định mở kết nối và đưa ra số thứ tự khởi đầu.

Bước thứ hai, máy chủ trả lời bằng đoạn có cả cờ SYN và cờ ACK. Số thứ tự của máy chủ là `y`, số xác nhận là `x + 1`, nghĩa là máy chủ đã nhận được SYN và mong đợi byte tiếp theo sau `x`.

Bước thứ ba, máy khách gửi đoạn ACK với số xác nhận là `y + 1`, xác nhận đã nhận SYN của máy chủ. Sau bước này cả hai bên chuyển sang trạng thái ESTABLISHED và có thể trao đổi dữ liệu.

Tại sao không dùng hai bước? Nếu chỉ có hai bước, máy chủ không biết được máy khách đã nhận được số thứ tự của mình hay chưa, nên không thể chắc chắn dữ liệu gửi đi sẽ được diễn giải đúng. Bước thứ ba xác nhận điều đó. Ngoài ra, bắt tay ba bước giúp tránh trường hợp một SYN cũ bị trễ đến máy chủ và tạo ra kết nối ma.

Việc đánh số thứ tự khởi đầu không phải ngẫu nhiên thuần túy mà theo một quy tắc khó đoán để giảm khả năng bị đoán trước, vì kẻ tấn công có thể chèn dữ liệu giả vào kết nối nếu đoán được số thứ tự. RFC 6528 quy định cách chọn giá trị này dựa trên đồng hồ và thông tin kết nối.

### 2.2.4. TCP Connection Establishment

Quá trình thiết lập kết nối ở phía máy chủ gồm hai hàng đợi riêng biệt. Hàng đợi SYN chứa các kết nối đã nhận SYN nhưng chưa hoàn tất bắt tay. Hàng đợi chấp nhận chứa các kết nối đã hoàn tất và chờ ứng dụng gọi hàm chấp nhận kết nối.

Cách tổ chức hai hàng đợi này cần thiết vì máy chủ phải phân biệt giữa kết nối đang trong quá trình bắt tay và kết nối đã sẵn sàng. Nếu hàng đợi SYN đầy, máy chủ có thể bỏ qua các SYN mới, và đây là cơ sở của một dạng tấn công từ chối dịch vụ gọi là SYN flood, trong đó kẻ tấn công gửi nhiều SYN nhưng không hoàn tất bắt tay, làm cạn hàng đợi.

Biện pháp phòng vệ gồm tăng kích thước hàng đợi, giảm thời gian chờ bắt tay và dùng cookie SYN để không phải lưu trạng thái cho mỗi SYN chưa hoàn tất. Với cookie SYN, máy chủ mã hóa thông tin kết nối vào số thứ tự khởi đầu và chỉ tạo trạng thái khi nhận được ACK hợp lệ.

### 2.2.5. TCP Connection Termination

Kết thúc kết nối TCP cần bốn bước vì kết nối là song công và mỗi chiều phải được đóng riêng. Một bên có thể ngừng gửi dữ liệu mà vẫn tiếp tục nhận, trạng thái gọi là đóng nửa kết nối (half-close).

```mermaid
sequenceDiagram
    participant C as Client
    participant S as Server
    Note over C,S: ESTABLISHED
    C->>S: FIN, seq = u
    Note over C: FIN_WAIT_1
    S->>C: ACK, ack = u + 1
    Note over S: CLOSE_WAIT
    Note over C: FIN_WAIT_2
    S->>C: FIN, seq = v
    Note over S: LAST_ACK
    C->>S: ACK, ack = v + 1
    Note over C: TIME_WAIT
    Note over S: CLOSED
    Note over C: Chờ 2 × MSL rồi CLOSED
```

Bên chủ động đóng gửi FIN. Bên kia xác nhận bằng ACK và chuyển sang trạng thái chờ ứng dụng đóng. Khi ứng dụng đóng, bên đó gửi FIN của mình. Bên chủ động xác nhận và chuyển sang trạng thái TIME_WAIT trước khi đóng hoàn toàn.

Cần phân biệt đóng chủ động và đóng bị động vì chúng dẫn đến các chuỗi trạng thái khác nhau và ảnh hưởng đến việc tái sử dụng cổng. Bên đóng chủ động phải chịu trạng thái TIME_WAIT, trong khi bên đóng bị động không phải chịu.

### 2.2.6. TCP State Machine

Máy trạng thái TCP mô tả tất cả các trạng thái mà một đầu kết nối có thể có và các chuyển đổi giữa chúng. Việc nắm được máy trạng thái giúp chẩn đoán sự cố, vì trạng thái của kết nối cho biết nó đang ở giai đoạn nào và vì sao nó có thể bị kẹt.

```mermaid
stateDiagram-v2
    [*] --> CLOSED
    CLOSED --> LISTEN: passive open
    CLOSED --> SYN_SENT: active open, send SYN
    LISTEN --> SYN_RCVD: recv SYN, send SYN+ACK
    SYN_SENT --> ESTABLISHED: recv SYN+ACK, send ACK
    SYN_RCVD --> ESTABLISHED: recv ACK
    ESTABLISHED --> FIN_WAIT_1: close, send FIN
    ESTABLISHED --> CLOSE_WAIT: recv FIN, send ACK
    FIN_WAIT_1 --> FIN_WAIT_2: recv ACK
    FIN_WAIT_1 --> CLOSING: recv FIN, send ACK
    FIN_WAIT_2 --> TIME_WAIT: recv FIN, send ACK
    CLOSING --> TIME_WAIT: recv ACK
    CLOSE_WAIT --> LAST_ACK: close, send FIN
    LAST_ACK --> CLOSED: recv ACK
    TIME_WAIT --> CLOSED: timeout 2 × MSL
```

Các trạng thái chính gồm CLOSED khi không có kết nối, LISTEN khi máy chủ chờ kết nối, SYN_SENT và SYN_RCVD trong quá trình bắt tay, ESTABLISHED khi kết nối hoạt động, và nhóm trạng thái kết thúc gồm FIN_WAIT_1, FIN_WAIT_2, CLOSING, CLOSE_WAIT, LAST_ACK, TIME_WAIT.

Một số trạng thái thường gặp khi chẩn đoán gồm CLOSE_WAIT tồn đọng lâu, cho thấy ứng dụng chưa gọi đóng kết nối dù phía kia đã đóng; FIN_WAIT_2 tồn đọng, cho thấy phía kia không gửi FIN; và TIME_WAIT nhiều, cho thấy máy chủ đang đóng nhiều kết nối chủ động, thường gặp ở phía máy khách hoặc ở proxy.

### 2.2.7. Sequence Number

Số thứ tự (sequence number) là số 32 bit đánh dấu vị trí của byte đầu tiên trong đoạn dữ liệu so với điểm bắt đầu của dòng byte. TCP đánh số từng byte chứ không đánh số từng đoạn, và đây là điểm khác biệt căn bản so với các giao thức hướng thông điệp.

Việc đánh số theo byte giải quyết nhiều vấn đề cùng lúc. Nó cho phép bên nhận sắp xếp lại các đoạn đến sai thứ tự, phát hiện thiếu byte và yêu cầu gửi lại đúng phần bị thiếu, đồng thời phát hiện dữ liệu trùng lặp. Nếu đánh số theo đoạn, bên nhận chỉ biết thiếu một đoạn nhưng không biểu diễn được chính xác phần dữ liệu bị thiếu khi một đoạn bị chia nhỏ trên đường đi.

Số thứ tự được chọn khởi đầu ngẫu nhiên trong khoảng 0 đến 2^32 − 1 và tăng dần theo số byte đã gửi. Khi đạt giá trị tối đa, số thứ tự quay vòng về 0. Vì vậy việc so sánh số thứ tự phải dùng phép toán theo modulo 2^32, không phải so sánh số học thông thường.

Số thứ tự cũng được dùng cho các đoạn điều khiển. SYN và FIN mỗi loại tiêu thụ một đơn vị số thứ tự để bảo đảm chúng được xác nhận đáng tin cậy như dữ liệu.

### 2.2.8. Acknowledgment Number

Số xác nhận (acknowledgment number) là số thứ tự của byte tiếp theo mà bên gửi mong đợi nhận được. Đây là xác nhận tích lũy (cumulative acknowledgment), nghĩa là xác nhận một số thứ tự cũng xác nhận toàn bộ các byte trước đó.

Cơ chế tích lũy này giúp giảm lượng thông tin điều khiển cần gửi: thay vì xác nhận từng đoạn, bên nhận chỉ cần báo byte kế tiếp mong đợi. Tuy nhiên nó cũng mang một hạn chế: nếu một đoạn bị mất và các đoạn sau đã đến, bên nhận sẽ tiếp tục gửi lại số xác nhận cũ, và bên gửi không biết chính xác đoạn nào bị mất cho đến khi nhận đủ ba xác nhận trùng lặp hoặc hết thời gian chờ.

TCP cũng hỗ trợ tùy chọn xác nhận chọn lọc (selective acknowledgment, SACK) được định nghĩa trong RFC 2018, trong đó bên nhận có thể báo các khoảng byte đã nhận được nhưng còn thiếu ở giữa. Tùy chọn này giúp bên gửi truyền lại chính xác phần bị thiếu thay vì truyền lại toàn bộ từ điểm mất.

### 2.2.9. Retransmission

Truyền lại (retransmission) là cơ chế gửi lại dữ liệu khi không nhận được xác nhận trong thời hạn cho phép. Đây là cơ chế cốt lõi tạo nên tính tin cậy của TCP.

TCP phát hiện mất dữ liệu theo hai cách. Cách thứ nhất là hết thời gian chờ (timeout), khi bộ đếm thời gian cho một đoạn không được xác nhận vượt quá giá trị cho phép. Cách thứ hai là nhận ba xác nhận trùng lặp (fast retransmit), khi bên nhận gửi nhiều lần cùng một số xác nhận, cho thấy một đoạn ở giữa đã mất trong khi các đoạn sau vẫn đến.

Cách thứ hai nhanh hơn nhiều vì không phải chờ hết thời gian chờ. Sau khi phát hiện mất, bên gửi truyền lại đoạn bị mất và tiếp tục gửi dữ liệu mới, thường kèm cơ chế phục hồi nhanh (fast recovery) để không giảm cửa sổ xuống quá nhỏ.

Một vấn đề cần lưu ý là truyền lại có thể tạo ra dữ liệu trùng lặp ở bên nhận nếu xác nhận bị trễ chứ không phải dữ liệu bị mất. TCP xử lý việc này bằng số thứ tự: dữ liệu có số thứ tự trùng hoặc thấp hơn byte đã nhận được coi là trùng lặp và bị loại bỏ. Đây là lý do số thứ tự phải được giữ ổn định trong suốt thời gian sống của kết nối.

### 2.2.10. Timeout

Thời gian chờ (timeout) là khoảng thời gian bên gửi chờ xác nhận trước khi kết luận dữ liệu bị mất và truyền lại. Giá trị này không thể cố định vì độ trễ mạng thay đổi tùy đường đi và tải lưu lượng.

TCP ước lượng thời gian khứ hồi (round-trip time, RTT) liên tục bằng cách đo thời gian từ lúc gửi đến lúc nhận xác nhận. Giá trị RTT trung bình được làm mượt và độ lệch chuẩn được tính để tạo ra thời gian chờ thích ứng. Công thức được mô tả trong RFC 6298, trong đó thời gian chờ bằng giá trị RTT làm mượt cộng bốn lần độ lệch trung bình, có giới hạn dưới và giới hạn trên.

Việc ước lượng thích ứng cần thiết vì nếu chọn thời gian chờ quá ngắn, TCP sẽ truyền lại những đoạn thực ra chỉ bị trễ, làm tăng tải mạng vô ích và làm trầm trọng thêm tắc nghẽn. Nếu chọn quá dài, việc phục hồi sau mất mát sẽ chậm, làm giảm thông lượng.

Khi hết thời gian chờ, bên gửi không chỉ truyền lại mà còn giảm mạnh cửa sổ tắc nghẽn, vì hết thời gian chờ được coi là dấu hiệu tắc nghẽn nghiêm trọng hơn so với việc nhận ba xác nhận trùng lặp.

### 2.2.11. Sliding Window

Cửa sổ trượt (sliding window) là cơ chế cho phép bên gửi có nhiều đoạn đang trên đường đi mà chưa được xác nhận, thay vì phải dừng lại chờ xác nhận sau mỗi đoạn. Cơ chế này cần thiết vì nếu gửi một đoạn rồi chờ xác nhận, thông lượng sẽ bị giới hạn bởi độ trễ khứ hồi chứ không bởi băng thông.

Cửa sổ là một khoảng số thứ tự. Phần bên trái cửa sổ là dữ liệu đã được xác nhận. Phần trong cửa sổ là dữ liệu đã gửi nhưng chưa xác nhận hoặc có thể gửi. Phần bên phải là dữ liệu chưa được phép gửi. Khi nhận xác nhận, cửa sổ trượt sang phải và mở ra không gian cho dữ liệu mới.

```mermaid
flowchart LR
    A["Đã ACK<br/>seq 1-1000"] --> B["Đã gửi, chờ ACK<br/>seq 1001-3000"]
    B --> C["Có thể gửi<br/>seq 3001-4000"]
    C --> D["Chưa được phép gửi<br/>seq 4001+"]
```

Kích thước cửa sổ hiệu dụng là giá trị nhỏ hơn giữa cửa sổ mà bên nhận thông báo và cửa sổ tắc nghẽn do bên gửi tính toán. Sự phân biệt này rất quan trọng: cửa sổ nhận chống tràn bộ đệm bên nhận, còn cửa sổ tắc nghẽn chống làm quá tải mạng.

### 2.2.12. Flow Control

Điều khiển luồng (flow control) là cơ chế ngăn bên gửi làm tràn bộ đệm của bên nhận. Bên nhận thông báo trong mỗi xác nhận một giá trị gọi là cửa sổ nhận, cho biết còn bao nhiêu byte trống trong bộ đệm.

Cơ chế này cần thiết vì tốc độ xử lý của hai bên có thể khác nhau. Nếu bên gửi nhanh hơn khả năng xử lý của bên nhận, dữ liệu sẽ bị dồn ứ. Không có điều khiển luồng, bên nhận buộc phải bỏ dữ liệu và việc truyền lại sẽ lãng phí băng thông.

Khi bộ đệm bên nhận đầy, cửa sổ nhận bằng không và bên gửi phải dừng. TCP có cơ chế thăm dò cửa sổ (window probe) để tránh bế tắc khi thông báo cửa sổ bằng không bị mất: bên gửi định kỳ gửi một byte thăm dò để buộc bên nhận gửi lại thông báo cửa sổ hiện tại.

Một vấn đề thực tế là hội chứng cửa sổ ngốc (silly window syndrome), khi bên nhận thông báo cửa sổ rất nhỏ hoặc bên gửi gửi những đoạn rất nhỏ, làm hiệu suất giảm vì tiêu đề chiếm tỷ lệ lớn. Thuật toán Nagle ở phía gửi và thuật toán trì hoãn xác nhận ở phía nhận được dùng để giảm số đoạn nhỏ, đổi lại làm tăng độ trễ nhẹ.

### 2.2.13. Congestion Control

Điều khiển tắc nghẽn (congestion control) là cơ chế điều chỉnh tốc độ gửi dựa trên khả năng thực tế của mạng, khác với điều khiển luồng dựa trên khả năng của bên nhận. TCP không có thông tin trực tiếp về trạng thái mạng nên phải suy ra từ các dấu hiệu gián tiếp như mất gói và độ trễ tăng. Thuật toán điều khiển tắc nghẽn chuẩn được quy định trong RFC 5681.

TCP duy trì một biến gọi là cửa sổ tắc nghẽn (congestion window, cwnd) giới hạn lượng dữ liệu có thể gửi mà chưa cần xác nhận. Giá trị này khởi đầu nhỏ và tăng dần khi truyền thành công, giảm mạnh khi phát hiện mất gói.

Thuật toán khởi đầu chậm (slow start) tăng gấp đôi cửa sổ sau mỗi vòng khứ hồi, từ một giá trị ban đầu nhỏ, cho đến khi đạt ngưỡng gọi là ngưỡng khởi đầu chậm. Giai đoạn tránh tắc nghẽn (congestion avoidance) sau đó tăng tuyến tính, mỗi vòng khứ hồi tăng thêm một đơn vị, tạo ra đường tăng theo kiểu răng cưa khi kết hợp với việc giảm khi mất gói.

Nhiều thuật toán khác nhau đã được phát triển để cải thiện hành vi này. TCP Reno dùng phục hồi nhanh sau ba xác nhận trùng lặp. TCP NewReno cải thiện khả năng phục hồi khi nhiều đoạn bị mất trong cùng một cửa sổ. TCP Cubic được dùng phổ biến trên Linux hiện nay và dùng hàm bậc ba của thời gian để tăng cửa sổ, phù hợp với mạng băng thông cao. BBR của Google tiếp cận khác biệt bằng cách ước lượng băng thông và độ trễ tối thiểu thay vì coi mất gói là dấu hiệu duy nhất của tắc nghẽn.

Việc chọn thuật toán điều khiển tắc nghẽn là quyết định của hệ điều hành, không phải của giao thức, nên hai máy chạy hệ điều hành khác nhau có thể có hành vi khác nhau trên cùng một mạng. Đây là một ví dụ về sự khác biệt giữa quy định giao thức và cài đặt cụ thể.

### 2.2.14. TCP Receive Window và Send Window

Cửa sổ nhận (receive window) là lượng dữ liệu mà bên nhận sẵn sàng nhận, được thông báo trong mỗi đoạn. Giá trị này phản ánh dung lượng trống trong bộ đệm nhận và được gửi kèm trong trường window của tiêu đề.

Cửa sổ gửi (send window) là lượng dữ liệu mà bên gửi được phép gửi, bằng giá trị nhỏ hơn giữa cửa sổ nhận và cửa sổ tắc nghẽn. Khái niệm này tồn tại ở phía gửi và không được truyền trên dây.

Sự khác biệt giữa hai khái niệm rất quan trọng khi chẩn đoán vấn đề hiệu năng. Nếu cửa sổ nhận nhỏ, nguyên nhân là ứng dụng bên nhận đọc dữ liệu chậm, và việc tăng băng thông không giúp ích. Nếu cửa sổ tắc nghẽn nhỏ, nguyên nhân là mạng đang bị tắc nghẽn hoặc có mất gói, và cần xử lý ở phía hạ tầng.

TCP sử dụng trường 16 bit cho cửa sổ, giới hạn giá trị tối đa ở 65535 byte. Tùy chọn mở rộng tỷ lệ cửa sổ (window scaling) được định nghĩa trong RFC 7323 cho phép nhân giá trị này với lũy thừa của hai, mở rộng giới hạn lên đến khoảng một gigabyte. Tùy chọn này phải được thương lượng trong bắt tay và không thể bật sau khi kết nối đã thiết lập.

### 2.2.15. TCP Buffer

Bộ đệm TCP (TCP buffer) là vùng nhớ tại mỗi đầu kết nối dùng để chứa dữ liệu chờ gửi hoặc chờ ứng dụng đọc. Bộ đệm gửi chứa dữ liệu ứng dụng đã đưa vào nhưng chưa được xác nhận. Bộ đệm nhận chứa dữ liệu đã nhận nhưng ứng dụng chưa đọc.

Kích thước bộ đệm ảnh hưởng trực tiếp đến thông lượng. Bộ đệm nhận phải đủ lớn để chứa toàn bộ lượng dữ liệu có thể đến trong một vòng khứ hồi, tức là tích của băng thông và độ trễ. Nếu bộ đệm nhỏ hơn giá trị này, cửa sổ nhận sẽ giới hạn thông lượng dù mạng còn khả năng.

Hệ điều hành hiện đại điều chỉnh kích thước bộ đệm tự động dựa trên tốc độ và độ trễ quan sát được. Tuy nhiên ứng dụng vẫn có thể đặt giá trị cứng, và việc đặt sai là nguyên nhân phổ biến của hiệu năng kém. Một điểm cần lưu ý là bộ đệm tiêu tốn bộ nhớ kernel, nên khi có nhiều kết nối đồng thời, tổng bộ nhớ có thể lớn.

Cần phân biệt bộ đệm TCP với bộ đệm của ứng dụng. Khi ứng dụng gọi hàm gửi, dữ liệu thường được sao chép vào bộ đệm kernel và hàm trả về ngay, không chờ dữ liệu thực sự được truyền. Khi ứng dụng gọi hàm nhận, dữ liệu được sao chép từ bộ đệm kernel sang vùng nhớ của ứng dụng. Việc sao chép này là một phần chi phí của lập trình mạng, và các kỹ thuật như ánh xạ bộ nhớ hoặc truyền zero-copy được dùng để giảm chi phí trong hệ thống hiệu năng cao.

### 2.2.16. Reliable Data Transmission

Truyền dữ liệu tin cậy (reliable data transmission) là tập hợp các cơ chế phối hợp bảo đảm dữ liệu đến đích đầy đủ, đúng thứ tự và không bị trùng lặp. TCP đạt được điều này bằng bốn cơ chế chính: đánh số thứ tự, xác nhận, truyền lại và kiểm tra checksum.

Đánh số thứ tự cho phép phát hiện thiếu và sắp xếp lại. Xác nhận cho phép bên gửi biết phần nào đã đến nơi. Truyền lại cho phép phục hồi phần bị mất. Checksum cho phép phát hiện dữ liệu bị hỏng trên đường truyền.

Cần hiểu rằng tính tin cậy của TCP là tương đối và có giới hạn. TCP bảo đảm dữ liệu đến đúng và đủ trong điều kiện kết nối còn sống và bộ đệm không tràn. TCP không bảo đảm dữ liệu được ghi xuống đĩa, không bảo đảm ứng dụng đã xử lý, và một checksum 16 bit chỉ phát hiện được phần lớn lỗi chứ không phát hiện mọi lỗi. Vì vậy các ứng dụng cần độ tin cậy cao hơn thường thêm lớp kiểm tra riêng ở tầng ứng dụng.

### 2.2.17. Ordered Byte Stream

TCP coi dữ liệu là một dòng byte liên tục, không có ranh giới thông điệp. Đây là đặc điểm khác biệt căn bản so với các giao thức hướng thông điệp như UDP.

Hệ quả là khi ứng dụng gọi hàm gửi hai lần với hai thông điệp riêng biệt, TCP có thể gộp chúng vào một đoạn hoặc chia thành nhiều đoạn, và bên nhận có thể nhận được toàn bộ hoặc một phần trong một lần gọi hàm nhận. Không có cách nào để bên nhận biết ranh giới giữa hai thông điệp dựa vào TCP, vì thông tin đó không được truyền.

TCP được thiết kế như vậy vì mục tiêu của nó là truyền dòng byte hiệu quả chứ không phải truyền thông điệp có cấu trúc. Việc gộp nhiều dữ liệu nhỏ thành đoạn lớn giúp giảm chi phí tiêu đề, và việc chia một khối lớn thành nhiều đoạn giúp phù hợp với MTU và cho phép tận dụng cửa sổ.

Vì TCP không giữ ranh giới thông điệp, ứng dụng phải tự định nghĩa cách phân tách. Các cách phổ biến gồm gửi kèm độ dài ở đầu mỗi thông điệp, dùng ký tự phân cách đặc biệt, hoặc dùng định dạng có cấu trúc tự mô tả. Thiếu cơ chế này, ứng dụng sẽ không biết khi nào một thông điệp kết thúc và thông điệp tiếp theo bắt đầu.

### 2.2.18. TCP Keep-Alive

Cơ chế giữ kết nối (keep-alive) gửi các đoạn thăm dò định kỳ trên kết nối đang nhàn rỗi để phát hiện kết nối đã chết. Kết nối có thể chết mà hai đầu không biết, ví dụ khi thiết bị trung gian khởi động lại hoặc khi máy bên kia mất điện đột ngột.

Cơ chế này không được quy định bắt buộc trong đặc tả TCP gốc mà được mô tả trong RFC 1122 và các tài liệu bổ sung. Việc bật và cấu hình thời gian thăm dò phụ thuộc hệ điều hành và ứng dụng. Trên Linux, tham số hệ thống điều khiển thời gian chờ mặc định, thời gian giữa các lần thăm dò và số lần thăm dò.

Keep-alive có giới hạn quan trọng: nó chỉ phát hiện kết nối chết ở mức TCP, không phát hiện ứng dụng bên kia đã ngừng xử lý dù kết nối vẫn mở. Vì vậy các hệ thống thực tế thường dùng heartbeat ở tầng ứng dụng để kiểm tra cả tình trạng kết nối lẫn tình trạng ứng dụng. Ngoài ra, thăm dò keep-alive có thể bị coi là lưu lượng bất thường bởi các thiết bị trung gian và có thể làm mất kết nối nếu cấu hình không thống nhất.

### 2.2.19. TCP Half-close

Đóng nửa kết nối (half-close) là trạng thái trong đó một chiều của kết nối đã đóng nhưng chiều còn lại vẫn mở. Cơ chế này phản ánh tính song công của TCP: mỗi chiều là một dòng byte độc lập và có thể kết thúc riêng.

Tình huống sử dụng điển hình là khi một bên đã gửi xong yêu cầu nhưng vẫn cần nhận phản hồi. Bên đó gửi FIN để báo hết dữ liệu, bên kia nhận FIN và biết không còn dữ liệu đến nữa, nhưng vẫn có thể tiếp tục gửi dữ liệu theo chiều ngược lại.

Nếu không có half-close, việc đóng kết nối sẽ đóng cả hai chiều và bên gửi yêu cầu không thể nhận phản hồi qua cùng kết nối. Đây là lý do hàm đóng một chiều tồn tại riêng biệt với hàm đóng toàn bộ kết nối trong hầu hết API socket.

### 2.2.20. TIME_WAIT

Trạng thái TIME_WAIT là trạng thái mà bên đóng kết nối chủ động duy trì sau khi gửi xác nhận cuối cùng. Trạng thái này kéo dài trong khoảng hai lần thời gian sống tối đa của đoạn (maximum segment lifetime, MSL), thường được cấu hình là 60 giây trên nhiều hệ điều hành, tương ứng thời gian chờ 120 giây.

TIME_WAIT cần thiết vì hai lý do. Thứ nhất, nó bảo đảm xác nhận cuối cùng của mình được phía kia nhận. Nếu xác nhận đó bị mất, phía kia sẽ gửi lại FIN, và bên này còn trạng thái để trả lời lại. Nếu trạng thái đã bị hủy, phía kia sẽ nhận một đoạn RST thay vì xác nhận và có thể báo lỗi cho ứng dụng. Thứ hai, nó ngăn các đoạn cũ còn trôi nổi trên mạng được dùng để tạo kết nối mới trùng bộ bốn, tránh nhầm lẫn dữ liệu giữa hai phiên khác nhau.

TIME_WAIT gây ra vấn đề thực tế trên máy chủ đóng nhiều kết nối, đặc biệt là proxy hoặc máy chủ chịu tải cao, vì số cổng tạm thời có hạn và mỗi kết nối trong TIME_WAIT vẫn chiếm một cổng. Biện pháp xử lý gồm cho phía máy chủ đóng kết nối thụ động thay vì chủ động, dùng tùy chọn tái sử dụng địa chỉ trong một số trường hợp đặc biệt, và mở rộng dải cổng tạm thời.

### 2.2.21. Các câu hỏi cốt lõi về TCP

**Tại sao TCP cần thiết lập kết nối?** TCP cần đồng bộ số thứ tự khởi đầu, cửa sổ ban đầu và các tùy chọn giữa hai bên trước khi truyền dữ liệu. Không có bước này, bên nhận không phân biệt được dữ liệu mới với dữ liệu cũ còn trôi nổi, không biết kích thước cửa sổ hợp lệ và không có cơ sở để xác nhận hai chiều đều hoạt động. Kết nối còn tạo ra một bộ trạng thái chung để hai bên tham chiếu trong suốt phiên.

**TCP đảm bảo độ tin cậy bằng cách nào?** TCP đánh số từng byte, yêu cầu xác nhận tích lũy, truyền lại khi hết thời gian chờ hoặc khi nhận ba xác nhận trùng lặp, và dùng checksum để phát hiện dữ liệu hỏng. Bốn cơ chế này phối hợp: số thứ tự phát hiện thiếu, xác nhận báo tiến độ, truyền lại phục hồi, checksum loại bỏ dữ liệu hỏng.

**TCP xử lý packet bị mất như thế nào?** TCP phát hiện mất theo hai con đường. Nếu bên nhận nhận được đoạn có số thứ tự cao hơn mong đợi, nó gửi lại xác nhận cũ; ba lần lặp lại kích hoạt truyền lại nhanh đoạn bị thiếu. Nếu không có đủ xác nhận trùng lặp, bộ đếm thời gian hết hạn và kích hoạt truyền lại. Cả hai trường hợp đều kèm giảm cửa sổ tắc nghẽn.

**TCP đảm bảo thứ tự dữ liệu như thế nào?** Mỗi byte có số thứ tự. Bên nhận giữ dữ liệu trong bộ đệm và chỉ chuyển lên ứng dụng khi có đủ dãy byte liên tục bắt đầu từ byte mong đợi. Các đoạn đến sai thứ tự được giữ lại chờ lấp đầy khoảng trống, nhờ đó ứng dụng luôn nhận dòng byte đúng thứ tự dù mạng giao sai thứ tự.

**Flow Control khác Congestion Control như thế nào?** Điều khiển luồng bảo vệ bộ đệm của bên nhận và dựa trên thông tin bên nhận cung cấp; điều khiển tắc nghẽn bảo vệ mạng và dựa trên suy đoán của bên gửi về trạng thái mạng. Điều khiển luồng trả lời câu hỏi "bên nhận chịu được bao nhiêu", điều khiển tắc nghẽn trả lời câu hỏi "mạng chịu được bao nhiêu". Cửa sổ gửi hiệu dụng là giá trị nhỏ hơn của hai giới hạn.

**Tại sao TCP là byte stream chứ không phải message-oriented?** Vì TCP đánh số theo byte và không mang thông tin về ranh giới thông điệp. Việc gộp và chia dữ liệu được quyết định bởi tầng giao vận dựa trên kích thước cửa sổ và MSS, không dựa trên các lần gọi hàm của ứng dụng.

**Tại sao một lần send không tương ứng với một lần recv?** Vì ranh giới của lần gọi hàm gửi không được truyền trên mạng. TCP có thể gộp nhiều lần gửi nhỏ thành một đoạn, hoặc chia một lần gửi lớn thành nhiều đoạn. Bên nhận có thể nhận được một phần của một thông điệp hoặc nhiều thông điệp trong một lần gọi hàm nhận, tùy thời điểm dữ liệu đến và kích thước bộ đệm ứng dụng cung cấp.

## 2.3. UDP (User Datagram Protocol)

UDP (user datagram protocol) là giao thức tầng giao vận không kết nối, được định nghĩa trong RFC 768, cung cấp dịch vụ truyền datagram với chi phí tối thiểu và không có cơ chế đảm bảo.

### 2.3.1. Connectionless Communication

Truyền thông không kết nối (connectionless communication) nghĩa là bên gửi không cần thiết lập trạng thái với bên nhận trước khi gửi dữ liệu. Mỗi datagram là một đơn vị độc lập, mang đầy đủ địa chỉ nguồn và đích, và được xử lý mà không tham chiếu đến datagram trước hay sau.

Cách tiếp cận này loại bỏ hoàn toàn chi phí bắt tay và chi phí duy trì trạng thái. Đổi lại, bên gửi không biết bên nhận có tồn tại hay không, không biết dữ liệu có đến nơi hay không, và không có cơ chế phát hiện đường truyền đã hỏng.

Một hệ quả tinh tế là UDP không có khái niệm kết nối nên không có khái niệm đóng kết nối theo nghĩa TCP. Khi ứng dụng đóng socket UDP, không có đoạn FIN nào được gửi; bên kia chỉ phát hiện ra khi không còn nhận được dữ liệu hoặc khi gửi dữ liệu đến địa chỉ không còn ai lắng nghe.

### 2.3.2. UDP Datagram

Datagram là đơn vị dữ liệu của UDP, gồm tiêu đề 8 byte và phần dữ liệu. Mỗi datagram là một thông điệp nguyên vẹn: hoặc toàn bộ datagram được giao cho ứng dụng, hoặc không phần nào được giao.

Tính nguyên vẹn này khác biệt căn bản so với TCP. Với UDP, nếu ứng dụng gửi một datagram 1000 byte, ứng dụng bên nhận sẽ nhận đủ 1000 byte trong một lần gọi hàm nhận, miễn là datagram đó đến nơi. Với TCP, dữ liệu 1000 byte có thể được chia thành nhiều lần nhận.

Giới hạn kích thước datagram là 65535 byte trừ kích thước tiêu đề IP và tiêu đề UDP, nhưng trong thực tế kích thước an toàn nhỏ hơn nhiều để tránh phân mảnh IP. Kích thước tối đa thường được khuyến nghị là MTU trừ tiêu đề IP và UDP, khoảng 1472 byte với IPv4 trên Ethernet. Datagram lớn hơn sẽ bị phân mảnh ở tầng IP, và nếu một mảnh bị mất thì toàn bộ datagram bị hủy, khiến tỷ lệ mất tăng theo cấp số nhân với kích thước.

### 2.3.3. UDP Header

Tiêu đề UDP chỉ gồm bốn trường, mỗi trường 2 byte, tổng cộng 8 byte: cổng nguồn, cổng đích, độ dài và checksum.

Cổng nguồn cho phép bên nhận biết trả lời về đâu, dù trong nhiều giao thức ứng dụng trường này chỉ mang tính thông tin. Cổng đích xác định tiến trình nhận. Độ dài cho biết tổng kích thước datagram gồm tiêu đề và dữ liệu, cho phép bên nhận xác định ranh giới. Checksum bảo vệ tính toàn vẹn.

Sự tối giản này là lý do UDP có chi phí phụ trội thấp. So với 20 byte tiêu đề tối thiểu của TCP, 8 byte của UDP tiết kiệm 12 byte mỗi datagram, và không có bất kỳ xử lý trạng thái nào ở hai đầu.

### 2.3.4. UDP Checksum

Checksum UDP được tính trên toàn bộ datagram cùng với một tiêu đề giả lập chứa địa chỉ IP nguồn, địa chỉ IP đích, giao thức và độ dài. Tiêu đề giả lập cần thiết để phát hiện trường hợp datagram bị giao nhầm địa chỉ do lỗi định tuyến.

Trong IPv4, checksum là tùy chọn và có thể bằng 0 để bỏ qua, dù điều này hiếm khi được khuyến nghị. Trong IPv6, checksum là bắt buộc vì tầng mạng không còn checksum tiêu đề.

UDP checksum là checksum bù một (one's complement) của tổng các từ 16 bit. Cơ chế này phát hiện được phần lớn lỗi bit nhưng không phải mọi lỗi, và không có khả năng sửa lỗi. Khi phát hiện checksum sai, gói tin bị hủy mà không có thông báo, nên ứng dụng không biết dữ liệu đã mất.

### 2.3.5. Đặc điểm và giới hạn của UDP

UDP không đảm bảo giao nhận, không đảm bảo thứ tự, không phát hiện trùng lặp và không có điều khiển luồng hay điều khiển tắc nghẽn. Những giới hạn này không phải là khuyết điểm mà là quyết định thiết kế nhằm giữ cho giao thức tối giản.

Việc không có điều khiển tắc nghẽn có hệ quả hai chiều. Một mặt nó cho phép ứng dụng kiểm soát hoàn toàn tốc độ gửi, điều cần thiết cho các ứng dụng thời gian thực cần duy trì nhịp gửi ổn định. Mặt khác nó có thể gây bất công bằng với TCP: ứng dụng UDP có thể chiếm phần lớn băng thông khi mạng tắc nghẽn, vì TCP tự giảm tốc độ còn UDP thì không. Đây là lý do các giao thức dựa trên UDP ở quy mô lớn thường tự cài đặt cơ chế điều khiển tắc nghẽn riêng ở tầng ứng dụng, như QUIC và các giao thức truyền video hiện đại.

### 2.3.6. UDP có đảm bảo thứ tự dữ liệu không?

Không. UDP không gán số thứ tự và không có cơ chế sắp xếp lại. Hai datagram gửi liên tiếp có thể đến đích theo thứ tự ngược, hoặc có thể đi qua các đường khác nhau với độ trễ khác nhau. Thứ tự duy nhất mà UDP bảo đảm là thứ tự trong phạm vi một datagram, tức là các byte bên trong một datagram giữ nguyên vị trí tương đối.

Nếu ứng dụng cần thứ tự, ứng dụng phải tự thêm số thứ tự và tự sắp xếp. Đây là cách nhiều giao thức tầng ứng dụng trên UDP hoạt động, chẳng hạn RTP dùng số thứ tự và dấu thời gian cho luồng âm thanh, video.

### 2.3.7. UDP có đảm bảo giao nhận không?

Không. UDP không có xác nhận và không có truyền lại. Datagram có thể bị mất ở bất kỳ điểm nào: bị hủy tại bộ đệm của thiết bị trung gian do đầy, bị loại bỏ do checksum sai, bị chặn bởi tường lửa, hoặc bị mất trên đường truyền không dây. Bên gửi không nhận được bất kỳ thông báo nào về việc mất.

Điều này không có nghĩa UDP hoàn toàn không có thông tin lỗi. Giao thức ICMP có thể báo lỗi như cổng đích không tồn tại hoặc gói tin quá lớn, nhưng ICMP không đáng tin cậy và nhiều mạng chặn nó. Vì vậy ứng dụng không nên phụ thuộc vào ICMP để phát hiện lỗi giao nhận.

### 2.3.8. UDP Broadcast và Multicast

Quảng bá UDP (broadcast) cho phép gửi một datagram đến mọi máy trong mạng con bằng cách dùng địa chỉ quảng bá của mạng đó hoặc địa chỉ `255.255.255.255`. Datagram được gửi một lần và tầng liên kết dữ liệu nhân bản nó cho mọi máy trong miền quảng bá.

Cơ chế này hữu ích cho việc khám phá dịch vụ trong mạng cục bộ, chẳng hạn giao thức tìm máy chủ DHCP hoặc phát hiện thiết bị trong mạng gia đình. Giới hạn của broadcast là nó không vượt qua router, nên chỉ có hiệu lực trong một mạng con, và nó tạo ra lưu lượng không mong muốn cho mọi máy, kể cả máy không quan tâm.

Multicast UDP cho phép gửi một datagram đến một nhóm máy đã đăng ký nhận. Địa chỉ multicast IPv4 nằm trong khối `224.0.0.0/4`. Máy muốn nhận phải tham gia nhóm bằng thông điệp IGMP ở IPv4 hoặc MLD ở IPv6, và router có thể dùng giao thức định tuyến multicast để chuyển datagram đến các mạng có thành viên.

Multicast hiệu quả hơn broadcast ở quy mô lớn: nó chỉ gửi đến những mạng thực sự có người nhận, không gửi đến toàn bộ mạng con, và nó có thể mở rộng qua nhiều router. Ứng dụng tiêu biểu gồm phát trực tuyến, cập nhật trạng thái thị trường và phân phối phần mềm trong mạng doanh nghiệp.

### 2.3.9. Các trường hợp sử dụng UDP

UDP phù hợp khi ứng dụng cần độ trễ thấp hoặc cần kiểm soát cách xử lý mất mát, hoặc khi chi phí thiết lập kết nối lớn hơn lợi ích của nó.

DNS dùng UDP cho các truy vấn thông thường vì mỗi truy vấn chỉ cần một vòng khứ hồi và việc thiết lập kết nối TCP cho mỗi truy vấn sẽ làm tăng đáng kể độ trễ. Khi phản hồi quá lớn hoặc khi cần độ tin cậy cao hơn, DNS chuyển sang TCP hoặc dùng cơ chế mở rộng.

DHCP dùng UDP vì máy khách chưa có địa chỉ IP, nên không thể thiết lập kết nối TCP theo cách thông thường. Quảng bá UDP là cách duy nhất để máy chưa có địa chỉ liên lạc được với máy chủ.

Trò chơi trực tuyến dùng UDP vì độ trễ thấp quan trọng hơn độ chính xác tuyệt đối. Khi một gói tin cập nhật vị trí bị mất, gói tin tiếp theo đã chứa trạng thái mới hơn, nên việc truyền lại gói cũ là vô ích. Các trò chơi hiện đại thường thêm cơ chế tự phục hồi ở tầng ứng dụng.

Truyền phát âm thanh và video dùng UDP hoặc các giao thức dựa trên UDP vì chờ truyền lại sẽ làm hỏng trải nghiệm. Thay vào đó, ứng dụng chấp nhận mất một phần dữ liệu và dùng kỹ thuật bù trừ như nội suy khung hình hoặc che giấu mất gói.

VoIP dùng UDP vì lý do tương tự. Độ trễ và jitter quan trọng hơn độ chính xác từng mẫu âm thanh, và một cuộc hội thoại có thể chịu được mất một phần nhỏ dữ liệu nhưng không chịu được độ trễ tăng do truyền lại.

QUIC dùng UDP làm nền tảng để xây dựng cơ chế truyền tải tin cậy ở tầng ứng dụng, kết hợp ưu điểm của UDP về khả năng đi qua thiết bị trung gian và khả năng tùy biến với các đảm bảo của TCP.

### 2.3.10. Tại sao UDP vẫn được sử dụng rộng rãi

UDP được sử dụng rộng rãi vì những đảm bảo của TCP có chi phí, và chi phí đó không phải lúc nào cũng đáng trả.

Thứ nhất, UDP có độ trễ khởi đầu thấp hơn. TCP cần ít nhất một vòng khứ hồi để thiết lập kết nối trước khi gửi dữ liệu đầu tiên. Với ứng dụng gửi một yêu cầu duy nhất, chi phí này chiếm phần lớn tổng thời gian. UDP gửi được ngay.

Thứ hai, UDP không có trạng thái kết nối nên máy chủ có thể phục vụ số lượng lớn máy khách mà không cần lưu trạng thái cho từng kết nối. Điều này quan trọng với các dịch vụ chịu tải rất cao hoặc chịu tấn công từ chối dịch vụ.

Thứ ba, UDP cho phép ứng dụng tự quyết định cách xử lý mất mát. Với nhiều ứng dụng, truyền lại là phản ứng sai: gửi lại dữ liệu cũ làm tăng tải và có thể gây ra tình trạng tệ hơn. UDP cho phép ứng dụng chọn giữa bỏ qua, bù trừ hoặc truyền lại có chọn lọc.

Thứ tư, UDP dễ đi qua thiết bị trung gian hơn trong một số trường hợp. Một số thiết bị và tường lửa xử lý UDP đơn giản hơn, và việc mở một cổng UDP thường ít phức tạp hơn so với các cấu hình liên quan đến TCP.

Thứ năm, UDP là nền tảng cho các giao thức mới cần kiểm soát hoàn toàn cơ chế truyền tải. QUIC, WebRTC và nhiều giao thức hiện đại xây dựng trên UDP vì họ muốn tự cài đặt điều khiển tắc nghẽn, mã hóa và đa luồng mà không bị ràng buộc bởi hành vi cố định của TCP trong nhân hệ điều hành.

## 2.4. So sánh TCP và UDP

| Tiêu chí | TCP | UDP |
|---|---|---|
| Connection | Hướng kết nối, cần bắt tay ba bước | Không kết nối, gửi ngay |
| Reliability | Có xác nhận và truyền lại, dữ liệu đến đầy đủ | Không đảm bảo, có thể mất |
| Ordering | Bảo toàn thứ tự byte | Không bảo toàn thứ tự |
| Flow Control | Có, dựa trên cửa sổ nhận | Không có |
| Congestion Control | Có, dựa trên cửa sổ tắc nghẽn | Không có ở tầng giao vận |
| Data Transmission Model | Dòng byte liên tục, không ranh giới thông điệp | Datagram nguyên vẹn, có ranh giới |
| Header Overhead | Tối thiểu 20 byte, có thể đến 60 byte với tùy chọn | 8 byte cố định |
| Latency | Cao hơn do bắt tay và cơ chế điều khiển | Thấp hơn, gửi ngay được |
| Duplicate Detection | Có, nhờ số thứ tự | Không có |
| Checksum | Bắt buộc | Tùy chọn ở IPv4, bắt buộc ở IPv6 |
| Broadcast / Multicast | Không hỗ trợ | Hỗ trợ |
| Use Cases | Web, email, truyền tệp, cơ sở dữ liệu, SSH | DNS, DHCP, trò chơi, VoIP, phát trực tuyến, QUIC |

Sự khác biệt có ý nghĩa thực tiễn nhất nằm ở mô hình truyền dữ liệu. TCP là dòng byte nên ứng dụng phải tự định nghĩa cách phân tách thông điệp, nhưng đổi lại có thể truyền khối dữ liệu lớn mà không lo về kích thước. UDP là datagram nên ranh giới thông điệp được bảo toàn, nhưng ứng dụng phải tự quản lý kích thước và tự xử lý mất mát.

Việc chọn giao thức nên xuất phát từ yêu cầu của ứng dụng. Nếu ứng dụng cần mọi byte phải đến đúng thứ tự và không thể tự xử lý mất mát, TCP là lựa chọn tự nhiên. Nếu ứng dụng cần độ trễ thấp, chấp nhận mất một phần dữ liệu, hoặc cần kiểm soát hoàn toàn cơ chế truyền tải, UDP phù hợp hơn. Trong nhiều hệ thống thực tế, cả hai được dùng cùng lúc cho các mục đích khác nhau: điều khiển qua TCP, dữ liệu thời gian thực qua UDP.

Một điểm cần tránh là quan niệm UDP luôn nhanh hơn TCP. Trên đường truyền chất lượng tốt và ít mất gói, TCP có thể đạt thông lượng gần bằng UDP nhờ các cơ chế điều khiển tắc nghẽn hiện đại, và chi phí bắt tay chỉ là một lần trên toàn phiên. Ưu thế của UDP rõ ràng nhất khi độ trễ khởi đầu quan trọng hoặc khi mạng có mất mát thường xuyên mà truyền lại là phản ứng không phù hợp.

## 2.5. QUIC

QUIC là giao thức truyền tải có kiểm soát tắc nghẽn, có mã hóa, được định nghĩa trong RFC 9000 (cơ chế truyền tải), RFC 9001 (sử dụng TLS 1.3) và RFC 9002 (phục hồi mất mát và điều khiển tắc nghẽn). Giao thức này chạy trên UDP và được thiết kế để thay thế TCP trong các kết nối cần độ trễ thấp và đa luồng.

### 2.5.1. Tại sao QUIC được phát triển

QUIC ra đời để giải quyết một số hạn chế của TCP và của sự kết hợp TCP với TLS. Hạn chế thứ nhất là chi phí khởi đầu: một kết nối HTTPS truyền thống cần một vòng khứ hồi cho bắt tay TCP, rồi thêm hai vòng khứ hồi cho bắt tay TLS 1.2, hoặc một vòng khứ hồi cho TLS 1.3, trước khi có thể gửi dữ liệu ứng dụng. Với đường truyền xa, chi phí này rất lớn.

Hạn chế thứ hai là tắc nghẽn đầu dòng (head-of-line blocking). Vì TCP cung cấp một dòng byte duy nhất, khi một đoạn bị mất, tất cả dữ liệu phía sau phải chờ dù chúng thuộc về các yêu cầu độc lập. Nếu một trang web có nhiều tài nguyên được tải qua một kết nối, mất một gói tin làm chậm toàn bộ các tài nguyên khác.

Hạn chế thứ ba là khó cải tiến. TCP được cài đặt trong nhân hệ điều hành, nên mọi thay đổi cần nhiều năm để triển khai trên toàn bộ các thiết bị. Các thiết bị trung gian như tường lửa và thiết bị phiên dịch địa chỉ thường chỉ hiểu TCP theo cách cố định, khiến việc thêm đặc điểm mới trở nên khó khăn.

Hạn chế thứ tư là khó cố định kết nối khi mạng thay đổi. Khi thiết bị di động chuyển từ Wi-Fi sang mạng di động, địa chỉ IP thay đổi và kết nối TCP bị đứt, buộc phải thiết lập lại từ đầu.

### 2.5.2. QUIC sử dụng UDP như thế nào

QUIC sử dụng UDP như phương tiện vận chuyển nhưng không kế thừa bất kỳ cơ chế nào của UDP. Toàn bộ logic truyền tải tin cậy, điều khiển luồng, điều khiển tắc nghẽn và phục hồi mất mát được cài đặt trong QUIC ở không gian người dùng, gói bên trong datagram UDP.

Cần hiểu rõ sự khác biệt để không nhầm QUIC với UDP. UDP chỉ là giao thức vận chuyển datagram không đảm bảo; QUIC là giao thức truyền tải tin cậy, có kết nối, có đa luồng và có mã hóa, được đóng gói trong datagram UDP. Nếu coi QUIC là "UDP có thêm tính năng" thì đã bỏ qua việc toàn bộ cơ chế tin cậy được xây dựng mới ở tầng ứng dụng.

Việc chọn UDP làm nền tảng có lý do thực dụng. UDP được hỗ trợ bởi hầu hết thiết bị mạng và có sẵn trong mọi ngăn xếp giao thức, nên QUIC có thể triển khai mà không cần thay đổi hạ tầng. Các giao thức mới chạy trên IP trực tiếp sẽ bị nhiều thiết bị trung gian chặn vì không nhận ra.

### 2.5.3. QUIC Connection

Kết nối QUIC được xác định bởi một mã định danh kết nối (connection ID) thay vì bộ bốn địa chỉ và cổng. Đây là điểm khác biệt quan trọng so với TCP.

Cơ chế này cho phép kết nối tồn tại độc lập với địa chỉ mạng của hai đầu. Khi địa chỉ IP hoặc cổng thay đổi, kết nối vẫn giữ nguyên nhờ mã định danh, và QUIC có thể tiếp tục truyền dữ liệu trên địa chỉ mới sau khi xác thực.

Mã định danh kết nối được hai bên chọn và trao đổi trong quá trình bắt tay. Mỗi bên có thể cung cấp nhiều mã dự phòng để dùng khi chuyển mạng, và mã có thể có độ dài khác nhau tùy thỏa thuận.

### 2.5.4. QUIC Streams

QUIC cung cấp nhiều luồng (stream) độc lập trên một kết nối. Mỗi luồng là một dòng byte có thứ tự riêng, và việc mất dữ liệu trên một luồng không ảnh hưởng đến các luồng khác.

Đây là giải pháp trực tiếp cho vấn đề tắc nghẽn đầu dòng của TCP. Trong HTTP/2 trên TCP, nhiều yêu cầu được ghép trên một kết nối nhưng vẫn phải chờ nhau khi mất gói. Trong HTTP/3 trên QUIC, mỗi yêu cầu có thể dùng một luồng riêng, nên mất gói ở một yêu cầu không chặn các yêu cầu khác.

QUIC phân biệt hai loại luồng. Luồng hai chiều cho phép cả hai bên gửi và nhận trên cùng một luồng, phù hợp với mô hình yêu cầu – phản hồi. Luồng một chiều chỉ cho phép một bên gửi, phù hợp với dữ liệu một chiều như cập nhật trạng thái.

Mỗi luồng có cơ chế điều khiển luồng riêng, nhưng điều khiển tắc nghẽn được chia sẻ trên toàn kết nối. Sự phân biệt này cần thiết vì bộ đệm là tài nguyên của từng luồng, còn băng thông là tài nguyên của toàn kết nối.

### 2.5.5. TLS 1.3 Integration

QUIC tích hợp TLS 1.3 trực tiếp vào quá trình bắt tay thay vì chạy TLS như một lớp riêng bên trên TCP. TLS 1.3 được định nghĩa trong RFC 8446, và việc tích hợp này được quy định trong RFC 9001.

Sự tích hợp mang lại hai lợi ích. Thứ nhất, nó giảm số vòng khứ hồi cần thiết: một kết nối mới chỉ cần một vòng khứ hồi để vừa bắt tay truyền tải vừa bắt tay mã hóa, và với lần kết nối tiếp theo có thể đạt không vòng khứ hồi nếu có khóa phiên trước đó. Thứ hai, nó bảo vệ nhiều thông tin điều khiển hơn: không chỉ dữ liệu ứng dụng được mã hóa mà phần lớn thông tin điều khiển của QUIC cũng được mã hóa.

Việc mã hóa thông tin điều khiển có hệ quả với thiết bị trung gian. Các thiết bị chỉ có thể thấy thông tin tối thiểu ở tầng giao vận và không thể can thiệp vào cơ chế truyền tải. Đây là mục tiêu thiết kế có chủ đích, giúp QUIC không bị ảnh hưởng bởi các thiết bị trung gian được cấu hình cho TCP.

Một khía cạnh cần chú ý là không có kết nối QUIC nào không được mã hóa. TLS không phải là tùy chọn mà là thành phần bắt buộc của giao thức, khác với TCP nơi dữ liệu có thể truyền dạng rõ.

### 2.5.6. Connection Migration

Chuyển dịch kết nối (connection migration) là khả năng giữ nguyên kết nối khi địa chỉ mạng của một đầu thay đổi. Đây là tính năng được thiết kế cho thiết bị di động.

Khi thiết bị chuyển từ Wi-Fi sang mạng di động, địa chỉ IP thay đổi. Với TCP, kết nối đứt vì bộ bốn không còn hợp lệ. Với QUIC, thiết bị gửi gói tin từ địa chỉ mới với mã định danh kết nối cũ, và máy chủ nhận ra kết nối và tiếp tục phiên.

Cơ chế này cần xác thực để tránh bị chiếm đoạt. QUIC yêu cầu bên chuyển địa chỉ chứng minh quyền sở hữu địa chỉ mới bằng cách trả lời một thử thách trên đường dẫn mới trước khi chuyển toàn bộ lưu lượng. Ngoài ra còn có cơ chế giới hạn số lần chuyển dịch để chống tấn công.

### 2.5.7. So sánh QUIC và TCP

| Tiêu chí | TCP | QUIC |
|---|---|---|
| Tầng vận chuyển | Trong nhân hệ điều hành | Trong không gian người dùng trên UDP |
| Mã hóa | Tùy chọn qua TLS ở lớp trên | Bắt buộc, tích hợp TLS 1.3 |
| Bắt tay | TCP + TLS riêng, cộng dồn vòng khứ hồi | Tích hợp, một vòng khứ hồi, hỗ trợ 0-RTT |
| Đa luồng | Không có, phải dùng nhiều kết nối hoặc ghép ở tầng ứng dụng | Có, nhiều luồng độc lập trên một kết nối |
| Tắc nghẽn đầu dòng | Xảy ra trên toàn kết nối | Chỉ trong phạm vi một luồng |
| Định danh kết nối | Bộ bốn địa chỉ và cổng | Mã định danh kết nối độc lập |
| Chuyển mạng | Kết nối đứt | Hỗ trợ chuyển dịch kết nối |
| Khả năng tiến hóa | Khó, do cài đặt trong nhân và thiết bị trung gian | Dễ, do cài đặt ở người dùng và mã hóa điều khiển |
| Hỗ trợ thiết bị trung gian | Rất tốt | Có thể bị chặn nếu UDP bị chặn |
| Chi phí xử lý | Thấp hơn ở nhân | Cao hơn ở người dùng |

Sự khác biệt quan trọng nhất là QUIC đặt cơ chế truyền tải vào không gian người dùng. Điều này cho phép cập nhật nhanh và tùy biến, nhưng cũng làm tăng chi phí xử lý vì dữ liệu phải đi qua nhiều lần sao chép và xử lý ở tầng ứng dụng thay vì trong nhân. Nhiều cài đặt hiện đại giảm chi phí này bằng kỹ thuật gửi và nhận gói tin hàng loạt.

Một hạn chế thực tế của QUIC là một số mạng doanh nghiệp chặn UDP hoặc giới hạn lưu lượng UDP vì lý do bảo mật. Trong trường hợp đó, trình duyệt và máy chủ phải quay lại dùng HTTP/2 trên TCP, nên các hệ thống triển khai HTTP/3 thường vẫn duy trì đường dự phòng.

### 2.5.8. Vai trò của QUIC trong HTTP/3

HTTP/3 là phiên bản HTTP chạy trên QUIC, được định nghĩa trong RFC 9114. Việc chuyển từ TCP sang QUIC giải quyết trực tiếp các vấn đề mà HTTP/2 để lại.

HTTP/2 ghép nhiều yêu cầu trên một kết nối TCP để giảm chi phí thiết lập. Cách này hiệu quả khi mạng tốt nhưng gây ra vấn đề khi mất gói: một gói bị mất chặn tất cả các luồng. HTTP/3 giữ ý tưởng ghép kênh nhưng đặt nó trên QUIC, nơi mỗi luồng độc lập về thứ tự, nên mất gói chỉ ảnh hưởng luồng chứa gói đó.

HTTP/3 cũng thừa hưởng lợi ích của bắt tay tích hợp, giảm thời gian thiết lập kết nối, và của chuyển dịch kết nối, hữu ích cho người dùng di động. Đổi lại, HTTP/3 không thể dùng các tối ưu hóa dành riêng cho TCP như một số thiết bị tăng tốc, và yêu cầu hạ tầng hỗ trợ UDP.

## 2.6. HTTP và HTTPS

HTTP (hypertext transfer protocol) là giao thức tầng ứng dụng được định nghĩa trong RFC 9110 (ngữ nghĩa), RFC 9111 (bộ nhớ đệm) và RFC 9112 (cú pháp HTTP/1.1), dùng để trao đổi tài nguyên giữa máy khách và máy chủ theo mô hình yêu cầu – phản hồi.

### 2.6.1. HTTP là gì

HTTP là giao thức hướng văn bản ở các phiên bản đầu, trong đó máy khách gửi một yêu cầu mô tả tài nguyên cần lấy và máy chủ trả về một phản hồi chứa kết quả hoặc thông tin lỗi. Giao thức này không quy định cách trình bày tài nguyên mà chỉ quy định cách trao đổi thông điệp.

HTTP được thiết kế để hoạt động trên nhiều loại tầng vận chuyển. Trong thực tế, HTTP/1.0, HTTP/1.1 và HTTP/2 chạy trên TCP, còn HTTP/3 chạy trên QUIC. Sự độc lập này cho phép giao thức tiến hóa mà không cần thay đổi ngữ nghĩa.

Việc các phiên bản đầu đặt HTTP trên TCP xuất phát từ yêu cầu của chính bài toán trao đổi tài nguyên. Thông điệp HTTP gồm phần tiêu đề văn bản có độ dài thay đổi, dòng trống phân tách và phần thân có kích thước tùy ý; để diễn giải chính xác, bên nhận cần một dòng byte có thứ tự và không mất mát. TCP cung cấp đúng tính chất đó, nên tầng ứng dụng không phải tự cài đặt đánh số thứ tự, xác nhận và truyền lại. TCP cũng có sẵn trong mọi hệ điều hành và đi qua được hầu hết thiết bị trung gian, điều kiện cần để một giao thức mới được triển khai rộng rãi vào đầu thập niên 1990.

Đổi lại, việc dựa hoàn toàn vào TCP đặt ra giới hạn mà HTTP phải chấp nhận trong nhiều năm. Mọi yêu cầu trên một kết nối TCP đều nằm trong cùng một dòng byte, nên mất một đoạn làm chậm toàn bộ các yêu cầu phía sau. Ngoài ra, TCP không có cơ chế ghép kênh, nên HTTP/1.1 buộc phải mở nhiều kết nối song song để đạt hiệu năng chấp nhận được. Chính hai giới hạn này là động lực để HTTP/2 thêm ghép kênh ở tầng ứng dụng và HTTP/3 chuyển hẳn sang QUIC.

### 2.6.2. Request và Response

Yêu cầu (request) là thông điệp do máy khách gửi, gồm một dòng yêu cầu chứa phương thức, đường dẫn và phiên bản giao thức; các dòng tiêu đề; một dòng trống; và phần thân tùy chọn.

Phản hồi (response) là thông điệp do máy chủ gửi, gồm một dòng trạng thái chứa phiên bản giao thức, mã trạng thái và mô tả ngắn; các dòng tiêu đề; một dòng trống; và phần thân tùy chọn.

```mermaid
sequenceDiagram
    participant C as Client
    participant S as Server
    C->>S: GET /index.html HTTP/1.1
    C->>S: Host: example.com
    C->>S: Accept: text/html
    Note over S: Xử lý yêu cầu
    S->>C: HTTP/1.1 200 OK
    S->>C: Content-Type: text/html
    S->>C: Content-Length: 1256
    S->>C: (phần thân)
```

Mô hình này gọi là hỏi – đáp: máy khách luôn là bên khởi tạo, máy chủ không tự gửi dữ liệu mà không có yêu cầu. Đây là hạn chế căn bản của HTTP so với các giao thức song công, và là lý do WebSocket ra đời cho các ứng dụng cần máy chủ chủ động đẩy dữ liệu.

### 2.6.3. HTTP Message Structure

Cấu trúc thông điệp HTTP gồm bốn phần. Dòng đầu (start line) khác nhau giữa yêu cầu và phản hồi. Phần tiêu đề (header fields) gồm các dòng dạng `Tên: Giá trị`. Dòng trống đánh dấu kết thúc phần tiêu đề. Phần thân (message body) chứa dữ liệu, có thể rỗng.

Việc phân tách bằng dòng trống cần thiết vì tiêu đề có số lượng và độ dài thay đổi. Bên nhận đọc từng dòng cho đến khi gặp dòng trống, sau đó dùng thông tin trong tiêu đề như trường độ dài nội dung hoặc mã hóa chuyển giao để xác định cách đọc phần thân.

Một điểm quan trọng là HTTP/2 và HTTP/3 không dùng định dạng văn bản này mà dùng định dạng nhị phân với khung (frame). Tuy nhiên ngữ nghĩa của phương thức, mã trạng thái và tiêu đề được giữ nguyên, chỉ khác cách truyền.

### 2.6.4. HTTP Method

Phương thức (method) mô tả hành động mong muốn trên tài nguyên. Mỗi phương thức có hai thuộc tính quan trọng là tính an toàn (safe) và tính lũy đẳng (idempotent).

| Phương thức | Mục đích | An toàn | Lũy đẳng | Có phần thân |
|---|---|---|---|---|
| GET | Lấy biểu diễn của tài nguyên | Có | Có | Không khuyến nghị |
| HEAD | Lấy tiêu đề của tài nguyên, không có thân | Có | Có | Không |
| POST | Gửi dữ liệu để xử lý, thường tạo tài nguyên mới | Không | Không | Có |
| PUT | Thay thế toàn bộ tài nguyên tại URI | Không | Có | Có |
| PATCH | Cập nhật một phần tài nguyên | Không | Không bắt buộc | Có |
| DELETE | Xóa tài nguyên | Không | Có | Có thể không |
| OPTIONS | Liệt kê các phương thức được hỗ trợ | Có | Có | Không |
| TRACE | Phản chiếu yêu cầu để chẩn đoán | Có | Có | Không |
| CONNECT | Thiết lập đường hầm | Không | Không | Không |

Tính an toàn nghĩa là phương thức không thay đổi trạng thái tài nguyên trên máy chủ, cho phép bộ nhớ đệm và công cụ tìm kiếm gọi mà không lo hậu quả. Tính lũy đẳng nghĩa là gọi nhiều lần cho kết quả như gọi một lần, cho phép máy khách tự động thử lại khi gặp lỗi mạng.

Sự phân biệt này có hệ quả thực tiễn quan trọng. Nếu một phương thức lũy đẳng bị lỗi kết nối, máy khách có thể thử lại an toàn. Nếu phương thức không lũy đẳng như POST bị lỗi kết nối sau khi máy chủ đã xử lý, việc thử lại có thể tạo ra hai bản ghi thay vì một. Đây là lý do các hệ thống cần cơ chế chống trùng lặp cho các yêu cầu không lũy đẳng.

### 2.6.5. HTTP Status Code

Mã trạng thái (status code) là số ba chữ số cho biết kết quả xử lý yêu cầu. Chữ số đầu tiên xác định nhóm.

| Nhóm | Ý nghĩa | Ví dụ |
|---|---|---|
| 1xx | Thông tin, yêu cầu đang được xử lý | 100 Continue, 101 Switching Protocols |
| 2xx | Thành công | 200 OK, 201 Created, 204 No Content |
| 3xx | Chuyển hướng | 301 Moved Permanently, 302 Found, 304 Not Modified |
| 4xx | Lỗi do yêu cầu của máy khách | 400 Bad Request, 401 Unauthorized, 403 Forbidden, 404 Not Found, 429 Too Many Requests |
| 5xx | Lỗi do máy chủ | 500 Internal Server Error, 502 Bad Gateway, 503 Service Unavailable, 504 Gateway Timeout |

Cần phân biệt 401 và 403. Mã 401 chỉ ra rằng máy khách chưa được xác thực hoặc thông tin xác thực không hợp lệ, nên cần cung cấp thông tin đăng nhập. Mã 403 chỉ ra rằng máy khách đã được nhận diện nhưng không có quyền, và việc cung cấp lại thông tin đăng nhập không giúp ích.

Cần phân biệt 502 và 504. Mã 502 chỉ ra rằng máy chủ đóng vai trò cổng nhận được phản hồi không hợp lệ từ dịch vụ phía sau. Mã 504 chỉ ra rằng máy chủ cổng không nhận được phản hồi kịp thời, tức là vấn đề là thời gian chờ.

Mã 304 Not Modified là cơ chế quan trọng trong việc tiết kiệm băng thông: máy chủ báo rằng tài nguyên chưa thay đổi kể từ phiên bản máy khách đã có, nên máy khách dùng lại bản trong bộ nhớ đệm.

### 2.6.6. HTTP Header

Tiêu đề (header) mang thông tin bổ sung về yêu cầu hoặc phản hồi. Tiêu đề được chia thành bốn nhóm theo chức năng.

Tiêu đề chung (general header) áp dụng cho cả hai chiều như `Date`, `Connection` và `Cache-Control`. Tiêu đề yêu cầu (request header) cung cấp thông tin về máy khách như `User-Agent`, `Accept` và `Authorization`. Tiêu đề phản hồi (response header) cung cấp thông tin về máy chủ và phản hồi như `Server` và `Set-Cookie`. Tiêu đề thực thể (entity header) mô tả phần thân như `Content-Type`, `Content-Length` và `Content-Encoding`.

Ngữ nghĩa của một số tiêu đề quan trọng cần nắm. `Host` xác định tên miền của máy chủ, cần thiết vì cùng một địa chỉ IP có thể phục vụ nhiều tên miền. `Content-Length` cho biết kích thước phần thân tính bằng byte. `Transfer-Encoding` với giá trị `chunked` cho phép truyền phần thân có độ dài chưa biết trước bằng cách chia thành các khối có kích thước. `Connection` với giá trị `keep-alive` hoặc `close` điều khiển việc tái sử dụng kết nối.

### 2.6.7. HTTP Body

Phần thân (body) chứa dữ liệu thực sự được truyền. Với yêu cầu, thân thường chứa dữ liệu biểu mẫu hoặc tài liệu được gửi lên. Với phản hồi, thân chứa tài nguyên được yêu cầu hoặc mô tả lỗi.

Cách xác định độ dài phần thân có ba hình thức. Thứ nhất là tiêu đề `Content-Length` cho biết kích thước chính xác. Thứ hai là mã hóa chuyển giao dạng khối, trong đó mỗi khối có dòng riêng cho biết kích thước. Thứ ba là đọc cho đến khi kết nối đóng, thường gặp trong HTTP/1.0.

Điểm cần chú ý khi đọc thân là phải xử lý trường hợp thân bị chia thành nhiều lần nhận ở tầng giao vận, và trường hợp thân có thể bị nén. Ba tiêu đề `Content-Encoding`, `Transfer-Encoding` và `Content-Type` mô tả ba khía cạnh khác nhau: cách nén dữ liệu, cách đóng khung khi truyền và định dạng nội dung.

### 2.6.8. Stateless Protocol

HTTP là giao thức không trạng thái (stateless): mỗi yêu cầu được xử lý độc lập, và máy chủ không được yêu cầu ghi nhớ bất cứ thông tin nào từ yêu cầu trước.

Đặc điểm này cần thiết vì nó cho phép máy chủ đơn giản hóa và mở rộng theo chiều ngang: bất kỳ máy chủ nào cũng có thể xử lý bất kỳ yêu cầu nào, nên bộ cân bằng tải không cần duy trì ràng buộc phiên. Nếu máy chủ giữ trạng thái phiên trong bộ nhớ, việc thêm máy chủ mới trở nên phức tạp vì phiên phải được chia sẻ hoặc chuyển hướng.

Tuy nhiên trong thực tế, ứng dụng cần trạng thái: người dùng đăng nhập một lần và không muốn đăng nhập lại cho mỗi yêu cầu. Vì vậy trạng thái được đặt ở tầng ứng dụng thông qua cookie và session, còn bản thân HTTP vẫn không trạng thái. Đây là điểm cần hiểu rõ: "HTTP không trạng thái" mô tả giao thức, không mô tả toàn bộ hệ thống ứng dụng.

### 2.6.9. Cookies

Cookie là cơ chế để máy chủ yêu cầu máy khách lưu trữ một lượng nhỏ dữ liệu và gửi lại trong các yêu cầu tiếp theo. Cơ chế được mô tả trong RFC 6265.

Máy chủ gửi cookie qua tiêu đề `Set-Cookie`, chứa một cặp tên – giá trị cùng các thuộc tính như `Domain`, `Path`, `Expires`, `Max-Age`, `Secure`, `HttpOnly` và `SameSite`. Máy khách giữ cookie và tự động thêm tiêu đề `Cookie` vào các yêu cầu khớp với domain và path.

Các thuộc tính có vai trò bảo mật quan trọng. `Secure` giới hạn cookie chỉ được gửi qua HTTPS. `HttpOnly` ngăn mã JavaScript đọc cookie, giảm thiệt hại khi có tấn công chèn mã. `SameSite` hạn chế việc cookie bị gửi kèm trong yêu cầu khởi phát từ trang khác, giảm khả năng bị tấn công giả mạo yêu cầu.

Cookie có giới hạn kích thước vài kilobyte mỗi cookie và giới hạn số cookie mỗi tên miền. Vì cookie được gửi kèm mọi yêu cầu đến tên miền, việc đặt dữ liệu lớn trong cookie làm tăng kích thước mọi yêu cầu. Đây là lý do dữ liệu phiên thường được giữ ở máy chủ, và cookie chỉ chứa mã định danh phiên.

### 2.6.10. Session

Phiên (session) là cơ chế duy trì trạng thái qua nhiều yêu cầu. Hai cách tiếp cận phổ biến là phiên phía máy chủ và phiên phía máy khách.

Phiên phía máy chủ lưu dữ liệu trong bộ lưu trữ phía máy chủ, gắn với một mã định danh, và gửi mã định danh đó cho máy khách qua cookie. Máy khách không thấy dữ liệu phiên. Cách này phù hợp khi dữ liệu phiên lớn hoặc cần bảo mật, nhưng yêu cầu bộ lưu trữ chia sẻ giữa các máy chủ để hệ thống mở rộng được.

Phiên phía máy khách lưu dữ liệu trong cookie hoặc mã thông báo, thường được ký để máy chủ kiểm tra tính toàn vẹn. Máy khách thấy dữ liệu phiên nên dữ liệu không được chứa thông tin bí mật, dù có ký. Cách này đơn giản trong mở rộng vì máy chủ không cần lưu trạng thái, và là nền tảng của các cơ chế mã thông báo trong hệ thống hiện đại.

### 2.6.11. HTTP Persistent Connection và Keep-Alive

Kết nối duy trì (persistent connection) là việc tái sử dụng một kết nối TCP cho nhiều yêu cầu HTTP liên tiếp thay vì mở kết nối mới cho mỗi yêu cầu. Cơ chế này cần thiết vì mỗi lần thiết lập kết nối TCP tốn ít nhất một vòng khứ hồi, cộng thêm chi phí thiết lập mã hóa nếu dùng HTTPS.

Trong HTTP/1.0, kết nối mặc định bị đóng sau mỗi phản hồi, và tiêu đề `Connection: keep-alive` được dùng để yêu cầu giữ kết nối. Trong HTTP/1.1, kết nối duy trì là mặc định, và tiêu đề `Connection: close` được dùng để yêu cầu đóng.

Cơ chế này mang lại cải thiện hiệu năng rõ rệt cho trang web có nhiều tài nguyên. Tuy nhiên trong HTTP/1.1, các yêu cầu trên cùng một kết nối vẫn được xử lý tuần tự, nên nếu một yêu cầu chậm, các yêu cầu sau phải chờ. Đây là vấn đề mà HTTP/2 giải quyết bằng ghép kênh.

Một khía cạnh thực tế là cả hai bên phải có thời gian chờ hợp lý cho kết nối nhàn rỗi. Nếu máy chủ giữ kết nối lâu nhưng máy khách đã bỏ, tài nguyên bị lãng phí. Nếu máy chủ đóng quá sớm, máy khách có thể gặp lỗi khi gửi yêu cầu trên kết nối vừa bị đóng. Các thiết kế hiện đại thường dùng thời gian chờ nhàn rỗi ngắn ở máy chủ kèm cơ chế thử lại ở máy khách.

### 2.6.12. HTTP/1.0 và HTTP/1.1

HTTP/1.0 được định nghĩa trong RFC 1945, là phiên bản đầu tiên được triển khai rộng rãi. Phiên bản này đơn giản: mỗi yêu cầu dùng một kết nối mới, và không có cơ chế bắt buộc cho việc duy trì kết nối.

HTTP/1.1 được định nghĩa trong RFC 9112, bổ sung nhiều cải tiến quan trọng. Kết nối duy trì trở thành mặc định. Tiêu đề `Host` trở thành bắt buộc, cho phép nhiều tên miền dùng chung một địa chỉ IP. Mã hóa chuyển giao dạng khối được chuẩn hóa. Cơ chế phạm vi byte (`Range`) cho phép tải một phần tài nguyên. Cơ chế bộ nhớ đệm được cải tiến với nhiều tiêu đề điều khiển hơn. Đường hầm qua `CONNECT` được hỗ trợ.

Hạn chế lớn nhất của HTTP/1.1 là tắc nghẽn đầu dòng ở cấp ứng dụng: mỗi kết nối chỉ xử lý một yêu cầu tại một thời điểm. Các trình duyệt giảm tác động bằng cách mở nhiều kết nối song song đến cùng một máy chủ, nhưng cách này tốn tài nguyên và không giải quyết triệt để. Một kỹ thuật khác gọi là ghép nối (pipelining) cho phép gửi nhiều yêu cầu mà không chờ phản hồi, nhưng triển khai phức tạp và bị lỗi trong thực tế nên không được sử dụng rộng rãi.

### 2.6.13. HTTP/2

HTTP/2 được định nghĩa trong RFC 9113, dựa trên giao thức SPDY của Google. Phiên bản này thay đổi cách truyền thông điệp nhưng giữ nguyên ngữ nghĩa của HTTP/1.1.

Thay đổi lớn nhất là chuyển từ định dạng văn bản sang định dạng nhị phân với khung, và cho phép ghép kênh (multiplexing): nhiều luồng yêu cầu – phản hồi chạy đồng thời trên một kết nối TCP. Mỗi khung thuộc về một luồng có mã định danh, nhờ đó các thông điệp có thể xen kẽ nhau.

HTTP/2 bổ sung nén tiêu đề bằng thuật toán HPACK được mô tả trong RFC 7541. Thuật toán này duy trì một bảng các tiêu đề đã dùng ở hai phía và chỉ gửi chỉ số hoặc phần khác biệt, giảm đáng kể kích thước tiêu đề trên các yêu cầu lặp lại.

HTTP/2 cũng bổ sung cơ chế đẩy phía máy chủ (server push), trong đó máy chủ có thể gửi tài nguyên mà máy khách chưa yêu cầu nhưng có khả năng sẽ cần. Cơ chế này được kỳ vọng nhiều nhưng trong thực tế gặp khó khăn vì máy chủ khó đoán chính xác tài nguyên cần thiết và bộ nhớ đệm của máy khách đã xử lý phần lớn nhu cầu; nhiều triển khai hiện nay đã ngừng sử dụng.

Hạn chế còn lại của HTTP/2 là nó vẫn chạy trên TCP nên chịu tắc nghẽn đầu dòng ở tầng giao vận. Ghép kênh ở tầng ứng dụng không giúp ích khi một đoạn TCP bị mất, vì tất cả các luồng đều nằm trong cùng dòng byte.

### 2.6.14. HTTP/3

HTTP/3 được định nghĩa trong RFC 9114, chạy trên QUIC thay vì TCP. Ngữ nghĩa HTTP được giữ nguyên nhưng toàn bộ mô hình truyền tải thay đổi.

Mỗi luồng HTTP/3 là một luồng QUIC riêng, nên mất gói chỉ ảnh hưởng luồng chứa gói đó. Điều này loại bỏ tắc nghẽn đầu dòng ở tầng giao vận. Cơ chế nén tiêu đề được thay bằng QPACK trong RFC 9204, được thiết kế để hoạt động đúng trong môi trường nhiều luồng độc lập, khác với HPACK vốn giả định thứ tự xử lý tuần tự.

HTTP/3 cũng thừa hưởng các lợi ích của QUIC: bắt tay tích hợp TLS 1.3 giảm vòng khứ hồi, hỗ trợ 0-RTT cho kết nối lại, mã hóa thông tin điều khiển và chuyển dịch kết nối khi mạng thay đổi.

### 2.6.15. So sánh HTTP/1.1, HTTP/2 và HTTP/3

| Tiêu chí | HTTP/1.1 | HTTP/2 | HTTP/3 |
|---|---|---|---|
| Tầng vận chuyển | TCP | TCP | QUIC trên UDP |
| Định dạng thông điệp | Văn bản | Nhị phân có khung | Nhị phân có khung |
| Ghép kênh | Không, cần nhiều kết nối | Có, nhiều luồng trên một kết nối | Có, nhiều luồng QUIC độc lập |
| Tắc nghẽn đầu dòng | Ở cấp ứng dụng | Vẫn còn ở tầng TCP | Chỉ trong một luồng |
| Nén tiêu đề | Không | HPACK | QPACK |
| Đẩy phía máy chủ | Không | Có, ít hiệu quả trong thực tế | Có, ít hiệu quả trong thực tế |
| Bắt tay | TCP + TLS riêng | TCP + TLS riêng | Tích hợp, hỗ trợ 0-RTT |
| Khôi phục kết nối khi đổi mạng | Không | Không | Có, nhờ mã định danh kết nối |
| Mức hỗ trợ hạ tầng | Toàn bộ | Rất rộng | Đang mở rộng, phụ thuộc UDP |
| Mức độ phức tạp triển khai | Thấp | Trung bình | Cao |

Khác biệt có ý nghĩa nhất là vị trí của tắc nghẽn đầu dòng. HTTP/2 giải quyết vấn đề ở tầng ứng dụng nhưng không chạm được vào tầng giao vận, nên lợi ích chỉ trọn vẹn khi mạng ít mất gói. HTTP/3 loại bỏ vấn đề bằng cách thay đổi tầng giao vận, đổi lại phụ thuộc vào việc UDP có được phép đi qua hay không.

### 2.6.16. HTTPS và TLS

HTTPS là HTTP chạy trên một kênh mã hóa, trong thực tế là TLS (transport layer security). TLS được định nghĩa trong RFC 8446 cho phiên bản 1.3 và RFC 5246 cho phiên bản 1.2.

HTTPS khác HTTP ở ba khía cạnh. Thứ nhất là tính bảo mật: dữ liệu được mã hóa nên người quan sát trên đường truyền không đọc được nội dung. Thứ hai là tính toàn vẹn: dữ liệu được bảo vệ bằng mã xác thực thông điệp nên sửa đổi trên đường truyền bị phát hiện. Thứ ba là tính xác thực: máy khách xác minh danh tính máy chủ thông qua chứng chỉ số, ngăn kẻ tấn công giả mạo máy chủ.

Cần hiểu rằng HTTPS không thay đổi bản chất của HTTP. Cùng một yêu cầu và phản hồi được truyền, chỉ khác là được bọc trong kênh mã hóa. Các vấn đề của HTTP như không trạng thái hay tắc nghẽn đầu dòng vẫn tồn tại.

### 2.6.17. TLS bảo vệ dữ liệu như thế nào

TLS kết hợp ba nhóm cơ chế mã hóa với ba mục đích khác nhau.

Mã hóa bất đối xứng (asymmetric encryption) được dùng trong quá trình bắt tay để trao đổi khóa phiên mà không cần chia sẻ bí mật trước. Máy chủ có cặp khóa công khai và khóa riêng; máy khách dùng khóa công khai để mã hóa hoặc để xác minh chữ ký. Thuật toán thường dùng gồm RSA và trao đổi khóa elliptic curve.

Mã hóa đối xứng (symmetric encryption) được dùng để mã hóa dữ liệu sau khi đã có khóa phiên. Cách này nhanh hơn nhiều so với mã hóa bất đối xứng, phù hợp với khối lượng dữ liệu lớn. Thuật toán phổ biến gồm AES-GCM và ChaCha20-Poly1305, cả hai đều cung cấp đồng thời mã hóa và xác thực.

Hàm băm mật mã (cryptographic hash) và mã xác thực thông điệp (message authentication code) được dùng để kiểm tra tính toàn vẹn và tạo chữ ký. Thuật toán gồm SHA-256 và HMAC.

Quá trình bắt tay TLS 1.3 diễn ra trong một vòng khứ hồi. Máy khách gửi lời chào kèm các tham số mật mã được hỗ trợ và chia sẻ khóa tạm thời. Máy chủ chọn tham số, gửi chứng chỉ, chữ ký và chia sẻ khóa của mình. Hai bên tính khóa phiên từ các chia sẻ khóa và bắt đầu truyền dữ liệu mã hóa.

Một đặc điểm quan trọng của TLS 1.3 là tính bí mật chuyển tiếp (forward secrecy): khóa phiên được tạo từ các khóa tạm thời, nên ngay cả khi khóa riêng dài hạn của máy chủ bị lộ sau này, dữ liệu đã ghi lại trước đó vẫn không giải mã được.

## 2.7. WebSocket

WebSocket là giao thức tầng ứng dụng được định nghĩa trong RFC 6455, cung cấp kết nối song công toàn phần (full-duplex) giữa máy khách và máy chủ trên một kết nối TCP duy nhất.

### 2.7.1. WebSocket là gì

WebSocket tạo ra một kênh hai chiều trong đó cả hai bên có thể gửi thông điệp bất cứ lúc nào mà không cần bên kia yêu cầu trước. Kênh này bắt đầu bằng một yêu cầu HTTP nâng cấp giao thức, sau đó chuyển sang giao thức WebSocket với định dạng khung riêng.

Giao thức này ra đời để giải quyết hạn chế căn bản của HTTP: máy chủ không thể chủ động gửi dữ liệu. Trước WebSocket, các ứng dụng cần cập nhật từ máy chủ phải dùng kỹ thuật thăm dò (polling), trong đó máy khách hỏi lại định kỳ, hoặc thăm dò dài (long polling), trong đó máy chủ giữ yêu cầu mở cho đến khi có dữ liệu. Cả hai đều lãng phí tài nguyên và làm tăng độ trễ.

### 2.7.2. Mục đích sử dụng

WebSocket phù hợp với các ứng dụng cần trao đổi dữ liệu hai chiều với độ trễ thấp và tần suất cao. Ứng dụng trò chuyện cần máy chủ đẩy tin nhắn mới ngay khi có. Trò chơi trực tuyến cần trao đổi trạng thái liên tục với độ trễ thấp. Bảng điều khiển theo dõi cần cập nhật số liệu liên tục. Ứng dụng cộng tác như soạn thảo văn bản chung cần đồng bộ thay đổi giữa nhiều người dùng.

Một điểm cần cân nhắc là WebSocket duy trì kết nối lâu dài, nên máy chủ phải quản lý nhiều kết nối đồng thời và xử lý trường hợp kết nối chết mà không có thông báo. Điều này đòi hỏi kiến trúc máy chủ phù hợp, thường là mô hình hướng sự kiện.

### 2.7.3. WebSocket Handshake

Bắt tay WebSocket diễn ra qua một yêu cầu HTTP thông thường có các tiêu đề đặc biệt. Máy khách gửi yêu cầu `GET` với tiêu đề `Upgrade: websocket`, `Connection: Upgrade`, `Sec-WebSocket-Key` chứa một giá trị ngẫu nhiên dạng base64 và `Sec-WebSocket-Version: 13`.

Máy chủ kiểm tra các tiêu đề, sau đó trả về mã trạng thái `101 Switching Protocols` với tiêu đề `Upgrade: websocket`, `Connection: Upgrade` và `Sec-WebSocket-Accept` chứa giá trị được tính bằng cách nối khóa của máy khách với một chuỗi GUID cố định rồi băm bằng SHA-1 và mã hóa base64.

```mermaid
sequenceDiagram
    participant C as Client
    participant S as Server
    C->>S: GET /chat HTTP/1.1
    C->>S: Upgrade: websocket
    C->>S: Connection: Upgrade
    C->>S: Sec-WebSocket-Key: dGhlIHNhbXBsZSBub25jZQ==
    C->>S: Sec-WebSocket-Version: 13
    S->>C: HTTP/1.1 101 Switching Protocols
    S->>C: Upgrade: websocket
    S->>C: Connection: Upgrade
    S->>C: Sec-WebSocket-Accept: s3pPLMBiTxaQ9kYGzzhZRbK+xOo=
    Note over C,S: Chuyển sang giao thức WebSocket
    C->>S: Khung dữ liệu
    S->>C: Khung dữ liệu
```

Giá trị `Sec-WebSocket-Key` và `Sec-WebSocket-Accept` không phải là cơ chế xác thực mà chỉ là cách xác nhận rằng máy chủ thực sự hiểu giao thức WebSocket và không phải một proxy hoặc máy chủ HTTP thông thường vô tình chấp nhận yêu cầu. Việc tính toán dựa trên giá trị ngẫu nhiên ngăn bộ nhớ đệm trả về phản hồi sai.

### 2.7.4. HTTP Upgrade

Cơ chế nâng cấp giao thức (protocol upgrade) là một phần của HTTP/1.1, được mô tả trong RFC 9110, cho phép máy khách yêu cầu chuyển từ HTTP sang giao thức khác trên cùng kết nối.

Cơ chế này cần thiết vì nó cho phép giao thức mới triển khai mà không cần cổng mới và không cần thay đổi hạ tầng. WebSocket dùng cổng 80 và 443 giống HTTP, nên đi qua được tường lửa và proxy vốn được cấu hình cho HTTP.

Một chi tiết thực tế là một số proxy trung gian không xử lý đúng việc nâng cấp giao thức, đặc biệt khi proxy cố gắng đọc và sửa thông điệp. Điều này khiến WebSocket đôi khi không hoạt động qua hạ tầng phức tạp. Việc dùng WebSocket qua TLS, ký hiệu `wss://`, thường giúp ích vì lưu lượng trở nên khó phân tích hơn với proxy.

### 2.7.5. Full-duplex Communication

Song công toàn phần nghĩa là cả hai bên có thể gửi dữ liệu đồng thời và độc lập. Điều này khác với chế độ bán song công (half-duplex), trong đó tại một thời điểm chỉ một bên được gửi.

WebSocket đạt được song công nhờ chạy trên TCP, vốn đã hỗ trợ hai chiều độc lập. Sau khi bắt tay, không còn khái niệm yêu cầu và phản hồi; mỗi bên gửi khung bất cứ lúc nào.

Điều này khác biệt với HTTP/2, nơi máy chủ có thể gửi đẩy phía máy chủ (server push) nhưng mô hình vẫn là các cặp yêu cầu – phản hồi trên các luồng, và phía máy chủ không thể khởi tạo một luồng mới mà máy khách không yêu cầu. WebSocket thực sự đối xứng về khả năng gửi.

### 2.7.6. WebSocket Frame

Dữ liệu WebSocket được truyền trong các khung (frame), mỗi khung có tiêu đề tối thiểu 2 byte. Tiêu đề chứa các trường: cờ kết thúc (FIN) cho biết đây là khung cuối của thông điệp, mã opcode xác định loại dữ liệu, cờ mặt nạ, độ dài tải tin và khóa mặt nạ nếu có.

Các opcode chính gồm `0x0` cho khung tiếp nối, `0x1` cho văn bản, `0x2` cho dữ liệu nhị phân, `0x8` cho đóng kết nối, `0x9` cho ping và `0xA` cho pong.

Một điểm kỹ thuật đáng chú ý là khung do máy khách gửi phải được mặt nạ (masked). Cơ chế này được thêm vào để ngăn các tấn công trong đó kẻ tấn công điều khiển dữ liệu được gửi qua một proxy nhằm khai thác lỗ hổng của proxy bằng cách tạo ra các gói tin trông như giao thức khác. Khung do máy chủ gửi không cần mặt nạ.

Độ dài tải tin có ba cách mã hóa: 7 bit cho giá trị dưới 126, 7 bit với giá trị đặc biệt 126 kèm 16 bit tiếp theo cho giá trị dưới 65536, và 7 bit với giá trị đặc biệt 127 kèm 64 bit tiếp theo cho giá trị lớn hơn. Cách mã hóa thay đổi độ dài này giúp tiết kiệm không gian tiêu đề cho thông điệp nhỏ, vốn là trường hợp phổ biến.

Một thông điệp logic có thể được chia thành nhiều khung: khung đầu có opcode xác định loại dữ liệu và không bật cờ FIN, các khung tiếp theo có opcode tiếp nối, và khung cuối có cờ FIN. Cơ chế phân mảnh này cho phép bắt đầu truyền thông điệp lớn trước khi biết toàn bộ kích thước.

### 2.7.7. WebSocket Connection Lifecycle

Vòng đời kết nối WebSocket gồm ba giai đoạn. Giai đoạn thiết lập bắt đầu bằng bắt tay HTTP và kết thúc khi cả hai bên nhận được xác nhận nâng cấp. Giai đoạn trao đổi diễn ra với các khung dữ liệu hai chiều, có thể kèm ping và pong để kiểm tra kết nối còn sống. Giai đoạn kết thúc bắt đầu khi một bên gửi khung đóng chứa mã trạng thái, bên kia trả lời bằng khung đóng, sau đó kết nối TCP được đóng.

Mã trạng thái đóng nằm trong khoảng hợp lệ được quy định trong đặc tả, gồm `1000` cho đóng bình thường, `1001` cho đóng do một bên đi xa, `1002` cho lỗi giao thức, `1006` cho đóng bất thường không có khung đóng và các mã trong khoảng `3000` đến `4999` dành cho ứng dụng tự định nghĩa.

Một điểm thực tế là đóng kết nối cần được thực hiện đúng cách. Nếu một bên chỉ đóng kết nối TCP mà không gửi khung đóng, bên kia sẽ thấy mã `1006`, không có thông tin về nguyên nhân. Việc gửi khung đóng với mã trạng thái phù hợp giúp gỡ lỗi và giúp ứng dụng xử lý tình huống đúng.

Ngoài ra cần có cơ chế phát hiện kết nối chết. WebSocket có sẵn khung ping và pong, và ứng dụng thường gửi ping định kỳ để phát hiện kết nối không còn phản hồi, vì kết nối TCP có thể không báo lỗi khi một đầu mất mạng đột ngột.

### 2.7.8. So sánh WebSocket và HTTP

| Tiêu chí | HTTP | WebSocket |
|---|---|---|
| Mô hình giao tiếp | Hỏi – đáp, máy khách khởi tạo | Song công, cả hai bên chủ động |
| Kết nối | Có thể tái sử dụng nhưng mỗi yêu cầu độc lập | Một kết nối lâu dài |
| Chi phí mỗi thông điệp | Cao do tiêu đề văn bản lớn | Thấp, tiêu đề khung chỉ từ 2 byte |
| Độ trễ cập nhật từ máy chủ | Cao hơn, phải thăm dò | Thấp, máy chủ đẩy ngay |
| Trạng thái | Không trạng thái | Có trạng thái, gắn với kết nối |
| Bộ nhớ đệm | Hỗ trợ tốt | Không áp dụng |
| Yêu cầu thông điệp | Mỗi yêu cầu độc lập | Gắn với phiên kết nối |
| Trường hợp dùng | Tài nguyên, API, trang web | Trò chuyện, trò chơi, cập nhật thời gian thực |

Sự khác biệt có ý nghĩa nhất là chi phí mỗi thông điệp. HTTP/1.1 có tiêu đề văn bản hàng trăm byte, nên gửi nhiều thông điệp nhỏ rất kém hiệu quả. WebSocket có tiêu đề khung chỉ vài byte, nên phù hợp với trao đổi tần suất cao. Đổi lại, WebSocket có trạng thái và yêu cầu quản lý kết nối phức tạp hơn.

Cần lưu ý rằng WebSocket không thay thế HTTP mà bổ sung cho nó. Các ứng dụng thực tế thường dùng HTTP cho các yêu cầu thông thường và WebSocket cho kênh cập nhật thời gian thực. Với HTTP/2 và HTTP/3, khoảng cách về hiệu quả có thu hẹp nhưng mô hình hỏi – đáp vẫn không phù hợp với các trường hợp cần máy chủ chủ động gửi dữ liệu thường xuyên.

### 2.7.9. Các trường hợp sử dụng WebSocket

WebSocket phù hợp với những ứng dụng cần trao đổi hai chiều với tần suất cao và độ trễ thấp, trong đó cả hai phía đều chủ động khởi tạo thông điệp và mỗi thông điệp có kích thước nhỏ.

Ứng dụng trò chuyện là trường hợp điển hình. Người dùng gửi tin nhắn bất kỳ lúc nào, máy chủ phải chuyển tiếp ngay đến những người tham gia mà không cần họ thăm dò định kỳ. Nếu dùng HTTP, mỗi máy khách phải gửi yêu cầu liên tục để kiểm tra tin nhắn mới, tạo ra lưu lượng và độ trễ lớn hơn nhiều so với nhu cầu thực tế.

Trò chơi trực tuyến nhiều người dùng cần đồng bộ trạng thái liên tục giữa các máy khách. WebSocket cho phép máy chủ gửi cập nhật vị trí, điểm số và sự kiện trong trò chơi ngay khi chúng xảy ra, đồng thời nhận lệnh điều khiển từ máy khách trên cùng một kết nối.

Các bảng điều khiển và hệ thống giám sát cần hiển thị số liệu thay đổi theo thời gian thực. WebSocket giảm chi phí so với việc thăm dò định kỳ và cho phép đẩy thông báo ngay khi có sự kiện bất thường.

Ứng dụng cộng tác như soạn thảo văn bản đồng thời cần truyền thay đổi nhỏ giữa nhiều người dùng với độ trễ thấp. WebSocket phù hợp với mô hình này vì chi phí tiêu đề mỗi thông điệp nhỏ và kết nối được giữ lâu dài theo phiên làm việc.

WebSocket không phù hợp với các trường hợp cần bộ nhớ đệm, cần tải tài nguyên theo yêu cầu độc lập, hoặc cần hưởng lợi từ hạ tầng HTTP sẵn có như proxy, bộ nhớ đệm và công cụ cân bằng tải ở tầng ứng dụng. Với những trường hợp đó, mô hình hỏi – đáp của HTTP vẫn là lựa chọn đúng.

## 2.8. Các giao thức ứng dụng khác

### 2.8.1. DNS

DNS (domain name system) chuyển đổi tên miền thành địa chỉ IP và cung cấp các bản ghi thông tin khác về tên miền. Giao thức DNS được mô tả trong RFC 1034 và RFC 1035.

Nguyên lý cơ bản là một hệ thống phân cấp gồm máy chủ gốc, máy chủ tên miền cấp cao nhất, máy chủ có thẩm quyền cho từng tên miền, cùng các bộ phân giải và bộ nhớ đệm trung gian. Truy vấn thường dùng UDP để giảm độ trễ và chuyển sang TCP khi phản hồi lớn hoặc khi cần độ tin cậy cao hơn.

Trường hợp sử dụng là mọi hoạt động trên Internet, vì hầu như mọi kết nối đều bắt đầu bằng việc phân giải tên. Các biến thể hiện đại gồm DNS qua TLS (DoT) trong RFC 7858, DNS qua HTTPS (DoH) trong RFC 8484 và DNS qua QUIC (DoQ) trong RFC 9250, nhằm mã hóa truy vấn để tránh bị quan sát và can thiệp.

### 2.8.2. DHCP

DHCP (dynamic host configuration protocol) tự động cấp phát địa chỉ IP và các tham số cấu hình mạng khác. Giao thức được mô tả trong RFC 2131 cho IPv4 và RFC 8415 cho IPv6.

Nguyên lý cơ bản là quá trình bốn bước gồm phát hiện, đề nghị, yêu cầu và xác nhận. Máy khách chưa có địa chỉ gửi quảng bá để tìm máy chủ, máy chủ đề nghị địa chỉ, máy khách yêu cầu địa chỉ cụ thể và máy chủ xác nhận với thời gian thuê.

Trường hợp sử dụng là mọi mạng cục bộ cần cấu hình tự động cho thiết bị. Địa chỉ tĩnh vẫn được dùng cho máy chủ, router và thiết bị mạng quan trọng.

### 2.8.3. SMTP

SMTP (simple mail transfer protocol) được dùng để gửi thư điện tử giữa các máy chủ thư. Giao thức được mô tả trong RFC 5321.

Nguyên lý cơ bản là giao thức văn bản với các lệnh như `EHLO`, `MAIL FROM`, `RCPT TO` và `DATA`. Máy gửi kết nối đến máy chủ thư của miền đích trên cổng 25, 465 hoặc 587, thực hiện chuỗi lệnh và truyền nội dung thư. SMTP chỉ chịu trách nhiệm gửi thư, không chịu trách nhiệm lưu trữ hay cho người dùng đọc thư.

Trường hợp sử dụng là hệ thống thư điện tử, thông báo tự động và các quy trình gửi thư hàng loạt. Vì SMTP không có cơ chế xác thực mạnh, spam là vấn đề lớn và nhiều cơ chế bổ sung như SPF, DKIM và DMARC được dùng để xác minh nguồn gửi.

### 2.8.4. IMAP

IMAP (internet message access protocol) cho phép máy khách truy cập và quản lý thư lưu trên máy chủ. Giao thức được mô tả trong RFC 9051 cho phiên bản 4rev2.

Nguyên lý cơ bản là thư được giữ trên máy chủ, máy khách đồng bộ trạng thái hộp thư gồm thư mới, cờ đã đọc và thư mục. Điều này khác với POP3, trong đó thư thường được tải về máy khách và xóa khỏi máy chủ.

Trường hợp sử dụng là các ứng dụng thư trên nhiều thiết bị cần thấy cùng trạng thái hộp thư. IMAP thường chạy trên cổng 143 với nâng cấp TLS hoặc cổng 993 với TLS trực tiếp.

### 2.8.5. FTP

FTP (file transfer protocol) được dùng để truyền tệp giữa máy khách và máy chủ. Giao thức được mô tả trong RFC 959.

Nguyên lý cơ bản là dùng hai kết nối riêng biệt: kết nối điều khiển cho các lệnh và kết nối dữ liệu cho nội dung tệp. Chế độ chủ động (active) để máy chủ mở kết nối dữ liệu đến máy khách, còn chế độ thụ động (passive) để máy khách mở kết nối dữ liệu đến máy chủ. Chế độ thụ động được ưa dùng vì dễ đi qua tường lửa và biên dịch địa chỉ hơn.

Trường hợp sử dụng đã giảm nhiều vì FTP truyền thông tin đăng nhập và dữ liệu dạng rõ. Các giao thức thay thế gồm SFTP trên SSH, FTPS trên TLS và các API dựa trên HTTP.

### 2.8.6. SSH

SSH (secure shell) cung cấp kênh truy cập từ xa an toàn và các kênh mã hóa cho nhiều mục đích khác. Giao thức được mô tả trong RFC 4251 đến RFC 4254.

Nguyên lý cơ bản là thiết lập kết nối TCP, thực hiện trao đổi khóa và xác thực, sau đó mở các kênh logic bên trong kết nối đã mã hóa. Xác thực có thể dùng mật khẩu hoặc khóa công khai. SSH hỗ trợ chuyển tiếp cổng để tạo đường hầm cho giao thức khác.

Trường hợp sử dụng gồm quản trị máy chủ, truyền tệp qua SFTP hoặc SCP, tạo đường hầm cho các kết nối khác và thực thi lệnh từ xa.

### 2.8.7. MQTT

MQTT (message queuing telemetry transport) là giao thức nhắn tin nhẹ theo mô hình xuất bản – đăng ký. Giao thức được chuẩn hóa trong OASIS MQTT và có phiên bản 3.1.1 cùng 5.0.

Nguyên lý cơ bản là máy khách kết nối đến một máy chủ trung gian gọi là broker, đăng ký các chủ đề (topic) quan tâm và nhận thông điệp được xuất bản lên các chủ đề đó. MQTT có ba mức chất lượng dịch vụ: mức 0 gửi tối đa một lần, mức 1 gửi ít nhất một lần và mức 2 gửi đúng một lần.

Trường hợp sử dụng là các thiết bị IoT có tài nguyên hạn chế và kết nối không ổn định. Giao thức có tiêu đề tối thiểu nhỏ và hỗ trợ cơ chế thư chết cho kết nối cuối cùng.

### 2.8.8. NTP

NTP (network time protocol) đồng bộ đồng hồ của các máy tính qua mạng. Giao thức được mô tả trong RFC 5905.

Nguyên lý cơ bản là trao đổi gói tin chứa dấu thời gian và tính toán độ lệch giữa đồng hồ địa phương và đồng hồ tham chiếu, đồng thời ước lượng sai số và độ trễ đường truyền. NTP sử dụng cấu trúc phân cấp gọi là stratum, trong đó stratum 0 là nguồn tham chiếu chính xác cao và mỗi cấp tiếp theo có độ chính xác giảm dần.

Trường hợp sử dụng là mọi hệ thống cần dấu thời gian nhất quán, gồm nhật ký, giao dịch tài chính, chứng chỉ số và hệ thống phân tán. Lệch đồng hồ có thể gây lỗi khó chẩn đoán, chẳng hạn chứng chỉ bị coi là hết hạn hoặc bản ghi nhật ký sai thứ tự.

# PART III: Socket Programming

Phần này trình bày lý thuyết tổng quan về socket và giới thiệu các API phổ biến. Mục đích là hiểu socket là gì và vòng đời của nó, không phải viết một ứng dụng mạng hoàn chỉnh.

## 3.1. Socket là gì

Socket là một điểm cuối (endpoint) của giao tiếp giữa hai tiến trình, được hệ điều hành biểu diễn như một đối tượng mà tiến trình có thể đọc và ghi. Về bản chất, socket là sự kết hợp của ba yếu tố: một giao thức tầng giao vận, một cặp địa chỉ và cổng, và một tập trạng thái cùng bộ đệm do hệ điều hành quản lý.

Socket cần thiết vì tiến trình không được phép truy cập trực tiếp vào phần cứng mạng. Hệ điều hành đóng vai trò trung gian, quản lý card mạng, bộ đệm, trạng thái kết nối và cung cấp giao diện ổn định cho ứng dụng. Nhờ đó nhiều tiến trình có thể dùng chung một giao diện mạng mà không can thiệp lẫn nhau.

Một điểm quan trọng là socket không phải là kết nối. Với TCP, một socket là một điểm cuối, và một kết nối là cặp hai socket. Với UDP, một socket có thể nhận dữ liệu từ nhiều địa chỉ nguồn khác nhau nên không có khái niệm kết nối theo nghĩa TCP.

## 3.2. Socket API

API socket là tập hợp hàm hệ điều hành cung cấp để tạo, cấu hình, sử dụng và hủy socket. API này xuất phát từ giao diện Berkeley socket của hệ điều hành Unix và được POSIX chuẩn hóa, sau đó được Windows kế thừa với tên Winsock cùng một số khác biệt.

| API | Chức năng |
|---|---|
| `socket()` | Tạo socket |
| `bind()` | Gắn socket với địa chỉ và port |
| `listen()` | Đưa TCP socket vào trạng thái chờ kết nối |
| `accept()` | Chấp nhận kết nối đến |
| `connect()` | Yêu cầu thiết lập kết nối |
| `send()` | Gửi dữ liệu |
| `recv()` | Nhận dữ liệu |
| `sendto()` | Gửi UDP datagram |
| `recvfrom()` | Nhận UDP datagram |
| `shutdown()` | Đóng một hoặc cả hai chiều giao tiếp |
| `close()` | Đóng socket trên POSIX |

Sự khác biệt giữa POSIX và Windows cần được lưu ý khi viết code. Trên Windows, Winsock cần được khởi tạo bằng `WSAStartup()` trước khi dùng bất kỳ hàm socket nào và giải phóng bằng `WSACleanup()`. Hàm đóng socket trên Windows là `closesocket()` thay vì `close()`. Mã lỗi được trả về qua `WSAGetLastError()` thay vì `errno`. Kiểu dữ liệu độ dài có tên khác nhau, và một số hằng số có tên khác nhau nhưng giá trị tương đương.

## 3.3. TCP Socket và UDP Socket

TCP socket cung cấp dòng byte tin cậy có thứ tự. Mỗi TCP socket gắn với một kết nối cụ thể sau khi thiết lập, và ứng dụng đọc ghi dữ liệu như đọc ghi tệp.

UDP socket cung cấp datagram độc lập. Mỗi lần gửi tạo ra một datagram riêng, và mỗi lần nhận trả về một datagram trọn vẹn hoặc không trả về gì. Ứng dụng phải dùng hàm gửi nhận có địa chỉ đích và nguồn, trừ khi socket đã được kết nối với một địa chỉ cố định.

Cần phân biệt rõ hai loại socket này vì hành vi của chúng khác nhau ở những điểm quan trọng. Gọi hàm gửi trên TCP có thể gửi một phần dữ liệu và trả về số byte đã gửi; trên UDP, hoặc toàn bộ datagram được gửi hoặc lỗi. Gọi hàm nhận trên TCP có thể trả về ít hơn yêu cầu; trên UDP, hoặc toàn bộ datagram hoặc lỗi. Đóng socket TCP kích hoạt quy trình kết thúc kết nối; đóng socket UDP chỉ giải phóng tài nguyên cục bộ.

## 3.4. Client Socket và Server Socket

Socket phía máy khách là socket chủ động, được tạo ra và kết nối đến một địa chỉ cụ thể. Socket phía máy chủ là socket thụ động, được tạo ra, gắn với địa chỉ và cổng, đưa vào trạng thái chờ và chấp nhận các kết nối đến.

Sự khác biệt quan trọng là socket lắng nghe không phải socket phục vụ kết nối. Khi máy chủ gọi hàm chấp nhận kết nối, hệ điều hành tạo ra một socket mới cho kết nối đó, còn socket lắng nghe tiếp tục chờ các kết nối khác. Đây là điểm nhiều người mới học hay nhầm: một máy chủ dùng một socket để chờ và nhiều socket để phục vụ.

## 3.5. Socket Address

Địa chỉ socket là cấu trúc chứa họ địa chỉ, địa chỉ IP và số hiệu cổng. Trên POSIX, cấu trúc chung là `struct sockaddr`, với các biến thể `struct sockaddr_in` cho IPv4 và `struct sockaddr_in6` cho IPv6. Hàm socket nhận con trỏ đến cấu trúc chung, nên code thường ép kiểu từ cấu trúc cụ thể.

Một điểm cần chú ý là địa chỉ IP trong cấu trúc được lưu dưới dạng số nguyên theo thứ tự byte mạng (network byte order), tức thứ tự byte lớn trước. Hàm chuyển đổi giữa thứ tự của máy và thứ tự mạng gồm `htonl()`, `htons()`, `ntohl()` và `ntohs()`. Việc không dùng các hàm này là nguyên nhân phổ biến của lỗi khi chạy trên kiến trúc khác nhau.

## 3.6. Socket Lifecycle

```mermaid
flowchart LR
    subgraph Server
        S1["socket()"] --> S2["bind()"]
        S2 --> S3["listen()"]
        S3 --> S4["accept()"]
        S4 --> S5["recv() / send()"]
        S5 --> S6["close()"]
    end
    subgraph Client
        C1["socket()"] --> C2["connect()"]
        C2 --> C3["send() / recv()"]
        C3 --> C4["close()"]
    end
    C2 -.-> S4
```

Máy chủ tạo socket, gắn với địa chỉ và cổng, đưa vào trạng thái chờ, rồi lặp lại việc chấp nhận kết nối và phục vụ. Máy khách tạo socket, kết nối đến máy chủ, trao đổi dữ liệu và đóng.

## 3.7. Blocking Socket và Non-blocking Socket

Socket chặn (blocking socket) là socket mặc định, trong đó các cuộc gọi nhận và gửi sẽ chặn tiến trình cho đến khi hoàn tất. Gọi hàm nhận trên socket chặn sẽ ngủ cho đến khi có dữ liệu hoặc kết nối đóng. Gọi hàm chấp nhận sẽ ngủ cho đến khi có kết nối mới.

Socket không chặn (non-blocking socket) trả về ngay lập tức. Nếu không có dữ liệu, hàm nhận trả về lỗi với mã cho biết tạm thời không có dữ liệu thay vì chặn. Cách này cho phép một luồng xử lý nhiều socket bằng cách kiểm tra lần lượt.

Việc chọn chế độ chặn hay không chặn ảnh hưởng đến toàn bộ kiến trúc chương trình. Chế độ chặn dễ lập trình nhưng buộc phải dùng nhiều luồng hoặc nhiều tiến trình để phục vụ nhiều kết nối. Chế độ không chặn cho phép một luồng phục vụ nhiều kết nối nhưng đòi hỏi ứng dụng tự quản lý trạng thái và thường cần kết hợp với cơ chế chờ nhiều socket cùng lúc.

## 3.8. Blocking I/O và Non-blocking I/O

I/O chặn (blocking I/O) là mô hình trong đó tiến trình bị treo trong suốt thời gian chờ dữ liệu. Trong khoảng thời gian đó, tiến trình không làm được việc gì khác.

I/O không chặn (non-blocking I/O) là mô hình trong đó tiến trình kiểm tra trạng thái và tiếp tục làm việc khác nếu chưa có dữ liệu. Cách này đòi hỏi ứng dụng phải thăm dò liên tục, gây lãng phí CPU nếu thăm dò quá thường xuyên và gây độ trễ nếu thăm dò quá thưa.

Hai mô hình này là cơ sở cho các mô hình I/O phức tạp hơn được trình bày trong Phần IV, gồm I/O đa kênh và I/O bất đồng bộ.

## 3.9. Send và Receive

Hàm gửi (send) đưa dữ liệu từ bộ đệm của ứng dụng vào bộ đệm gửi của socket và trả về số byte đã được chấp nhận. Hàm nhận (recv) lấy dữ liệu từ bộ đệm nhận của socket và trả về số byte đã đọc.

Một điểm quan trọng là hàm gửi thành công không có nghĩa dữ liệu đã đến đích. Nó chỉ có nghĩa dữ liệu đã được sao chép vào bộ đệm của hệ điều hành. Việc truyền thực sự diễn ra sau đó, và trên TCP, dữ liệu có thể bị mất và được truyền lại mà ứng dụng không biết.

Một điểm khác là hàm nhận trả về số byte đã đọc, có thể nhỏ hơn kích thước bộ đệm ứng dụng cung cấp. Giá trị 0 chỉ ra rằng phía kia đã đóng kết nối, không phải rằng không có dữ liệu.

## 3.10. Partial Send và Partial Receive

Gửi một phần (partial send) xảy ra khi hàm gửi chỉ chấp nhận một phần dữ liệu, thường vì bộ đệm gửi đã đầy. Hàm trả về số byte thực sự được chấp nhận, và ứng dụng phải gọi lại với phần còn lại.

Nhận một phần (partial receive) xảy ra khi hàm nhận đọc ít hơn số byte yêu cầu, thường vì bộ đệm nhận hiện có ít dữ liệu hơn. Hàm trả về số byte thực sự đọc được.

Cả hai hiện tượng đều bình thường trên TCP và là hệ quả trực tiếp của việc TCP là dòng byte không có ranh giới thông điệp. Code không xử lý hai trường hợp này là nguyên nhân phổ biến của lỗi trong đó dữ liệu bị mất hoặc thông điệp bị cắt.

Đoạn code dưới đây minh họa vòng lặp gửi đầy đủ trên POSIX. Đoạn code chưa xử lý tín hiệu ngắt, chưa xử lý trường hợp socket ở chế độ không chặn và chưa xử lý lỗi theo từng mã cụ thể.

```cpp
/* POSIX. Minh họa gửi đủ số byte, xử lý partial send. */
#include <sys/socket.h>
#include <cerrno>
#include <cstddef>

static bool sendAll(int sockFd, const void *data, std::size_t len)
{
    const char *p = static_cast<const char *>(data);

    while (len > 0)
    {
        // send() có thể chỉ gửi được một phần dữ liệu.
        ssize_t n = ::send(sockFd, p, len, 0);
        if (n < 0)
        {
            // EINTR: bị ngắt bởi tín hiệu, thử lại.
            if (errno == EINTR)
                continue;
            return false;
        }
        // Tiến con trỏ và giảm số byte còn lại.
        p += n;
        len -= static_cast<std::size_t>(n);
    }
    return true;
}
```

Đoạn code sau minh họa nhận cho đến khi đủ số byte mong đợi. Nó chưa xử lý trường hợp phía kia đóng kết nối giữa chừng theo cách phân biệt với hết dữ liệu, và chưa có thời gian chờ.

```cpp
/* POSIX. Minh họa nhận đủ số byte, xử lý partial receive. */
static ssize_t recvAll(int sockFd, void *buf, std::size_t len)
{
    char *p = static_cast<char *>(buf);
    std::size_t received = 0;

    while (received < len)
    {
        ssize_t n = ::recv(sockFd, p + received, len - received, 0);
        if (n < 0)
        {
            if (errno == EINTR)
                continue;
            return -1;
        }
        // n == 0 nghĩa là phía kia đã đóng kết nối.
        if (n == 0)
            return static_cast<ssize_t>(received);
        received += static_cast<std::size_t>(n);
    }
    return static_cast<ssize_t>(received);
}
```

Đoạn code dưới đây minh họa thứ tự gọi hàm ở phía máy chủ TCP trên POSIX. Đoạn code lược bỏ kiểm tra lỗi, không có vòng lặp phục vụ nhiều kết nối và không xử lý việc đọc dữ liệu.

```cpp
/* POSIX. Chỉ minh họa thứ tự API của TCP server. */
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int serveOnce(unsigned short port)
{
    // 1. Tạo socket TCP.
    int listenFd = ::socket(AF_INET, SOCK_STREAM, 0);
    if (listenFd < 0)
        return -1;

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY); // Mọi giao diện
    addr.sin_port = htons(port);              // Cổng theo thứ tự mạng

    // 2. Gắn socket với địa chỉ và cổng.
    if (::bind(listenFd, reinterpret_cast<sockaddr *>(&addr), sizeof(addr)) < 0)
    {
        ::close(listenFd);
        return -1;
    }

    // 3. Chuyển sang trạng thái chờ kết nối.
    if (::listen(listenFd, SOMAXCONN) < 0)
    {
        ::close(listenFd);
        return -1;
    }

    // 4. Chấp nhận một kết nối, tạo socket mới cho kết nối đó.
    sockaddr_in peer{};
    socklen_t peerLen = sizeof(peer);
    int connFd = ::accept(listenFd, reinterpret_cast<sockaddr *>(&peer), &peerLen);
    if (connFd < 0)
    {
        ::close(listenFd);
        return -1;
    }

    // 5. Ở đây sẽ dùng recv()/send() trên connFd.

    ::close(connFd);
    ::close(listenFd);
    return 0;
}
```

Phía máy khách tương ứng chỉ cần tạo socket và gọi hàm kết nối. Trên Windows, code cần thêm `WSAStartup()`, dùng `closesocket()` và kiểm tra lỗi bằng `WSAGetLastError()`.

## 3.11. Socket Buffer

Bộ đệm socket là vùng nhớ trong nhân hệ điều hành dùng để chứa dữ liệu chờ gửi hoặc chờ ứng dụng đọc. Mỗi socket có bộ đệm gửi và bộ đệm nhận riêng, với kích thước có thể cấu hình bằng tùy chọn socket.

Bộ đệm cần thiết vì tốc độ của ứng dụng và tốc độ của mạng không đồng bộ. Khi ứng dụng gửi nhanh hơn mạng có thể truyền, dữ liệu dồn vào bộ đệm gửi. Khi dữ liệu đến nhanh hơn ứng dụng đọc, dữ liệu dồn vào bộ đệm nhận.

Kích thước bộ đệm ảnh hưởng trực tiếp đến hiệu năng. Bộ đệm nhỏ giới hạn thông lượng trên đường truyền có tích băng thông – độ trễ lớn. Bộ đệm lớn tăng thông lượng nhưng tốn bộ nhớ, và khi có nhiều kết nối đồng thời, tổng bộ nhớ có thể rất lớn.

## 3.12. Socket Options

Tùy chọn socket là các tham số điều chỉnh hành vi của socket, được đặt bằng hàm `setsockopt()` và đọc bằng `getsockopt()`. Các tùy chọn được nhóm theo mức giao thức.

Nhóm tùy chọn mức socket gồm tái sử dụng địa chỉ, cho phép nhiều socket cùng gắn một địa chỉ trong một số trường hợp, và giữ kết nối sau khi socket đóng. Nhóm tùy chọn mức TCP gồm bật tắt thuật toán Nagle, cấu hình keep-alive và đặt thời gian chờ. Nhóm tùy chọn mức IP gồm đặt thời gian sống và các cờ phân mảnh.

Một số tùy chọn quan trọng cần biết. Tùy chọn tái sử dụng địa chỉ cho phép máy chủ khởi động lại nhanh mà không gặp lỗi địa chỉ đang được dùng, hữu ích khi phải chờ hết trạng thái TIME_WAIT. Tùy chọn tắt thuật toán Nagle giảm độ trễ cho các ứng dụng gửi thông điệp nhỏ liên tục, đổi lại làm tăng số gói tin. Tùy chọn keep-alive bật cơ chế thăm dò để phát hiện kết nối chết.

## 3.13. Connection Management

Quản lý kết nối là tập hợp các quyết định về việc khi nào mở, khi nào giữ và khi nào đóng kết nối. Các quyết định này ảnh hưởng lớn đến hiệu năng và độ ổn định của ứng dụng.

Với TCP, mỗi kết nối tốn một vòng khứ hồi để thiết lập và chiếm tài nguyên ở cả hai đầu. Khi ứng dụng thực hiện nhiều yêu cầu ngắn, việc mở kết nối mới cho mỗi yêu cầu làm chi phí thiết lập chiếm phần lớn thời gian. Việc tái sử dụng kết nối giảm chi phí này, và đây là lý do các thư viện HTTP client thường duy trì một nhóm kết nối.

Ngược lại, giữ kết nối quá lâu cũng có chi phí. Kết nối nhàn rỗi vẫn chiếm tài nguyên và có thể bị thiết bị trung gian cắt mà hai đầu không biết. Cần có cơ chế phát hiện kết nối chết và thời gian chờ hợp lý.

## 3.14. Graceful Shutdown

Đóng kết nối một cách êm ái (graceful shutdown) là quy trình đóng kết nối sao cho dữ liệu đã gửi không bị mất và cả hai bên biết kết nối đã kết thúc.

Các bước cần thiết gồm ngừng gửi dữ liệu mới, gửi hết dữ liệu còn trong bộ đệm, đóng chiều gửi bằng hàm đóng một chiều, chờ phía kia đóng chiều của mình, đọc hết dữ liệu còn lại cho đến khi hàm nhận trả về 0, rồi đóng socket hoàn toàn.

Đóng đột ngột có thể gây ra vấn đề. Nếu ứng dụng đóng socket ngay sau khi gửi, dữ liệu còn trong bộ đệm có thể bị hủy trên một số hệ điều hành. Nếu ứng dụng đóng khi phía kia vẫn đang gửi, phía kia có thể nhận lỗi và mất dữ liệu. Ngoài ra, việc đóng socket có dữ liệu chưa đọc có thể gửi đoạn RST, khiến phía kia thấy lỗi thay vì kết thúc bình thường.

# PART IV: Concurrent and Asynchronous Network Programming

Phần này giới thiệu lý thuyết và so sánh các kỹ thuật xử lý đồng thời trong lập trình mạng. Nội dung tập trung vào nguyên lý, không đi vào cài đặt chi tiết.

## 4.1. Concurrent Network Programming

### 4.1.1. Concurrency và Parallelism

Đồng thời (concurrency) là khả năng hệ thống xử lý nhiều công việc trong cùng một khoảng thời gian, trong đó các công việc có thể xen kẽ nhau trên cùng một luồng xử lý. Song song (parallelism) là khả năng thực hiện nhiều công việc tại cùng một thời điểm trên nhiều đơn vị xử lý.

Sự phân biệt này cần thiết vì hai khái niệm giải quyết hai vấn đề khác nhau. Đồng thời giải quyết vấn đề chờ đợi: khi một kết nối chờ dữ liệu, hệ thống có thể xử lý kết nối khác. Song song giải quyết vấn đề năng lực tính toán: khi công việc cần nhiều CPU, nhiều lõi có thể chia việc.

Trong lập trình mạng, đồng thời quan trọng hơn song song trong phần lớn trường hợp, vì phần lớn thời gian của một kết nối là chờ I/O chứ không phải tính toán. Một luồng duy nhất có thể phục vụ hàng nghìn kết nối nếu không bao giờ bị chặn trong lúc chờ.

### 4.1.2. Multi-threading

Đa luồng (multi-threading) là kỹ thuật dùng nhiều luồng trong cùng một tiến trình, mỗi luồng có ngăn xếp riêng nhưng chia sẻ không gian bộ nhớ.

Kỹ thuật này cần thiết vì các hàm I/O chặn chiếm toàn bộ luồng gọi chúng. Nếu muốn phục vụ nhiều kết nối, mỗi kết nối có thể được giao cho một luồng riêng, và khi luồng đó bị chặn, các luồng khác vẫn tiếp tục.

Ưu điểm của đa luồng là mô hình lập trình tự nhiên và tận dụng được nhiều lõi CPU khi có tính toán. Nhược điểm là chi phí bộ nhớ cho mỗi luồng, chi phí chuyển ngữ cảnh và sự phức tạp của việc đồng bộ khi nhiều luồng truy cập dữ liệu chung.

### 4.1.3. Multi-processing

Đa tiến trình (multi-processing) là kỹ thuật dùng nhiều tiến trình, mỗi tiến trình có không gian bộ nhớ riêng.

Cách này tránh được vấn đề đồng bộ phức tạp vì các tiến trình không chia sẻ bộ nhớ mặc định. Nó cũng cô lập lỗi tốt hơn: một tiến trình bị lỗi không làm hỏng các tiến trình khác. Đổi lại, chi phí tạo tiến trình cao hơn tạo luồng, giao tiếp giữa các tiến trình cần cơ chế riêng và dữ liệu phải được sao chép hoặc chia sẻ qua cơ chế đặc biệt.

Kỹ thuật này phù hợp khi các công việc cần cô lập mạnh hoặc khi dùng mô hình tiền phân nhánh trong đó nhiều tiến trình cùng chờ trên một socket.

### 4.1.4. Thread per Connection

Mô hình một luồng cho mỗi kết nối (thread per connection) tạo một luồng mới khi có kết nối mới và đóng luồng khi kết nối kết thúc. Mỗi luồng chạy code phục vụ tuần tự theo kiểu chặn, nên code dễ viết và dễ đọc.

Mô hình này đơn giản nhưng có giới hạn rõ ràng về khả năng mở rộng. Mỗi luồng tốn một ngăn xếp, thường vài trăm kilobyte đến vài megabyte bộ nhớ ảo. Với hàng chục nghìn kết nối đồng thời, chi phí bộ nhớ và chi phí chuyển ngữ cảnh trở nên lớn. Ngoài ra, nếu số kết nối tăng đột ngột, hệ thống có thể cạn tài nguyên.

Mô hình này phù hợp với các ứng dụng có số kết nối vừa phải và công việc mỗi kết nối có tính toán đáng kể.

### 4.1.5. Thread Pool

Mô hình bể luồng (thread pool) tạo sẵn một số luồng cố định và phân công công việc cho chúng qua một hàng đợi. Khi có kết nối mới hoặc yêu cầu mới, công việc được đưa vào hàng đợi và một luồng rảnh lấy ra xử lý.

Mô hình này khắc phục hai vấn đề của thread per connection: chi phí tạo luồng và giới hạn số luồng. Số luồng được giới hạn trước nên bộ nhớ được kiểm soát, và việc tái sử dụng luồng tránh chi phí tạo hủy liên tục.

Một vấn đề cần xử lý là kích thước bể luồng. Bể quá nhỏ làm hàng đợi dài và tăng độ trễ. Bể quá lớn gây lãng phí bộ nhớ và tranh chấp. Ngoài ra, nếu công việc trong một luồng bị chặn lâu, luồng đó không phục vụ được công việc khác, nên mô hình này không phù hợp với các tác vụ chờ I/O dài.

### 4.1.6. Producer-Consumer

Mô hình sản xuất – tiêu thụ (producer-consumer) chia hệ thống thành hai loại thành phần: bên sản xuất tạo ra công việc hoặc dữ liệu, bên tiêu thụ xử lý chúng. Giữa hai bên là một hàng đợi có giới hạn.

Mô hình này cần thiết vì tốc độ sản xuất và tốc độ tiêu thụ thường không khớp. Hàng đợi đóng vai trò bộ đệm, cho phép hai bên hoạt động độc lập trong giới hạn. Khi hàng đợi đầy, bên sản xuất phải chờ; khi hàng đợi rỗng, bên tiêu thụ phải chờ.

Việc đặt giới hạn cho hàng đợi là quyết định thiết kế quan trọng. Hàng đợi không giới hạn có thể dẫn đến cạn bộ nhớ khi bên tiêu thụ chậm hơn nhiều so với bên sản xuất. Hàng đợi có giới hạn tạo ra áp lực ngược (backpressure), buộc bên sản xuất giảm tốc độ.

### 4.1.7. Race Condition

Điều kiện tranh chấp (race condition) là tình huống mà kết quả của chương trình phụ thuộc vào thứ tự không xác định của các thao tác trên nhiều luồng. Điều kiện này xảy ra khi nhiều luồng truy cập dữ liệu chung mà không có đồng bộ.

Một ví dụ điển hình là hai luồng cùng tăng một biến đếm. Thao tác tăng không phải nguyên tử: nó gồm đọc giá trị, cộng một và ghi lại. Nếu hai luồng xen kẽ ở giữa các bước, một lần tăng có thể bị mất.

Race condition nguy hiểm vì nó không biểu hiện ổn định. Chương trình có thể chạy đúng hàng triệu lần rồi sai một lần, khiến việc gỡ lỗi rất khó. Ngoài ra, lỗi loại này thường phụ thuộc vào thời điểm và tải hệ thống, nên khó tái hiện trong môi trường phát triển.

### 4.1.8. Synchronization

Đồng bộ (synchronization) là tập hợp cơ chế bảo đảm các luồng truy cập dữ liệu chung một cách an toàn và phối hợp thứ tự thực hiện.

Các cơ chế chính gồm khóa loại trừ tương hỗ (mutex) bảo đảm tại một thời điểm chỉ một luồng vào vùng tới hạn, biến điều kiện (condition variable) cho phép luồng chờ một sự kiện, semaphore giới hạn số luồng được truy cập đồng thời, và các cấu trúc dữ liệu nguyên tử cho các thao tác đơn giản không cần khóa.

Việc đồng bộ có chi phí và có rủi ro riêng. Khóa quá thô làm giảm khả năng song song, khóa quá mịn làm tăng độ phức tạp và nguy cơ bế tắc. Bế tắc (deadlock) xảy ra khi hai luồng chờ nhau giữ khóa mà luồng kia cần, và không bao giờ tiến được. Cách phòng tránh gồm đặt thứ tự cố định khi lấy nhiều khóa, dùng khóa có thời gian chờ và giảm thời gian giữ khóa.

## 4.2. I/O Models

### 4.2.1. Blocking I/O

I/O chặn là mô hình trong đó tiến trình bị treo cho đến khi thao tác hoàn tất. Mô hình này đơn giản nhất và là mặc định của hầu hết API.

Chi phí của mô hình này là mỗi kết nối cần một luồng hoặc tiến trình riêng khi chờ. Ưu điểm là code dễ viết: ứng dụng chỉ cần đọc tuần tự và hệ điều hành lo phần chờ.

### 4.2.2. Non-blocking I/O

I/O không chặn là mô hình trong đó thao tác trả về ngay lập tức, cho biết đã hoàn tất hoặc chưa có dữ liệu. Ứng dụng phải thăm dò lại.

Mô hình này cho phép một luồng kiểm tra nhiều socket, nhưng việc thăm dò liên tục gây lãng phí CPU. Trong thực tế, mô hình này thường được kết hợp với I/O đa kênh thay vì dùng riêng.

### 4.2.3. I/O Multiplexing

I/O đa kênh (I/O multiplexing) là mô hình trong đó một lời gọi hệ thống chờ nhiều socket cùng lúc và trả về danh sách các socket đã sẵn sàng.

Mô hình này giải quyết vấn đề của non-blocking I/O: thay vì thăm dò liên tục, ứng dụng chờ một cách hiệu quả cho đến khi có ít nhất một socket sẵn sàng. Đây là nền tảng của hầu hết máy chủ hiệu năng cao hiện nay.

### 4.2.4. Signal-driven I/O

I/O điều khiển bằng tín hiệu là mô hình trong đó ứng dụng đăng ký nhận tín hiệu khi socket sẵn sàng, rồi tiếp tục làm việc khác. Khi có dữ liệu, hệ điều hành gửi tín hiệu và ứng dụng xử lý trong hàm xử lý tín hiệu.

Mô hình này ít được dùng trong thực tế vì viết code xử lý tín hiệu an toàn rất khó, và số tín hiệu có hạn. Nó chủ yếu có ý nghĩa lịch sử và giúp hiểu sự tiến hóa của các mô hình I/O.

### 4.2.5. Asynchronous I/O

I/O bất đồng bộ là mô hình trong đó ứng dụng khởi tạo thao tác và được thông báo khi thao tác đã hoàn tất hoàn toàn, kể cả việc sao chép dữ liệu vào bộ đệm của ứng dụng.

Sự khác biệt với I/O đa kênh rất quan trọng. Với I/O đa kênh, ứng dụng được thông báo khi socket sẵn sàng đọc, nhưng sau đó vẫn phải tự gọi hàm đọc và việc đọc có thể chặn. Với I/O bất đồng bộ, hệ điều hành làm toàn bộ công việc và thông báo khi dữ liệu đã nằm trong bộ đệm của ứng dụng.

Mô hình này phức tạp hơn nhưng cho phép ứng dụng không bao giờ bị chặn ở bất kỳ bước nào. Trên Windows, cơ chế IOCP cung cấp mô hình này; trên Linux, các API như io_uring cung cấp khả năng tương tự.

## 4.3. I/O Multiplexing

### 4.3.1. select

`select()` là API đa kênh lâu đời nhất, được mô tả trong POSIX. Ứng dụng truyền ba tập hợp mô tả bit, tương ứng với các socket cần chờ đọc, chờ ghi và chờ điều kiện ngoại lệ, cùng một thời gian chờ tối đa.

Hàm này có hai hạn chế chính. Thứ nhất, số mô tả tệp tối đa bị giới hạn bởi hằng số `FD_SETSIZE`, thường là 1024. Thứ hai, mỗi lần gọi phải truyền lại toàn bộ tập hợp và hệ điều hành phải quét toàn bộ, nên chi phí tăng theo số socket được theo dõi.

### 4.3.2. poll

`poll()` là API thay thế `select()`, dùng một mảng cấu trúc thay vì tập hợp bit. Cách này loại bỏ giới hạn số mô tả tệp cố định và cho phép theo dõi số lượng lớn socket hơn.

Tuy nhiên `poll()` vẫn phải quét toàn bộ mảng mỗi lần gọi, nên chi phí vẫn tăng tuyến tính với số socket. Với hàng chục nghìn kết nối, việc quét này trở thành điểm nghẽn.

### 4.3.3. epoll

`epoll` là cơ chế riêng của Linux, được thiết kế để xử lý số lượng lớn socket hiệu quả. Cơ chế gồm ba thao tác: tạo một thực thể epoll, đăng ký các socket quan tâm, và chờ sự kiện.

Điểm khác biệt cốt lõi là epoll duy trì trạng thái trong nhân, nên không cần truyền lại danh sách socket mỗi lần gọi, và khi có sự kiện, nó chỉ trả về các socket đã sẵn sàng thay vì toàn bộ danh sách. Chi phí vì vậy không tăng tuyến tính với tổng số socket mà với số socket có sự kiện.

Epoll có hai chế độ hoạt động. Chế độ theo mức (level-triggered) báo sự kiện chừng nào socket còn dữ liệu, giống hành vi của `select()`. Chế độ theo cạnh (edge-triggered) chỉ báo khi trạng thái thay đổi, buộc ứng dụng phải đọc hết dữ liệu trong một lần để không bỏ sót. Chế độ theo cạnh hiệu quả hơn nhưng dễ gây lỗi nếu code không xử lý đúng.

### 4.3.4. kqueue

`kqueue` là cơ chế tương đương của hệ điều hành BSD và macOS. Nó cung cấp giao diện tổng quát hơn epoll, cho phép theo dõi nhiều loại sự kiện không chỉ socket, gồm sự kiện tệp, tín hiệu và bộ đếm thời gian.

Về nguyên lý, kqueue và epoll giải quyết cùng một vấn đề và có hiệu năng tương đương. Sự khác biệt chủ yếu ở mô hình lập trình: kqueue dùng một bộ lọc sự kiện cho mỗi đăng ký, cho phép biểu diễn nhiều loại sự kiện linh hoạt hơn.

### 4.3.5. IOCP

IOCP (input/output completion port) là cơ chế của Windows cho I/O bất đồng bộ có khả năng mở rộng. Khác với epoll và kqueue thông báo khi socket sẵn sàng, IOCP thông báo khi thao tác I/O đã hoàn tất.

Sự khác biệt này phản ánh mô hình Proactor so với mô hình Reactor. Với IOCP, ứng dụng khởi tạo thao tác đọc và cung cấp bộ đệm; hệ điều hành thực hiện việc đọc và đưa kết quả vào hàng đợi hoàn tất. Ứng dụng lấy các kết quả này và xử lý.

| Cơ chế | Hệ điều hành | Mô hình | Điểm mạnh | Hạn chế |
|---|---|---|---|---|
| `select()` | POSIX | Reactor | Di động, đơn giản | Giới hạn 1024 mô tả, quét toàn bộ |
| `poll()` | POSIX | Reactor | Không giới hạn số mô tả | Vẫn quét toàn bộ mỗi lần gọi |
| `epoll` | Linux | Reactor | Hiệu quả với số lớn socket, duy trì trạng thái | Không di động |
| `kqueue` | BSD, macOS | Reactor | Hiệu quả, hỗ trợ nhiều loại sự kiện | Không di động |
| IOCP | Windows | Proactor | Thông báo hoàn tất, hiệu quả cao | Không di động, mô hình khác biệt |

## 4.4. Event-driven Architecture

### 4.4.1. Event Loop

Vòng lặp sự kiện (event loop) là cấu trúc điều khiển trung tâm của chương trình hướng sự kiện. Nó lặp lại việc chờ sự kiện, phân phát sự kiện cho hàm xử lý tương ứng và thực thi các tác vụ đã lên lịch.

```mermaid
flowchart TB
    A["Chờ sự kiện<br/>(epoll_wait / select)"] --> B["Có sự kiện?"]
    B -- Không --> A
    B -- Có --> C["Lấy danh sách sự kiện"]
    C --> D["Gọi handler tương ứng"]
    D --> E["Chạy callback đã lên lịch"]
    E --> A
```

Vòng lặp sự kiện cần thiết vì nó cho phép một luồng duy nhất phục vụ nhiều kết nối mà không bao giờ chặn. Mọi thao tác phải được chia thành các bước ngắn không chặn, và khi cần chờ, chương trình đăng ký quan tâm và trả quyền điều khiển cho vòng lặp.

Hạn chế quan trọng của mô hình này là mọi hàm xử lý phải ngắn. Nếu một hàm xử lý thực hiện tính toán lâu hoặc gọi thao tác chặn, toàn bộ vòng lặp bị treo và mọi kết nối khác bị ảnh hưởng.

### 4.4.2. Event-driven Programming

Lập trình hướng sự kiện là phong cách trong đó luồng điều khiển được quyết định bởi sự kiện bên ngoài thay vì bởi thứ tự viết trong code. Chương trình đăng ký các hàm xử lý và để môi trường gọi chúng khi sự kiện xảy ra.

Phong cách này khác với lập trình tuần tự ở chỗ trạng thái phải được lưu giữa các lần gọi hàm xử lý. Mỗi kết nối cần một đối tượng trạng thái chứa bộ đệm, giai đoạn xử lý và các thông tin khác. Việc quản lý trạng thái này là nguồn phức tạp chính của mô hình.

### 4.4.3. Reactor Pattern

Mẫu Reactor tổ chức chương trình thành ba thành phần: bộ tách sự kiện chờ nhiều nguồn cùng lúc, bộ phân phát sự kiện ánh xạ sự kiện đến hàm xử lý, và các hàm xử lý thực hiện công việc cụ thể.

```mermaid
flowchart LR
    A["Nguồn sự kiện<br/>(socket)"] --> B["Bộ tách sự kiện<br/>(epoll / select)"]
    B --> C["Bộ phân phát"]
    C --> D["Handler A"]
    C --> E["Handler B"]
    C --> F["Handler C"]
```

Mẫu này phù hợp với các thao tác I/O đồng bộ không chặn. Khi socket sẵn sàng, hàm xử lý được gọi và tự thực hiện việc đọc hoặc ghi. Vì việc đọc ghi có thể vẫn phải chờ, hàm xử lý phải xử lý trường hợp chưa đủ dữ liệu.

### 4.4.4. Proactor Pattern

Mẫu Proactor đảo ngược trách nhiệm: ứng dụng khởi tạo thao tác I/O và cung cấp bộ đệm, hệ điều hành thực hiện thao tác và thông báo khi hoàn tất.

Mẫu này phù hợp với các API I/O bất đồng bộ thực sự như IOCP trên Windows. Ưu điểm là hàm xử lý không phải tự thực hiện việc đọc ghi, nên không phải xử lý trường hợp chưa đủ dữ liệu. Nhược điểm là phụ thuộc vào hỗ trợ của hệ điều hành, và trên các hệ điều hành không có I/O bất đồng bộ thực sự, mẫu này phải được mô phỏng bằng Reactor kết hợp với luồng.

### 4.4.5. Asynchronous Programming

Lập trình bất đồng bộ là phong cách trong đó các thao tác dài được khởi tạo mà không chặn, và kết quả được xử lý khi sẵn sàng thông qua callback, future hoặc coroutine.

Phong cách này cần thiết vì nó cho phép viết code theo hình thức tuần tự trong khi vẫn không chặn. Coroutine đặc biệt hữu ích: code trông như tuần tự nhưng trình biên dịch chuyển thành máy trạng thái, và khi gặp thao tác chờ, coroutine tạm dừng và trả quyền điều khiển cho vòng lặp sự kiện.

Sự khác biệt giữa lập trình bất đồng bộ và đa luồng cần được hiểu rõ. Đa luồng đạt được đồng thời bằng cách để hệ điều hành chuyển đổi giữa các luồng. Lập trình bất đồng bộ đạt được đồng thời bằng cách để ứng dụng tự chuyển đổi giữa các tác vụ tại các điểm chờ. Cách thứ hai nhẹ hơn nhiều về tài nguyên nhưng đòi hỏi mọi thao tác chặn phải được thay bằng phiên bản bất đồng bộ.

## 4.5. Comparison

| Tiêu chí | Thread per Connection | Thread Pool | I/O Multiplexing | Event-driven | Asynchronous I/O |
|---|---|---|---|---|---|
| Cách xử lý kết nối | Một luồng cho mỗi kết nối | Công việc vào hàng đợi, luồng rảnh lấy ra | Một luồng chờ nhiều socket | Vòng lặp sự kiện phân phát handler | Hệ điều hành thực hiện, thông báo hoàn tất |
| Mức độ sử dụng thread | Cao, bằng số kết nối | Trung bình, cố định | Thấp, thường một hoặc vài luồng | Thấp, một luồng chính | Thấp, tùy cài đặt |
| Resource Overhead | Cao, mỗi luồng cần ngăn xếp | Trung bình, số luồng cố định | Thấp, chỉ trạng thái mỗi socket | Thấp | Thấp đến trung bình |
| Scalability | Thấp đến trung bình | Trung bình | Cao | Cao | Cao |
| Complexity | Thấp | Trung bình | Trung bình đến cao | Cao | Cao |
| Ưu điểm | Code tuần tự dễ hiểu | Kiểm soát tài nguyên, tái sử dụng luồng | Một luồng phục vụ nhiều kết nối | Hiệu quả cao với nhiều kết nối | Không chặn ở bất kỳ bước nào |
| Nhược điểm | Tốn bộ nhớ, chuyển ngữ cảnh nhiều | Công việc chặn làm nghẽn luồng | Code phức tạp, phụ thuộc hệ điều hành | Handler phải ngắn, khó gỡ lỗi | Phụ thuộc hỗ trợ hệ điều hành |
| Trường hợp sử dụng | Số kết nối vừa, có tính toán | Ứng dụng web thông thường | Máy chủ nhiều kết nối nhàn rỗi | Proxy, máy chủ chat, game server | Hệ thống I/O hiệu năng cao |

Điểm khác biệt cốt lõi giữa các mô hình là ai chịu trách nhiệm chuyển đổi giữa các công việc. Với đa luồng, hệ điều hành chuyển đổi và chi phí chuyển đổi tương đối cao. Với vòng lặp sự kiện, ứng dụng tự chuyển đổi tại các điểm chờ và chi phí thấp hơn nhiều. Với I/O bất đồng bộ thực sự, hệ điều hành làm toàn bộ công việc và ứng dụng chỉ xử lý kết quả.

Việc chọn mô hình nên xuất phát từ đặc điểm tải. Nếu số kết nối ít và mỗi kết nối cần tính toán nhiều, đa luồng hoặc bể luồng tận dụng được nhiều lõi và đơn giản hơn. Nếu số kết nối rất lớn nhưng phần lớn nhàn rỗi, như máy chủ chat hoặc proxy, mô hình hướng sự kiện có ưu thế rõ rệt. Trong thực tế, nhiều hệ thống kết hợp các mô hình: một vòng lặp sự kiện chính xử lý I/O và một bể luồng xử lý các công việc tính toán nặng.

# PART V: Network Engineering and Backend

## 5.1. Reliability

### 5.1.1. Timeout

Thời gian chờ (timeout) là giới hạn thời gian tối đa cho một thao tác trước khi kết luận thao tác đã thất bại. Trong hệ thống mạng, mọi thao tác đều cần thời gian chờ vì một thao tác không có giới hạn có thể treo tiến trình hoặc chiếm tài nguyên vô thời hạn.

Cần phân biệt thời gian chờ kết nối, thời gian chờ đọc, thời gian chờ ghi và thời gian chờ toàn bộ yêu cầu. Mỗi loại bảo vệ một giai đoạn khác nhau. Việc chỉ có thời gian chờ kết nối mà không có thời gian chờ đọc là nguyên nhân của nhiều sự cố, vì kết nối được thiết lập nhưng phản hồi không bao giờ đến.

Một vấn đề thiết kế là chọn giá trị thời gian chờ. Giá trị quá nhỏ gây báo lỗi sai khi mạng chậm tạm thời. Giá trị quá lớn làm chậm phát hiện lỗi và giữ tài nguyên lâu hơn cần thiết. Các hệ thống thực tế thường dùng giá trị dựa trên phân vị của thời gian phản hồi quan sát được, ví dụ phân vị 99.

### 5.1.2. Retry

Thử lại (retry) là cơ chế thực hiện lại một thao tác đã thất bại. Cơ chế này cần thiết vì phần lớn lỗi mạng là tạm thời: gói tin bị mất, kết nối bị ngắt do thiết bị trung gian khởi động lại, hoặc máy chủ tạm thời quá tải.

Thử lại chỉ an toàn khi thao tác có tính lũy đẳng hoặc khi có cơ chế chống trùng lặp. Nếu một yêu cầu không lũy đẳng bị lỗi sau khi máy chủ đã xử lý nhưng phản hồi bị mất, việc thử lại tạo ra hai hiệu ứng thay vì một.

Một nguyên tắc quan trọng là không thử lại các lỗi vĩnh viễn. Nếu máy chủ trả về lỗi do dữ liệu không hợp lệ, thử lại chỉ làm tăng tải mà không thể thành công. Cần phân loại lỗi trước khi quyết định thử lại.

### 5.1.3. Exponential Backoff

Lùi theo cấp số nhân (exponential backoff) là chiến lược tăng dần thời gian chờ giữa các lần thử lại theo cấp số nhân, ví dụ 1 giây, 2 giây, 4 giây, 8 giây.

Chiến lược này cần thiết vì thử lại ngay lập tức có thể làm tình trạng tồi tệ hơn. Khi một dịch vụ gặp sự cố và nhiều máy khách cùng thử lại nhanh, tải tăng đột biến đúng lúc dịch vụ đang yếu, khiến nó không thể phục hồi. Việc tăng dần khoảng chờ giảm áp lực và cho dịch vụ thời gian hồi phục.

Cần đặt giới hạn trên cho khoảng chờ để tránh thời gian chờ trở nên quá lớn, và giới hạn số lần thử lại để tránh thử vô hạn.

### 5.1.4. Jitter

Trong ngữ cảnh thử lại, jitter là việc thêm một lượng ngẫu nhiên nhỏ vào khoảng chờ giữa các lần thử. Cơ chế này giải quyết vấn đề đồng bộ hóa thử lại (thundering herd): nếu nhiều máy khách cùng gặp lỗi tại cùng thời điểm và dùng cùng chiến lược lùi, chúng sẽ thử lại đồng thời, tạo ra các đợt tải đồng bộ.

Việc thêm ngẫu nhiên làm phân tán thời điểm thử lại, giúp tải được trải đều. Đây là lý do các thư viện thử lại hiện đại luôn kết hợp lùi theo cấp số nhân với jitter, thường dùng công thức khoảng chờ ngẫu nhiên trong khoảng từ một nửa đến toàn bộ giá trị lùi.

### 5.1.5. Heartbeat

Nhịp tim (heartbeat) là cơ chế gửi tín hiệu định kỳ để chứng minh một thành phần còn sống. Cơ chế này cần thiết vì kết nối TCP có thể tồn tại mà không bên nào thực sự hoạt động, và thiết bị trung gian có thể cắt kết nối mà không thông báo.

Heartbeat khác keep-alive ở tầng: keep-alive của TCP chỉ kiểm tra kết nối ở tầng giao vận, còn heartbeat ở tầng ứng dụng kiểm tra cả kết nối lẫn khả năng xử lý của ứng dụng. Một ứng dụng bị treo vẫn có thể trả lời ở tầng TCP nhưng không trả lời heartbeat.

Hai tham số cần chọn là chu kỳ gửi và số lần thiếu trước khi kết luận thành phần đã chết. Chu kỳ ngắn phát hiện nhanh nhưng tăng lưu lượng; chu kỳ dài tiết kiệm lưu lượng nhưng phát hiện chậm.

### 5.1.6. Reconnection

Kết nối lại (reconnection) là cơ chế tự động thiết lập lại kết nối sau khi bị ngắt. Cơ chế này cần thiết vì kết nối mạng không thể tồn tại mãi, đặc biệt với thiết bị di động và kết nối qua thiết bị trung gian.

Kết nối lại cần kết hợp với lùi theo cấp số nhân để tránh tạo ra các đợt kết nối đồng loạt khi máy chủ vừa khởi động lại. Ngoài ra cần phân biệt giữa ngắt do mạng và ngắt do chính sách của máy chủ, vì trường hợp sau thử lại ngay có thể vi phạm giới hạn.

Một điểm thực tế là sau khi kết nối lại, trạng thái phiên có thể đã thay đổi. Ứng dụng cần có cơ chế đồng bộ lại trạng thái thay vì giả định mọi thứ tiếp tục như trước.

### 5.1.7. Idempotency

Tính lũy đẳng (idempotency) là tính chất của một thao tác mà khi thực hiện nhiều lần cho kết quả giống như thực hiện một lần. Đây là điều kiện quan trọng để thử lại an toàn.

Trong giao thức HTTP, các phương thức GET, PUT và DELETE có tính lũy đẳng theo quy định, còn POST không có. Trong thiết kế API, việc bổ sung cơ chế khóa lũy đẳng (idempotency key) cho phép biến một thao tác không lũy đẳng thành lũy đẳng: máy khách gửi kèm một khóa duy nhất, và máy chủ ghi nhớ khóa để loại bỏ các yêu cầu trùng.

Cơ chế này cần thiết vì trong hệ thống phân tán, lỗi mạng có thể xảy ra sau khi máy chủ đã xử lý nhưng trước khi phản hồi đến máy khách. Máy khách không phân biệt được trường hợp này với trường hợp yêu cầu chưa được xử lý, nên phải thử lại, và khóa lũy đẳng bảo đảm việc thử lại không tạo ra hiệu ứng thứ hai.

### 5.1.8. Duplicate Request

Yêu cầu trùng lặp (duplicate request) là hiện tượng cùng một yêu cầu được xử lý nhiều lần. Hiện tượng này xảy ra do thử lại, do mạng giao trùng, hoặc do lỗi ở tầng ứng dụng.

Phát hiện yêu cầu trùng lặp cần một khóa duy nhất cho mỗi yêu cầu logic và một bộ lưu trữ có thời hạn ghi nhớ các khóa đã xử lý. Thời hạn cần đủ dài để bao phủ khoảng thời gian tối đa mà một yêu cầu có thể được thử lại, nhưng không quá dài để tránh chiếm bộ nhớ.

Một điểm cần chú ý là việc xử lý trùng lặp phải trả về cùng kết quả như lần đầu, không chỉ bỏ qua. Nếu máy khách thử lại và nhận một phản hồi khác, nó có thể hiểu sai trạng thái hệ thống.

### 5.1.9. Request Ordering

Thứ tự yêu cầu (request ordering) là vấn đề bảo đảm các yêu cầu liên quan được xử lý theo đúng thứ tự. Vấn đề này phức tạp vì mạng có thể giao các yêu cầu sai thứ tự, và việc thử lại có thể làm một yêu cầu cũ đến sau một yêu cầu mới.

Trong một kết nối TCP, các byte được giao theo thứ tự, nên các yêu cầu gửi trên cùng kết nối giữ nguyên thứ tự tương đối. Tuy nhiên khi có nhiều kết nối, nhiều máy chủ hoặc khi thử lại, thứ tự không còn được bảo đảm.

Các cách xử lý gồm gắn số thứ tự cho mỗi yêu cầu và để máy chủ từ chối yêu cầu cũ, dùng khóa phiên bản để phát hiện xung đột, hoặc thiết kế hệ thống để các thao tác không phụ thuộc thứ tự.

### 5.1.10. Graceful Degradation

Suy giảm êm ái (graceful degradation) là chiến lược giảm chất lượng dịch vụ thay vì ngừng hoàn toàn khi gặp sự cố. Ví dụ khi một dịch vụ phụ trợ không phản hồi, hệ thống có thể trả về dữ liệu cũ hoặc bỏ qua phần chức năng đó thay vì báo lỗi toàn bộ.

Chiến lược này cần thiết vì người dùng thường chấp nhận chức năng bị hạn chế hơn là không dùng được gì. Nó cũng cho hệ thống thời gian hồi phục mà không mất toàn bộ lưu lượng.

Các kỹ thuật gồm dùng giá trị mặc định khi không lấy được dữ liệu, dùng bộ nhớ đệm có thời hạn dài hơn khi nguồn dữ liệu không ổn định và tắt các chức năng không thiết yếu khi tải cao.

## 5.2. Performance

### 5.2.1. Connection Pooling

Bể kết nối (connection pooling) là cơ chế duy trì một nhóm kết nối đã thiết lập và tái sử dụng chúng cho nhiều yêu cầu. Cơ chế này cần thiết vì chi phí thiết lập kết nối TCP và bắt tay TLS lớn so với thời gian xử lý nhiều yêu cầu.

Một bể kết nối có các tham số cần cấu hình: số kết nối tối thiểu, số kết nối tối đa, thời gian chờ nhàn rỗi trước khi đóng và thời gian chờ khi lấy kết nối. Cấu hình sai các tham số này là nguyên nhân phổ biến của vấn đề hiệu năng, chẳng hạn bể quá nhỏ gây nghẽn hoặc bể quá lớn làm quá tải máy chủ đích.

Một vấn đề cần xử lý là kết nối trong bể có thể đã chết mà không báo. Trước khi dùng, cần kiểm tra hoặc xử lý lỗi khi dùng và thay kết nối mới.

### 5.2.2. Keep-Alive

Trong ngữ cảnh hiệu năng, keep-alive là việc giữ kết nối mở để tái sử dụng. Nó là cơ sở của bể kết nối và của kết nối duy trì trong HTTP.

Cần phân biệt hai mục đích của keep-alive: tiết kiệm chi phí thiết lập và phát hiện kết nối chết. Cả hai đều cần nhưng dùng cơ chế khác nhau: tái sử dụng cần quản lý thời gian nhàn rỗi, phát hiện chết cần gửi thăm dò.

Một điểm thực tế là thời gian chờ nhàn rỗi ở máy chủ và máy khách phải tương thích. Nếu máy chủ đóng sau 30 giây mà máy khách giả định kết nối còn sống sau 60 giây, máy khách sẽ gặp lỗi khi dùng kết nối vừa bị đóng.

### 5.2.3. Backpressure

Áp lực ngược (backpressure) là cơ chế bên nhận thông báo cho bên gửi giảm tốc độ khi khả năng xử lý không theo kịp. Trong lập trình mạng, backpressure xuất hiện ở nhiều tầng: điều khiển luồng của TCP, giới hạn hàng đợi trong bể luồng và giới hạn tần suất ở tầng ứng dụng.

Backpressure cần thiết vì nếu bên gửi tiếp tục gửi với tốc độ không đổi khi bên nhận quá tải, dữ liệu sẽ dồn vào bộ đệm cho đến khi tràn và bị hủy. Lúc đó hệ thống đã tiêu tốn tài nguyên mà vẫn mất dữ liệu.

Cách hiện thực gồm đặt giới hạn cho hàng đợi, trả về mã lỗi yêu cầu bên gửi chậm lại, và dùng cơ chế cam kết (credit) trong đó bên nhận cấp trước số lượng dữ liệu được phép gửi.

### 5.2.4. Rate Limiting

Giới hạn tần suất (rate limiting) là cơ chế giới hạn số thao tác trong một khoảng thời gian. Cơ chế này cần thiết để bảo vệ hệ thống khỏi quá tải, bảo đảm công bằng giữa các máy khách và hạn chế lạm dụng.

Các thuật toán phổ biến gồm giới hạn theo cửa sổ cố định, cửa sổ trượt, thuật toán xô token (token bucket) và thuật toán thùng rò (leaky bucket). Thuật toán xô token cho phép tích lũy một lượng cho phép để xử lý các đợt ngắn, trong khi thuật toán thùng rò làm phẳng tốc độ đầu ra.

Cần phân biệt giới hạn ở mức máy khách và giới hạn ở mức toàn hệ thống. Giới hạn theo máy khách bảo đảm công bằng, còn giới hạn toàn hệ thống bảo vệ tài nguyên chung. Trong thực tế, cả hai thường được dùng cùng lúc.

### 5.2.5. Load Balancing

Cân bằng tải (load balancing) là việc phân phối yêu cầu đến nhiều máy chủ để tận dụng tài nguyên và tránh quá tải cục bộ.

Các thuật toán chính gồm luân phiên (round robin) phân phối đều theo thứ tự, luân phiên có trọng số phân phối theo năng lực từng máy, ít kết nối nhất chọn máy đang xử lý ít nhất, và băm theo khóa để cùng một máy khách luôn đến cùng một máy chủ.

Việc chọn thuật toán phụ thuộc vào đặc điểm công việc. Nếu các yêu cầu có thời gian xử lý rất khác nhau, luân phiên đơn giản có thể gây mất cân bằng, trong khi ít kết nối nhất thích ứng tốt hơn. Nếu ứng dụng cần trạng thái phiên gắn với máy chủ, băm theo khóa giúp duy trì tính nhất quán, đổi lại có thể mất cân bằng khi một số khóa nóng hơn.

Một khía cạnh quan trọng là kiểm tra sức khỏe (health check). Bộ cân bằng tải phải phát hiện máy chủ không phản hồi và ngừng gửi yêu cầu đến nó, đồng thời đưa máy chủ trở lại khi đã hồi phục.

### 5.2.6. Latency Optimization

Tối ưu độ trễ là tập hợp các kỹ thuật giảm thời gian phản hồi. Các hướng chính gồm giảm số vòng khứ hồi, đặt máy chủ gần người dùng, và giảm thời gian xử lý ở mỗi bước.

Giảm số vòng khứ hồi có tác động lớn nhất với các kết nối đường dài. Kỹ thuật gồm dùng giao thức có bắt tay ít bước, tái sử dụng kết nối, gửi sớm dữ liệu ứng dụng và giảm số lần tra cứu tên miền.

Đặt máy chủ gần người dùng được thực hiện qua mạng phân phối nội dung (content delivery network) và nhiều điểm hiện diện. Kỹ thuật này hiệu quả vì thời gian lan truyền bị giới hạn bởi tốc độ ánh sáng và không thể giảm bằng cách nâng băng thông.

Giảm thời gian xử lý gồm tối ưu truy vấn cơ sở dữ liệu, dùng bộ nhớ đệm và tránh các thao tác chặn không cần thiết trong đường xử lý chính.

### 5.2.7. Throughput Optimization

Tối ưu thông lượng là tập hợp các kỹ thuật tăng lượng dữ liệu truyền trong một đơn vị thời gian. Các hướng chính gồm tăng kích thước cửa sổ, giảm chi phí phụ trội và song song hóa.

Tăng kích thước cửa sổ TCP và kích thước bộ đệm giúp một kết nối đơn lẻ đạt được thông lượng cao hơn trên đường truyền có tích băng thông – độ trễ lớn. Việc này cần cả hai đầu cấu hình tương thích.

Giảm chi phí phụ trội gồm gộp nhiều yêu cầu nhỏ, nén dữ liệu và dùng định dạng nhị phân thay vì văn bản. Kỹ thuật nén có chi phí CPU, nên cần cân nhắc khi dữ liệu đã được nén sẵn hoặc khi CPU là điểm nghẽn.

Song song hóa gồm mở nhiều kết nối, chia dữ liệu thành nhiều phần và dùng nhiều luồng xử lý. Kỹ thuật này hiệu quả khi một kết nối không thể tận dụng hết băng thông, nhưng có giới hạn vì tăng số kết nối cũng tăng chi phí và có thể gây tắc nghẽn.

### 5.2.8. Resource Management

Quản lý tài nguyên là việc kiểm soát các tài nguyên có hạn như mô tả tệp, bộ nhớ, luồng và kết nối. Trong lập trình mạng, thiếu quản lý tài nguyên là nguyên nhân phổ biến của sự cố khi hệ thống chạy lâu.

Các tài nguyên cần chú ý gồm giới hạn số mô tả tệp mở trên mỗi tiến trình, bộ nhớ dùng cho bộ đệm socket, số luồng và số kết nối đến cơ sở dữ liệu. Mỗi tài nguyên đều có giới hạn của hệ điều hành hoặc của dịch vụ bên ngoài.

Nguyên tắc chung là đặt giới hạn rõ ràng cho mỗi loại tài nguyên, giải phóng tài nguyên trong mọi nhánh thực thi kể cả nhánh lỗi, và theo dõi mức sử dụng để phát hiện rò rỉ trước khi hệ thống cạn tài nguyên.

## 5.3. Network Security

### 5.3.1. TLS

TLS là giao thức bảo mật tầng giao vận, đã được trình bày trong mục 2.6.17. Trong ngữ cảnh kỹ thuật mạng, TLS cung cấp ba thuộc tính: bảo mật nội dung, toàn vẹn dữ liệu và xác thực phía máy chủ, cùng tùy chọn xác thực phía máy khách.

### 5.3.2. Encryption

Mã hóa (encryption) là quá trình biến đổi dữ liệu để người không có khóa không đọc được. Mã hóa đối xứng dùng cùng một khóa cho mã hóa và giải mã, nhanh và phù hợp với khối lượng dữ liệu lớn. Mã hóa bất đối xứng dùng cặp khóa công khai và khóa riêng, chậm hơn nhưng giải quyết được vấn đề trao đổi khóa.

Trong thực tế, hai loại được kết hợp: mã hóa bất đối xứng dùng để trao đổi khóa phiên, mã hóa đối xứng dùng để mã hóa dữ liệu. Cách kết hợp này có trong TLS và trong hầu hết giao thức bảo mật hiện đại.

Một điểm cần tránh là tự thiết kế giao thức mã hóa. Các lỗi tinh vi trong chế độ mã hóa, trong cách tạo số ngẫu nhiên và trong cách xử lý lỗi có thể làm mất toàn bộ tính bảo mật dù thuật toán cơ bản đúng.

### 5.3.3. Hashing

Băm (hashing) là quá trình biến đổi dữ liệu có kích thước bất kỳ thành giá trị có kích thước cố định, gọi là giá trị băm. Hàm băm mật mã có thêm các tính chất: không thể tìm lại dữ liệu gốc từ giá trị băm, không thể tìm hai dữ liệu khác nhau có cùng giá trị băm, và thay đổi nhỏ trong dữ liệu gốc làm thay đổi hoàn toàn giá trị băm.

Hashing được dùng cho ba mục đích chính. Thứ nhất là kiểm tra toàn vẹn, so sánh giá trị băm trước và sau khi truyền. Thứ hai là lưu mật khẩu, trong đó hệ thống chỉ lưu giá trị băm kèm muối (salt) thay vì mật khẩu gốc. Thứ ba là tạo chữ ký số, trong đó chữ ký được tính trên giá trị băm của dữ liệu chứ không phải toàn bộ dữ liệu.

Cần phân biệt hàm băm thông thường dùng cho cấu trúc dữ liệu với hàm băm mật mã. Hàm băm thông thường tối ưu tốc độ và phân bố, không có tính chất chống tấn công. Hàm băm mật mã như SHA-256 chậm hơn nhưng có tính chất bảo mật.

### 5.3.4. Digital Certificate

Chứng chỉ số (digital certificate) là một tài liệu số chứa khóa công khai cùng thông tin về chủ thể, được tổ chức thứ ba ký để chứng thực. Chứng chỉ cần thiết vì khóa công khai tự nó không chứng minh được ai là chủ sở hữu.

Chứng chỉ theo chuẩn X.509 chứa các trường gồm tên chủ thể, khóa công khai, thời hạn hiệu lực, tên tổ chức phát hành, số sê-ri và chữ ký của tổ chức phát hành. Trong TLS, chứng chỉ gắn khóa công khai với tên miền, cho phép máy khách xác minh rằng khóa công khai nhận được thực sự thuộc về máy chủ mà nó muốn kết nối.

Cần hiểu rằng chứng chỉ không bảo đảm máy chủ đáng tin về mặt nội dung. Nó chỉ chứng thực rằng chứng chỉ được phát hành cho tên miền đó và khóa công khai tương ứng với khóa riêng mà máy chủ đang giữ.

### 5.3.5. Certificate Authority

Tổ chức phát hành chứng chỉ (certificate authority, CA) là tổ chức được tin cậy để ký chứng chỉ. Niềm tin được thiết lập qua cơ chế tin cậy bắc cầu: hệ điều hành và trình duyệt cài sẵn danh sách các CA gốc được tin cậy, và chứng chỉ của máy chủ được ký bởi một CA mà CA gốc tin cậy.

Vấn đề của mô hình này là toàn bộ hệ thống phụ thuộc vào tính đáng tin của các CA. Nếu một CA bị xâm phạm hoặc phát hành chứng chỉ sai, kẻ tấn công có thể giả mạo bất kỳ máy chủ nào. Các biện pháp giảm thiểu gồm ghi nhật ký công khai minh bạch chứng chỉ (certificate transparency), ghim chứng chỉ (certificate pinning) và chứng chỉ ngắn hạn được tự động gia hạn.

### 5.3.6. Authentication

Xác thực (authentication) là quá trình kiểm tra danh tính của một thực thể. Có ba nhóm yếu tố xác thực: thứ người dùng biết như mật khẩu, thứ người dùng có như thiết bị hoặc mã thông báo, và thứ thuộc về người dùng như sinh trắc học.

Trong hệ thống mạng, xác thực có thể diễn ra ở nhiều tầng: xác thực máy chủ qua chứng chỉ TLS, xác thực máy khách qua mật khẩu hoặc mã thông báo, và xác thực dịch vụ qua cơ chế nội bộ. Mỗi tầng bảo vệ một khía cạnh khác nhau.

Nguyên tắc quan trọng là không truyền mật khẩu dạng rõ và không lưu mật khẩu dạng rõ. Mật khẩu phải được truyền qua kênh mã hóa và được lưu dưới dạng băm kèm muối với thuật toán chậm có chủ đích như bcrypt, scrypt hoặc Argon2.

### 5.3.7. Authorization

Phân quyền (authorization) là quá trình xác định một thực thể đã được xác thực có quyền thực hiện hành động nào. Xác thực và phân quyền là hai bước riêng biệt: xác thực trả lời câu hỏi danh tính của thực thể, còn phân quyền trả lời câu hỏi thực thể đó được phép làm gì.

Các mô hình phân quyền phổ biến gồm phân quyền theo vai trò (role-based access control), trong đó quyền gắn với vai trò và người dùng gắn với vai trò; phân quyền theo thuộc tính (attribute-based access control), trong đó quyết định dựa trên nhiều thuộc tính của người dùng, tài nguyên và ngữ cảnh; và phân quyền theo danh sách kiểm soát truy cập, trong đó mỗi tài nguyên có danh sách thực thể được phép.

Một lỗi thiết kế phổ biến là kiểm tra phân quyền ở phía giao diện mà không kiểm tra ở phía máy chủ. Kiểm tra phía giao diện chỉ cải thiện trải nghiệm, không phải ranh giới bảo mật, vì máy khách có thể gửi yêu cầu trực tiếp.

### 5.3.8. Man-in-the-Middle Attack

Tấn công xen giữa (man-in-the-middle) là tình huống kẻ tấn công chèn vào giữa hai bên giao tiếp, chuyển tiếp dữ liệu và có thể đọc hoặc sửa đổi. Cuộc tấn công thành công khi kẻ tấn công có thể thuyết phục hai bên rằng chúng đang nói chuyện trực tiếp.

Các hình thức phổ biến gồm giả mạo điểm truy cập Wi-Fi, đầu độc bộ nhớ đệm ARP, đầu độc bộ nhớ đệm DNS và phát hành chứng chỉ giả. Trong mọi trường hợp, điểm mấu chốt là làm sai lệch việc xác thực danh tính.

TLS phòng vệ hiệu quả nếu máy khách kiểm tra chứng chỉ đúng cách. Điều này giải thích vì sao việc bỏ qua kiểm tra chứng chỉ để "cho nhanh" là lỗi nghiêm trọng: nó vô hiệu hóa toàn bộ bảo vệ chống tấn công xen giữa.

### 5.3.9. Replay Attack

Tấn công phát lại (replay attack) là việc kẻ tấn công ghi lại một thông điệp hợp lệ và gửi lại sau đó để tạo ra hiệu ứng lặp. Cuộc tấn công không cần phá mã hóa mà chỉ cần phát lại dữ liệu đã mã hóa hợp lệ.

Các biện pháp phòng vệ gồm dùng số ngẫu nhiên do mỗi bên tạo và kiểm tra để bảo đảm tính mới, dùng dấu thời gian kèm cửa sổ chấp nhận, và dùng số thứ tự tăng dần. Cơ chế chống phát lại là thành phần bắt buộc của TLS và của hầu hết giao thức bảo mật.

Một điểm cần chú ý là mã hóa mà không có cơ chế chống phát lại vẫn bị tấn công. Kẻ tấn công không cần đọc nội dung, chỉ cần phát lại một lệnh chuyển tiền đã mã hóa để gây thiệt hại.

### 5.3.10. DoS và DDoS

Tấn công từ chối dịch vụ (denial of service, DoS) là việc làm hệ thống không phục vụ được người dùng hợp lệ bằng cách tiêu hao tài nguyên. Tấn công từ chối dịch vụ phân tán (distributed denial of service, DDoS) thực hiện từ nhiều nguồn phân tán, thường là mạng thiết bị bị nhiễm mã độc.

Các dạng tấn công chính gồm làm cạn kiệt băng thông bằng lưu lượng lớn, làm cạn kiệt tài nguyên kết nối bằng cách mở nhiều kết nối hoặc gửi nhiều yêu cầu chưa hoàn tất, và khai thác điểm yếu tầng ứng dụng bằng các yêu cầu tốn kém xử lý.

Biện pháp phòng vệ gồm phân tán lưu lượng qua nhiều điểm, dùng dịch vụ chống DDoS chuyên dụng, giới hạn tần suất, phát hiện lưu lượng bất thường và thiết kế để các thao tác tốn kém cần xác thực trước.

### 5.3.11. Firewall

Tường lửa đã được trình bày trong mục 1.4.6. Trong ngữ cảnh bảo mật, cần nhấn mạnh nguyên tắc giảm thiểu: chỉ mở những cổng và dịch vụ thực sự cần, chặn phần còn lại, và ghi nhật ký các lần bị chặn để phát hiện tấn công.

## 5.4. Backend Network Architecture

### 5.4.1. HTTP Server

Máy chủ HTTP là chương trình lắng nghe kết nối, phân tích yêu cầu, thực thi logic và trả về phản hồi theo giao thức HTTP. Kiến trúc của máy chủ quyết định khả năng mở rộng và đặc điểm hiệu năng.

Các kiến trúc phổ biến gồm mô hình một tiến trình cho mỗi kết nối, mô hình bể luồng và mô hình hướng sự kiện. Mỗi mô hình có ưu nhược điểm đã được phân tích trong Phần IV.

### 5.4.2. Reverse Proxy

Proxy ngược (reverse proxy) là thành phần đứng trước máy chủ thật, nhận yêu cầu từ máy khách và chuyển tiếp đến máy chủ phía sau. Với máy khách, proxy ngược đóng vai trò máy chủ.

Proxy ngược cần thiết vì nó tập trung nhiều chức năng vào một điểm. Nó có thể kết thúc TLS, giảm tải mã hóa cho máy chủ ứng dụng. Nó có thể phục vụ nội dung tĩnh và bộ nhớ đệm. Nó có thể cân bằng tải giữa nhiều máy chủ. Nó có thể giới hạn tần suất và chặn yêu cầu bất thường.

Một điểm cần lưu ý là proxy ngược phải chuyển tiếp thông tin về máy khách gốc, thường qua các tiêu đề như `X-Forwarded-For` hoặc `Forwarded`. Nếu không, ứng dụng sẽ thấy mọi yêu cầu đến từ địa chỉ của proxy và không thể phân biệt người dùng hoặc áp dụng giới hạn theo máy khách.

### 5.4.3. Forward Proxy

Proxy xuôi (forward proxy) là thành phần đứng trước máy khách, nhận yêu cầu từ máy khách và chuyển tiếp đến máy chủ đích. Với máy chủ, proxy xuôi đóng vai trò máy khách.

Proxy xuôi được dùng để kiểm soát truy cập Internet trong tổ chức, lưu bộ nhớ đệm nội dung, ẩn địa chỉ của máy khách và ghi nhật ký. Trong mạng doanh nghiệp, nó thường là thành phần bắt buộc để mọi lưu lượng ra ngoài đi qua một điểm kiểm soát.

| Tiêu chí | Forward Proxy | Reverse Proxy |
|---|---|---|
| Vị trí | Trước máy khách | Trước máy chủ |
| Đại diện cho | Máy khách | Máy chủ |
| Ai cấu hình | Máy khách hoặc quản trị mạng nội bộ | Quản trị máy chủ |
| Mục đích chính | Kiểm soát truy cập ra ngoài, ẩn danh máy khách | Cân bằng tải, kết thúc TLS, bộ nhớ đệm |
| Ví dụ | Proxy của công ty | Nginx đứng trước ứng dụng |

### 5.4.4. Load Balancer

Bộ cân bằng tải đã được trình bày trong mục 5.2.5. Trong kiến trúc backend, nó là thành phần quyết định lưu lượng đến máy chủ nào và là điểm cần thiết kế để không trở thành điểm hỏng đơn lẻ. Các cơ chế gồm dùng nhiều bộ cân bằng tải với địa chỉ ảo chia sẻ và dùng phân giải tên miền trả về nhiều địa chỉ.

### 5.4.5. API Gateway

Cổng API (API gateway) là thành phần trung gian giữa máy khách và nhiều dịch vụ phía sau, cung cấp một điểm vào thống nhất. Cổng này xử lý các chức năng chung như xác thực, giới hạn tần suất, định tuyến theo đường dẫn, chuyển đổi giao thức và ghi nhật ký.

Cổng API cần thiết khi hệ thống gồm nhiều dịch vụ nhỏ. Thay vì mỗi máy khách phải biết địa chỉ từng dịch vụ và tự xử lý xác thực, máy khách chỉ nói chuyện với một điểm và cổng lo phần còn lại. Điều này giảm phức tạp phía máy khách và tập trung chính sách bảo mật.

Điểm cần cân nhắc là cổng API có thể trở thành điểm nghẽn và điểm hỏng đơn lẻ. Cần thiết kế để nó mở rộng được và không phụ thuộc vào một thực thể duy nhất.

### 5.4.6. WebSocket Server

Máy chủ WebSocket là chương trình duy trì nhiều kết nối lâu dài và đẩy dữ liệu đến máy khách. Khác với máy chủ HTTP, nó không thể dùng mô hình một yêu cầu một phản hồi.

Kiến trúc phù hợp thường là hướng sự kiện, vì số kết nối có thể rất lớn trong khi phần lớn thời gian mỗi kết nối là nhàn rỗi. Máy chủ cần quản lý danh sách kết nối, gửi dữ liệu đến nhóm kết nối và phát hiện kết nối chết.

Trong hệ thống nhiều máy chủ, cần cơ chế để một sự kiện xảy ra ở một máy chủ được đẩy đến máy khách đang kết nối ở máy chủ khác. Cách phổ biến là dùng một hàng đợi thông điệp trung gian để các máy chủ đăng ký và nhận sự kiện.

### 5.4.7. RPC

Gọi thủ tục từ xa (remote procedure call, RPC) là mô hình trong đó chương trình gọi một hàm ở máy khác như thể gọi hàm cục bộ. Mô hình này che giấu chi tiết truyền thông, giúp code dễ đọc.

RPC cần thiết vì nó cho phép tổ chức hệ thống phân tán theo cách tự nhiên. Tuy nhiên nó cũng che giấu những khác biệt quan trọng giữa gọi cục bộ và gọi từ xa: độ trễ cao hơn nhiều bậc, có thể thất bại, có thể thực hiện nhiều lần và có thể không có thứ tự. Việc coi gọi từ xa như gọi cục bộ là nguồn gốc của nhiều lỗi thiết kế.

### 5.4.8. gRPC

gRPC là framework RPC hiện đại do Google phát triển, dùng HTTP/2 làm tầng vận chuyển và Protocol Buffers làm định dạng dữ liệu.

gRPC cung cấp định nghĩa dịch vụ bằng tệp mô tả, từ đó sinh code cho nhiều ngôn ngữ, giảm sai lệch giữa các bên. Nó hỗ trợ bốn kiểu gọi: một yêu cầu một phản hồi, một yêu cầu nhiều phản hồi, nhiều yêu cầu một phản hồi và nhiều yêu cầu nhiều phản hồi. Nhờ HTTP/2, nó có ghép kênh, nén tiêu đề và truyền song công.

Điểm mạnh của gRPC là hiệu năng và hợp đồng chặt chẽ. Điểm yếu là khó dùng trực tiếp từ trình duyệt và phụ thuộc vào HTTP/2, khiến nó kém linh hoạt hơn REST trong một số môi trường.

### 5.4.9. Message Queue

Hàng đợi thông điệp (message queue) là thành phần lưu trữ thông điệp để các thành phần khác lấy ra xử lý, tách rời bên gửi và bên nhận về thời gian và về tốc độ.

Hàng đợi cần thiết vì nó cho phép hệ thống chịu được tải đỉnh: bên gửi không bị chặn khi bên nhận chậm, và bên nhận có thể mở rộng thêm để theo kịp. Nó cũng tăng độ bền vì thông điệp được lưu cho đến khi xử lý xong.

Hai mô hình chính là hàng đợi, trong đó mỗi thông điệp được một bên nhận xử lý, và chủ đề, trong đó mỗi thông điệp được nhiều bên đăng ký nhận. Việc chọn mô hình phụ thuộc vào yêu cầu về phân phối công việc hay phát tán sự kiện.

### 5.4.10. Message Broker

Môi giới thông điệp (message broker) là phần mềm cung cấp hàng đợi và chủ đề cùng các tính năng quản lý như định tuyến, lưu trữ, xác nhận, thử lại và chết thư.

Các sản phẩm phổ biến gồm RabbitMQ theo mô hình hàng đợi với định tuyến linh hoạt, Kafka theo mô hình nhật ký phân tán phù hợp với lưu lượng lớn và phát lại, và NATS tập trung vào độ trễ thấp.

Một khía cạnh quan trọng là ngữ nghĩa giao nhận. Hệ thống có thể bảo đảm gửi tối đa một lần, ít nhất một lần hoặc đúng một lần. Ngữ nghĩa ít nhất một lần dễ hiện thực hơn nhưng đòi hỏi bên nhận xử lý trùng lặp, nên tính lũy đẳng của việc xử lý là yêu cầu thực tế.

### 5.4.11. Distributed Communication

Truyền thông phân tán là giao tiếp giữa các thành phần chạy trên nhiều máy. Đặc điểm căn bản là mọi cuộc gọi đều có thể thất bại, độ trễ không xác định và thứ tự không được bảo đảm.

Các vấn đề cần giải quyết gồm phát hiện lỗi, thử lại an toàn, duy trì tính nhất quán và xử lý trường hợp mạng bị phân chia. Định lý CAP mô tả sự đánh đổi: khi mạng bị phân chia, hệ thống phải chọn giữa tính nhất quán và tính sẵn sàng.

Một điểm thực tế là đồng hồ các máy không hoàn toàn đồng bộ. Không thể dựa vào dấu thời gian để xác định thứ tự sự kiện giữa các máy; cần dùng đồng hồ logic hoặc bộ đếm phiên bản.

### 5.4.12. Service-to-Service Communication

Giao tiếp giữa các dịch vụ là giao tiếp nội bộ trong hệ thống nhiều dịch vụ. Có hai cách tiếp cận chính: gọi trực tiếp qua mạng và giao tiếp qua trung gian.

Gọi trực tiếp, thường qua HTTP hoặc gRPC, đơn giản và cho phản hồi ngay, nhưng tạo ra phụ thuộc thời gian: nếu dịch vụ đích chậm, dịch vụ gọi cũng chậm. Cần có thời gian chờ, thử lại và cơ chế ngắt mạch (circuit breaker) để ngăn lỗi lan truyền.

Giao tiếp qua trung gian, dùng hàng đợi hoặc môi giới thông điệp, tách rời hai bên về thời gian và cho phép chịu tải đỉnh, nhưng làm phức tạp việc theo dõi luồng xử lý và không cho phản hồi ngay.

Một kỹ thuật quan trọng là ngắt mạch: khi tỷ lệ lỗi đến một dịch vụ vượt ngưỡng, hệ thống tạm thời ngừng gọi và trả về lỗi nhanh hoặc giá trị mặc định, cho dịch vụ đích thời gian hồi phục thay vì tiếp tục dồn tải.

## 5.5. Network Debugging

Các công cụ dưới đây giúp xác định sự cố nằm ở tầng nào và ở thành phần nào. Nguyên tắc chung là kiểm tra từ tầng thấp lên tầng cao: xác nhận kết nối vật lý, sau đó phân giải tên, sau đó kiểm tra đường đi, rồi kiểm tra cổng và cuối cùng là nội dung giao thức.

### 5.5.1. ping

`ping` gửi thông điệp yêu cầu phản hồi ICMP đến một địa chỉ và đo thời gian nhận phản hồi. Công cụ này kiểm tra kết nối ở tầng mạng và đo độ trễ khứ hồi cơ bản.

`ping` hữu ích để xác nhận máy đích có phản hồi và đo mức độ ổn định của độ trễ. Hạn chế là nhiều máy chủ và tường lửa chặn ICMP, nên không phản hồi không có nghĩa máy đích không hoạt động. Công cụ cũng không kiểm tra được cổng cụ thể.

### 5.5.2. traceroute

`traceroute` trên Unix và `tracert` trên Windows phát hiện đường đi của gói tin qua các router bằng cách gửi gói tin với giá trị thời gian sống tăng dần và ghi lại địa chỉ của router trả về thông điệp lỗi.

Công cụ này hữu ích để xác định gói tin dừng ở đâu khi không đến được đích, và để thấy độ trễ tích lũy qua từng chặng. Hạn chế là một số router không trả lời hoặc chặn ICMP, nên có thể thấy dấu hoa thị thay vì địa chỉ. Ngoài ra đường đi có thể khác nhau giữa các gói tin, nên kết quả chỉ là một mẫu.

### 5.5.3. nslookup

`nslookup` truy vấn hệ thống tên miền và hiển thị kết quả. Công cụ này dùng để kiểm tra phân giải tên, xác định địa chỉ IP của một tên miền và kiểm tra bản ghi của các loại khác nhau.

`nslookup` có sẵn trên cả Windows và Unix nhưng ở chế độ tương tác và định dạng đầu ra khác nhau. Nó hữu ích khi cần kiểm tra nhanh nhưng ít linh hoạt hơn `dig`.

### 5.5.4. dig

`dig` là công cụ truy vấn DNS mạnh mẽ trên Unix, cho phép chỉ định máy chủ tên cần hỏi, loại bản ghi cần lấy và xem chi tiết quá trình phân giải.

`dig` hữu ích để chẩn đoán vấn đề DNS, kiểm tra thời gian sống của bản ghi, xác minh cấu hình máy chủ tên và kiểm tra các bản ghi như TXT dùng cho xác minh tên miền. Công cụ hiển thị cả phần trả lời và phần thông tin bổ sung, giúp hiểu đầy đủ kết quả.

### 5.5.5. netstat

`netstat` hiển thị thông tin về kết nối mạng, bảng định tuyến và thống kê giao diện. Công cụ này hữu ích để xem các kết nối đang mở, trạng thái của chúng và tiến trình sở hữu.

Các ứng dụng chính gồm kiểm tra cổng nào đang lắng nghe, xem các kết nối trong trạng thái bất thường như nhiều CLOSE_WAIT hoặc TIME_WAIT, và kiểm tra bảng định tuyến. Trên các hệ thống Linux hiện đại, `netstat` được thay bằng `ss` vì hiệu năng tốt hơn.

### 5.5.6. ss

`ss` là công cụ thay thế `netstat` trên Linux, đọc thông tin trực tiếp từ nhân thay vì đọc các tệp trong `/proc`, nên nhanh hơn trên hệ thống có nhiều kết nối.

`ss` hỗ trợ lọc theo trạng thái, theo cổng và theo giao thức, và hiển thị thông tin chi tiết về bộ đệm và cửa sổ khi dùng tùy chọn mở rộng. Công cụ này hữu ích để chẩn đoán vấn đề liên quan đến nhiều kết nối, chẳng hạn phát hiện rò rỉ kết nối.

### 5.5.7. curl

`curl` là công cụ truyền dữ liệu qua nhiều giao thức, phổ biến nhất là HTTP và HTTPS. Công cụ này dùng để kiểm tra API, xem chi tiết yêu cầu và phản hồi, đo thời gian từng giai đoạn và kiểm tra cấu hình TLS.

Các tùy chọn hữu ích gồm hiển thị tiêu đề phản hồi, hiển thị chi tiết quá trình kết nối, đo thời gian phân giải tên và thiết lập kết nối, và kiểm tra chứng chỉ. Công cụ này cho phép tách biệt vấn đề của ứng dụng với vấn đề của mạng: nếu `curl` hoạt động mà ứng dụng không, vấn đề thường nằm ở code ứng dụng.

### 5.5.8. tcpdump

`tcpdump` bắt và hiển thị gói tin trên giao diện mạng. Công cụ này dùng để phân tích chi tiết lưu lượng, kiểm tra xem gói tin có được gửi và nhận hay không, và xác minh nội dung giao thức.

`tcpdump` hỗ trợ biểu thức lọc mạnh mẽ theo địa chỉ, cổng và giao thức, cho phép tập trung vào lưu lượng quan tâm. Công cụ có thể ghi ra tệp để phân tích sau bằng Wireshark.

Một hạn chế cần lưu ý là trên máy có tính năng giảm tải cho card mạng, gói tin bắt được có thể khác với gói tin thực trên dây, đặc biệt về checksum và kích thước. Ngoài ra, việc bắt gói tin có thể bị hạn chế bởi quyền và bởi chính sách bảo mật.

### 5.5.9. Wireshark

Wireshark là công cụ phân tích giao thức có giao diện đồ họa, hiển thị gói tin đã giải mã theo từng tầng và hỗ trợ lọc, tìm kiếm và theo dõi luồng.

Công cụ này hữu ích để hiểu chi tiết một giao thức cụ thể, kiểm tra bắt tay, phát hiện truyền lại và phân tích nội dung. Khả năng theo dõi luồng (follow stream) cho phép xem toàn bộ cuộc trao đổi dưới dạng văn bản hoặc dữ liệu.

Một lưu ý quan trọng là dữ liệu bắt được có thể chứa thông tin nhạy cảm. Cần xử lý tệp bắt gói tin như dữ liệu mật, và lưu ý rằng lưu lượng đã mã hóa bằng TLS chỉ hiển thị nội dung nếu có khóa.

# References

1. IETF. RFC 791: Internet Protocol. <https://www.rfc-editor.org/rfc/rfc791>
2. IETF. RFC 8200: Internet Protocol, Version 6 (IPv6) Specification. <https://www.rfc-editor.org/rfc/rfc8200>
3. IETF. RFC 9293: Transmission Control Protocol (TCP). <https://www.rfc-editor.org/rfc/rfc9293>
4. IETF. RFC 768: User Datagram Protocol. <https://www.rfc-editor.org/rfc/rfc768>
5. IETF. RFC 9000: QUIC: A UDP-Based Multiplexed and Secure Transport. <https://www.rfc-editor.org/rfc/rfc9000>
6. IETF. RFC 9001: Using TLS to Secure QUIC. <https://www.rfc-editor.org/rfc/rfc9001>
7. IETF. RFC 9002: QUIC Loss Detection and Congestion Control. <https://www.rfc-editor.org/rfc/rfc9002>
8. IETF. RFC 9110: HTTP Semantics. <https://www.rfc-editor.org/rfc/rfc9110>
9. IETF. RFC 9111: HTTP Caching. <https://www.rfc-editor.org/rfc/rfc9111>
10. IETF. RFC 9112: HTTP/1.1. <https://www.rfc-editor.org/rfc/rfc9112>
11. IETF. RFC 9113: HTTP/2. <https://www.rfc-editor.org/rfc/rfc9113>
12. IETF. RFC 9114: HTTP/3. <https://www.rfc-editor.org/rfc/rfc9114>
13. IETF. RFC 6455: The WebSocket Protocol. <https://www.rfc-editor.org/rfc/rfc6455>
14. IETF. RFC 8446: The Transport Layer Security (TLS) Protocol Version 1.3. <https://www.rfc-editor.org/rfc/rfc8446>
15. IETF. RFC 5246: The Transport Layer Security (TLS) Protocol Version 1.2. <https://www.rfc-editor.org/rfc/rfc5246>
16. IETF. RFC 1034: Domain Names: Concepts and Facilities. <https://www.rfc-editor.org/rfc/rfc1034>
17. IETF. RFC 1035: Domain Names: Implementation and Specification. <https://www.rfc-editor.org/rfc/rfc1035>
18. IETF. RFC 2131: Dynamic Host Configuration Protocol. <https://www.rfc-editor.org/rfc/rfc2131>
19. IETF. RFC 8415: Dynamic Host Configuration Protocol for IPv6 (DHCPv6). <https://www.rfc-editor.org/rfc/rfc8415>
20. IETF. RFC 1918: Address Allocation for Private Internets. <https://www.rfc-editor.org/rfc/rfc1918>
21. IETF. RFC 1519: Classless Inter-Domain Routing (CIDR). <https://www.rfc-editor.org/rfc/rfc1519>
22. IETF. RFC 826: An Ethernet Address Resolution Protocol. <https://www.rfc-editor.org/rfc/rfc826>
23. IETF. RFC 3022: Traditional IP Network Address Translator. <https://www.rfc-editor.org/rfc/rfc3022>
24. IETF. RFC 6298: Computing TCP's Retransmission Timer. <https://www.rfc-editor.org/rfc/rfc6298>
25. IETF. RFC 5681: TCP Congestion Control. <https://www.rfc-editor.org/rfc/rfc5681>
26. IETF. RFC 2018: TCP Selective Acknowledgment Options. <https://www.rfc-editor.org/rfc/rfc2018>
27. IETF. RFC 7323: TCP Extensions for High Performance. <https://www.rfc-editor.org/rfc/rfc7323>
28. IETF. RFC 6528: Defending against Sequence Number Attacks. <https://www.rfc-editor.org/rfc/rfc6528>
29. IETF. RFC 1122: Requirements for Internet Hosts — Communication Layers. <https://www.rfc-editor.org/rfc/rfc1122>
30. IETF. RFC 1191: Path MTU Discovery. <https://www.rfc-editor.org/rfc/rfc1191>
31. IETF. RFC 3021: Using 31-Bit Prefixes on IPv4 Point-to-Point Links. <https://www.rfc-editor.org/rfc/rfc3021>
32. IETF. RFC 6265: HTTP State Management Mechanism. <https://www.rfc-editor.org/rfc/rfc6265>
33. IETF. RFC 7541: HPACK: Header Compression for HTTP/2. <https://www.rfc-editor.org/rfc/rfc7541>
34. IETF. RFC 9204: QPACK: Field Compression for HTTP/3. <https://www.rfc-editor.org/rfc/rfc9204>
35. IETF. RFC 5321: Simple Mail Transfer Protocol. <https://www.rfc-editor.org/rfc/rfc5321>
36. IETF. RFC 9051: Internet Message Access Protocol (IMAP) — Version 4rev2. <https://www.rfc-editor.org/rfc/rfc9051>
37. IETF. RFC 959: File Transfer Protocol. <https://www.rfc-editor.org/rfc/rfc959>
38. IETF. RFC 4251: The Secure Shell (SSH) Protocol Architecture. <https://www.rfc-editor.org/rfc/rfc4251>
39. IETF. RFC 5905: Network Time Protocol Version 4. <https://www.rfc-editor.org/rfc/rfc5905>
40. IETF. RFC 7858: Specification for DNS over Transport Layer Security. <https://www.rfc-editor.org/rfc/rfc7858>
41. IETF. RFC 8484: DNS Queries over HTTPS. <https://www.rfc-editor.org/rfc/rfc8484>
42. IETF. RFC 9250: DNS over Dedicated QUIC Connections. <https://www.rfc-editor.org/rfc/rfc9250>
43. OASIS. MQTT Version 5.0 Specification. <https://docs.oasis-open.org/mqtt/mqtt/v5.0/mqtt-v5.0.html>
44. ISO/IEC. ISO/IEC 7498-1: Information technology — Open Systems Interconnection — Basic Reference Model. <https://www.iso.org/standard/20269.html>
45. IEEE. IEEE 802.3 Ethernet Standard. <https://standards.ieee.org/ieee/802.3/>
46. IEEE. IEEE 802.11 Wireless LAN Standard. <https://standards.ieee.org/ieee/802.11/>
47. Linux man-pages project. socket(2), bind(2), listen(2), accept(2), connect(2), send(2), recv(2), sendto(2), recvfrom(2), shutdown(2), close(2), select(2), poll(2), epoll(7). <https://man7.org/linux/man-pages/>
48. Microsoft. Winsock Reference. <https://learn.microsoft.com/windows/win32/winsock/winsock-reference>
49. Microsoft. Input/Output Completion Ports. <https://learn.microsoft.com/windows/win32/fileio/i-o-completion-ports>
50. Kurose, J. F., and Ross, K. W. Computer Networking: A Top-Down Approach. Pearson.
51. Tanenbaum, A. S., and Wetherall, D. J. Computer Networks. Pearson.
52. Stevens, W. R. TCP/IP Illustrated, Volume 1: The Protocols. Addison-Wesley.
53. Stevens, W. R., Fenner, B., and Rudoff, A. M. UNIX Network Programming, Volume 1: The Sockets Networking API. Addison-Wesley.
54. IETF. RFC 1945: Hypertext Transfer Protocol — HTTP/1.0. <https://www.rfc-editor.org/rfc/rfc1945>
55. IETF. RFC 8201: Path MTU Discovery for IP version 6. <https://www.rfc-editor.org/rfc/rfc8201>
56. IETF. RFC 4254: The Secure Shell (SSH) Connection Protocol. <https://www.rfc-editor.org/rfc/rfc4254>
57. IETF. RFC 793: Transmission Control Protocol. <https://www.rfc-editor.org/rfc/rfc793>

