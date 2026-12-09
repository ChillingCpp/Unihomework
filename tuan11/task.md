# TASK: Viết tài liệu lý thuyết chuyên sâu về Network Programming

## 1. Mục tiêu

Hãy nghiên cứu và viết một tài liệu tổng hợp về **Network Programming (Kỹ thuật lập trình mạng)** bằng tiếng Việt.

Tài liệu phải giúp người đọc hiểu được:
- Mạng máy tính hoạt động như thế nào.
- Các giao thức mạng hoạt động như thế nào.
- Các thành phần và cơ chế đứng sau quá trình giao tiếp giữa các chương trình.
- Những kỹ thuật lập trình mạng phổ biến.
- Các kiến trúc và phương pháp thường được sử dụng để xây dựng Network Server và Backend System.

Đối tượng đọc là người đã có nền tảng lập trình C++, hiểu lập trình cơ bản và cấu trúc dữ liệu, nhưng chưa nghiên cứu chuyên sâu về mạng máy tính.

**Định hướng chính: Tập trung vào lý thuyết, nguyên lý và cơ chế hoạt động. Không biến tài liệu thành hướng dẫn xây dựng project hoặc giáo trình dạy API.**

## 2. Phạm vi nội dung

Chia tài liệu thành 5 giai đoạn.

# GIAI ĐOẠN 1: COMPUTER NETWORKING FUNDAMENTALS

Đây là phần nền tảng quan trọng nhất. Phải giải thích kỹ các khái niệm, cơ chế và mối quan hệ giữa các thành phần.

### 1.1. Tổng quan về mạng máy tính

- Computer Networking là gì?
- Mục đích của mạng máy tính.
- Client-Server Architecture.
- Peer-to-Peer Architecture.
- Network Topology.
- LAN, WAN, MAN, Internet.
- Public Network và Private Network.

### 1.2. Network Architecture

- OSI Model.
- TCP/IP Model.
- Chức năng của từng tầng.
- So sánh OSI và TCP/IP.
- Encapsulation và Decapsulation.
- Quan hệ giữa các tầng.
- Data Flow giữa hai ứng dụng thông qua mạng.

### 1.3. Network Addressing

- MAC Address.
- IP Address.
- IPv4 và IPv6.
- Public IP và Private IP.
- Subnet Mask.
- CIDR.
- Network Address và Broadcast Address.
- Default Gateway.
- Port Number.
- Socket Address.

Phải giải thích sự khác nhau giữa MAC Address, IP Address và Port Number.

### 1.4. Network Infrastructure

- Network Interface Card.
- Switch.
- Router.
- Gateway.
- Modem.
- Firewall.
- Access Point.
- Network Interface.

Giải thích vai trò của từng thành phần trong quá trình truyền dữ liệu.

### 1.5. Network Communication Mechanisms

- Packet Switching.
- Circuit Switching.
- Routing.
- Forwarding.
- ARP.
- NAT.
- DHCP.
- DNS.
- MTU.
- Fragmentation.
- Packet và Frame.

Phải giải thích quá trình một gói tin di chuyển từ máy nguồn đến máy đích, bao gồm vai trò của router, switch và gateway.

### 1.6. Các vấn đề cơ bản trong truyền dữ liệu

- Latency.
- Bandwidth.
- Throughput.
- Jitter.
- Packet Loss.
- Network Congestion.
- Transmission Delay.
- Propagation Delay.

Phân biệt rõ các khái niệm và giải thích ảnh hưởng của chúng đến ứng dụng.

# GIAI ĐOẠN 2: NETWORK PROTOCOLS

Đây là phần trọng tâm thứ hai. Cần giải thích sâu nguyên lý hoạt động của các giao thức, đặc biệt là TCP, UDP và HTTP.

### 2.1. Tổng quan về Network Protocol

- Protocol là gì?
- Tại sao cần Network Protocol?
- Protocol Specification.
- Protocol Stack.
- Protocol Header và Payload.
- Control Information và Data Information.
- Quan hệ giữa các giao thức.

### 2.2. TCP (Transmission Control Protocol)

Các nội dung cần nghiên cứu:

- TCP là gì?
- Đặc điểm của TCP.
- Connection-oriented Communication.
- TCP Three-way Handshake.
- TCP Connection Establishment.
- TCP Connection Termination.
- TCP State Machine.
- Sequence Number.
- Acknowledgment Number.
- Retransmission.
- Timeout.
- Sliding Window.
- Flow Control.
- Congestion Control.
- TCP Receive Window.
- TCP Send Window.
- TCP Buffer.
- Reliable Data Transmission.
- Ordered Byte Stream.
- TCP Keep-Alive.
- TCP Half-close.
- TIME_WAIT.

Phải giải thích được:
- Tại sao TCP cần thiết lập kết nối?
- TCP đảm bảo độ tin cậy bằng cách nào?
- TCP xử lý packet bị mất như thế nào?
- TCP đảm bảo thứ tự dữ liệu như thế nào?
- Flow Control khác Congestion Control như thế nào?
- Tại sao TCP được xem là Byte Stream thay vì Message-oriented Protocol?
- Tại sao một lần send không tương ứng với một lần recv?

Có thể sử dụng sơ đồ Mermaid Sequence Diagram và State Diagram để giải thích.

### 2.3. UDP (User Datagram Protocol)

Các nội dung:

- UDP là gì?
- Connectionless Communication.
- UDP Datagram.
- UDP Header.
- UDP Checksum.
- Đặc điểm và giới hạn của UDP.
- UDP có đảm bảo thứ tự dữ liệu không?
- UDP có đảm bảo giao nhận không?
- UDP Broadcast và Multicast.
- Các trường hợp sử dụng UDP.

Phân tích tại sao UDP vẫn được sử dụng rộng rãi dù không cung cấp những cơ chế đảm bảo giao nhận như TCP.

### 2.4. So sánh TCP và UDP

Tạo bảng so sánh theo các tiêu chí:

- Connection.
- Reliability.
- Ordering.
- Flow Control.
- Congestion Control.
- Data Transmission Model.
- Header Overhead.
- Latency.
- Use Cases.

Phân tích trường hợp nào nên sử dụng TCP và trường hợp nào nên sử dụng UDP.

### 2.5. QUIC

- QUIC là gì?
- Tại sao QUIC được phát triển?
- QUIC sử dụng UDP như thế nào?
- QUIC Connection.
- QUIC Streams.
- TLS 1.3 Integration.
- Connection Migration.
- So sánh QUIC và TCP.
- Vai trò của QUIC trong HTTP/3.

Không được nhầm lẫn QUIC với UDP. Phải giải thích rõ QUIC triển khai các cơ chế truyền tải đáng tin cậy ở tầng trên UDP như thế nào.

### 2.6. HTTP và HTTPS

Nghiên cứu:

- HTTP là gì?
- Request và Response.
- HTTP Message Structure.
- HTTP Method.
- HTTP Status Code.
- HTTP Header.
- HTTP Body.
- Stateless Protocol.
- Cookies.
- Session.
- HTTP Persistent Connection.
- Keep-Alive.
- HTTP/1.0.
- HTTP/1.1.
- HTTP/2.
- HTTP/3.
- HTTPS.
- TLS.

So sánh HTTP/1.1, HTTP/2 và HTTP/3 bằng bảng.

Giải thích:
- Tại sao HTTP được xây dựng trên TCP ở các phiên bản đầu?
- HTTP/2 giải quyết vấn đề gì?
- HTTP/3 khác HTTP/2 như thế nào?
- HTTPS khác HTTP ở điểm nào?
- TLS bảo vệ dữ liệu như thế nào?

### 2.7. WebSocket

- WebSocket là gì?
- Mục đích sử dụng.
- WebSocket Handshake.
- HTTP Upgrade.
- Full-duplex Communication.
- WebSocket Frame.
- WebSocket Connection Lifecycle.
- So sánh WebSocket và HTTP.
- Các trường hợp sử dụng WebSocket.

### 2.8. Các giao thức ứng dụng khác

Giới thiệu ngắn gọn:

- DNS.
- DHCP.
- SMTP.
- IMAP.
- FTP.
- SSH.
- MQTT.
- NTP.

Với mỗi giao thức, trình bày mục đích, nguyên lý cơ bản và trường hợp sử dụng. Không cần phân tích sâu như TCP và HTTP.

# GIAI ĐOẠN 3: SOCKET PROGRAMMING

Phần này chỉ giới thiệu lý thuyết ở mức tổng quan, không cần triển khai chương trình hoàn chỉnh.

### Nội dung

- Socket là gì?
- Socket API.
- TCP Socket và UDP Socket.
- Client Socket và Server Socket.
- Socket Address.
- Socket Lifecycle.
- Blocking Socket.
- Non-blocking Socket.
- Blocking I/O.
- Non-blocking I/O.
- Send và Receive.
- Partial Send và Partial Receive.
- Socket Buffer.
- Socket Options.
- Connection Management.
- Graceful Shutdown.

Giới thiệu các API phổ biến:

| API | Chức năng |
|---|---|
| socket() | Tạo socket |
| bind() | Gắn socket với địa chỉ và port |
| listen() | Đưa TCP socket vào trạng thái chờ kết nối |
| accept() | Chấp nhận kết nối đến |
| connect() | Yêu cầu thiết lập kết nối |
| send() | Gửi dữ liệu |
| recv() | Nhận dữ liệu |
| sendto() | Gửi UDP datagram |
| recvfrom() | Nhận UDP datagram |
| shutdown() | Đóng một hoặc cả hai chiều giao tiếp |
| close() | Đóng socket trên POSIX |

Có thể đưa một đoạn code C++ ngắn để minh họa thứ tự hoạt động của TCP Client và Server. Không cần viết chương trình hoàn chỉnh.

# GIAI ĐOẠN 4: CONCURRENT AND ASYNCHRONOUS NETWORK PROGRAMMING

Chỉ giới thiệu lý thuyết và so sánh các kỹ thuật.

### 4.1. Concurrent Network Programming

- Concurrency là gì?
- Parallelism là gì?
- Multi-threading.
- Multi-processing.
- Thread per Connection.
- Thread Pool.
- Producer-Consumer.
- Race Condition.
- Synchronization.

### 4.2. I/O Models

- Blocking I/O.
- Non-blocking I/O.
- I/O Multiplexing.
- Signal-driven I/O.
- Asynchronous I/O.

### 4.3. I/O Multiplexing

Giới thiệu:

- select().
- poll().
- epoll.
- kqueue.
- IOCP.

Giải thích vai trò, nguyên lý hoạt động cơ bản và sự khác nhau giữa chúng.

### 4.4. Event-driven Architecture

- Event Loop.
- Event-driven Programming.
- Reactor Pattern.
- Proactor Pattern.
- Asynchronous Programming.

### 4.5. Comparison

Tạo bảng so sánh:

- Thread per Connection.
- Thread Pool.
- I/O Multiplexing.
- Event-driven Architecture.
- Asynchronous I/O.

Các tiêu chí:
- Cách xử lý kết nối.
- Mức độ sử dụng thread.
- Resource Overhead.
- Scalability.
- Complexity.
- Ưu điểm.
- Nhược điểm.
- Trường hợp sử dụng.

# GIAI ĐOẠN 5: NETWORK ENGINEERING AND BACKEND

Đây là phần mở rộng, giới thiệu các kỹ thuật được sử dụng trong hệ thống thực tế.

### 5.1. Reliability

- Timeout.
- Retry.
- Exponential Backoff.
- Jitter.
- Heartbeat.
- Reconnection.
- Idempotency.
- Duplicate Request.
- Request Ordering.
- Graceful Degradation.

### 5.2. Performance

- Connection Pooling.
- Keep-Alive.
- Backpressure.
- Rate Limiting.
- Load Balancing.
- Latency Optimization.
- Throughput Optimization.
- Resource Management.

### 5.3. Network Security

- TLS.
- Encryption.
- Hashing.
- Digital Certificate.
- Certificate Authority.
- Authentication.
- Authorization.
- Man-in-the-Middle Attack.
- Replay Attack.
- DoS và DDoS.
- Firewall.

### 5.4. Backend Network Architecture

- HTTP Server.
- Reverse Proxy.
- Forward Proxy.
- Load Balancer.
- API Gateway.
- WebSocket Server.
- RPC.
- gRPC.
- Message Queue.
- Message Broker.
- Distributed Communication.
- Service-to-Service Communication.

### 5.5. Network Debugging

Giới thiệu các công cụ:

- ping.
- traceroute.
- nslookup.
- dig.
- netstat.
- ss.
- curl.
- tcpdump.
- Wireshark.

Với mỗi công cụ, giải thích chức năng và trường hợp sử dụng.

---

## 3. Yêu cầu về chiều sâu nội dung

Phân bổ mức độ chi tiết như sau:

| Giai đoạn | Độ sâu yêu cầu | Hình thức |
|---|---|---|
| 1. Computer Networking | Rất sâu | Lý thuyết, cơ chế, sơ đồ |
| 2. Network Protocols | Rất sâu | Lý thuyết, cơ chế, so sánh |
| 3. Socket Programming | Trung bình | Tổng quan, API, code ngắn |
| 4. Concurrent Networking | Tổng quan | Lý thuyết, bảng so sánh |
| 5. Network Engineering | Tổng quan | Khái niệm, ứng dụng, bảng so sánh |

Không được phân bổ nội dung đồng đều giữa năm giai đoạn.

Giai đoạn 1 và 2 phải chiếm phần lớn dung lượng tài liệu.

## 4. Quy chuẩn văn phong

Đây là yêu cầu bắt buộc.

### Ngôn ngữ

- Toàn bộ nội dung giải thích phải sử dụng tiếng Việt.
- Thuật ngữ kỹ thuật tiếng Anh được giữ lại trong ngoặc đơn khi xuất hiện lần đầu.
- Sau lần đầu tiên, có thể sử dụng thuật ngữ tiếng Anh hoặc tiếng Việt nhất quán.
- Không dịch máy móc các thuật ngữ kỹ thuật làm sai ý nghĩa.

### Ngữ pháp và câu văn

- Sử dụng câu văn tiếng Việt hoàn chỉnh, có đầy đủ chủ ngữ và vị ngữ khi phù hợp.
- Không sử dụng câu rút gọn.
- Không viết những dòng chỉ chứa các cụm từ rời rạc thay cho phần giải thích.
- Không lạm dụng bullet point để thay thế các đoạn văn giải thích.
- Không viết theo kiểu ghi chú cá nhân.
- Không sử dụng văn phong hội thoại.
- Không dùng những câu cảm thán hoặc lời dẫn không cần thiết.
- Mỗi đoạn văn phải truyền tải một ý rõ ràng và có sự liên kết với đoạn trước.

Ví dụ không đạt:

"TCP là giao thức hướng kết nối. Đảm bảo thứ tự. Có retransmission. Sử dụng ACK."

Ví dụ đạt:

"TCP là giao thức truyền tải hướng kết nối (connection-oriented), trong đó hai đầu giao tiếp phải thiết lập kết nối trước khi trao đổi dữ liệu. Giao thức này sử dụng số thứ tự (sequence number), thông điệp xác nhận (acknowledgment) và cơ chế truyền lại (retransmission) để hỗ trợ truyền dữ liệu đáng tin cậy và bảo toàn thứ tự byte."

### Cách giải thích

Với mỗi khái niệm quan trọng, cần trình bày theo trình tự:

1. Khái niệm là gì?
2. Vấn đề nào khiến khái niệm đó cần thiết?
3. Cơ chế hoạt động như thế nào?
4. Nó liên quan đến những thành phần nào?
5. Ví dụ thực tế hoặc tình huống minh họa.
6. Ưu điểm, giới hạn và trường hợp sử dụng.

Không cần áp dụng cứng nhắc sáu mục cho mọi khái niệm nhỏ.

## 5. Code C++

Chỉ sử dụng code C++ khi nó giúp minh họa một cơ chế hoặc khái niệm.

Yêu cầu:

- Code ngắn, đơn giản và tập trung vào một vấn đề.
- Không viết nguyên source code của một ứng dụng mạng phức tạp.
- Không xây dựng project hoàn chỉnh.
- Có chú thích giải thích những dòng quan trọng.
- Giải thích rõ đoạn code minh họa điều gì và những gì nó chưa xử lý.
- Phân biệt rõ API thuộc POSIX hay Windows.

Ví dụ có thể sử dụng:

- Minh họa socket().
- Minh họa bind(), listen(), accept().
- Minh họa connect().
- Minh họa send() và recv().
- Minh họa partial receive.
- Minh họa blocking và non-blocking.

Không cần code cho mọi nội dung.

## 6. Sơ đồ và bảng so sánh

Sử dụng Mermaid khi cần minh họa:

- OSI và TCP/IP.
- Encapsulation và Decapsulation.
- TCP Three-way Handshake.
- TCP Connection Termination.
- TCP State Machine.
- HTTP Request/Response.
- WebSocket Handshake.
- Socket Client-Server Lifecycle.
- Event Loop.

Sử dụng bảng Markdown để so sánh những khái niệm có liên quan.

Các bảng cần có tiêu chí so sánh rõ ràng và giải thích ý nghĩa của những điểm khác biệt quan trọng. Không tạo bảng chỉ để liệt kê lại định nghĩa.

## 7. Nguồn tham khảo và độ chính xác

Ưu tiên các nguồn:

1. RFC của IETF.
2. Linux man-pages.
3. Microsoft Winsock Documentation.
4. Tài liệu chính thức của các giao thức.
5. Sách chuyên ngành về Computer Networking.
6. Tài liệu kỹ thuật có uy tín.

Các thông tin về cơ chế giao thức phải được đối chiếu với tài liệu chuẩn khi có thể.

Không được:
- Tự tạo ra thông số kỹ thuật.
- Nhầm lẫn hành vi của một hệ điều hành với quy định của giao thức.
- Nhầm lẫn TCP với HTTP hoặc UDP với QUIC.
- Đưa ra nhận định tuyệt đối khi thực tế phụ thuộc implementation.
- Sử dụng nguồn không đáng tin cậy làm căn cứ duy nhất cho một nhận định quan trọng.

Đặt nguồn tham khảo ngay sau phần nội dung liên quan hoặc tập trung trong mục References ở cuối tài liệu. Sử dụng liên kết trực tiếp đến nguồn gốc khi có thể.

## 8. Yêu cầu về cấu trúc file

Toàn bộ tài liệu phải nằm trong duy nhất một file:

```text
network-programming.md
```

Không tạo các file Markdown riêng cho từng chương.

Không tạo thêm README, glossary, roadmap hoặc appendix riêng.

Cấu trúc bên trong file:

```text
# Network Programming

## Table of Contents

# PART I: Computer Networking Fundamentals

# PART II: Network Protocols

# PART III: Socket Programming

# PART IV: Concurrent and Asynchronous Network Programming

# PART V: Network Engineering and Backend

# References
```

Sử dụng heading Markdown phân cấp hợp lý.

Mục lục phải phản ánh đầy đủ các chương và mục con.

Có thể sử dụng anchor link nội bộ để điều hướng giữa các chương.

## 9. Quy trình thực hiện

1. Nghiên cứu và thu thập nguồn tham khảo cho toàn bộ phạm vi.
2. Xây dựng cấu trúc chi tiết cho tài liệu.
3. Viết Giai đoạn 1 với độ sâu cao.
4. Viết Giai đoạn 2 với độ sâu cao.
5. Viết Giai đoạn 3, 4 và 5 ở mức tổng quan.
6. Kiểm tra tính chính xác và tính nhất quán giữa các chương.
7. Kiểm tra ngữ pháp, câu cú và văn phong tiếng Việt.
8. Hoàn thiện mục lục và References.
9. Đọc lại toàn bộ file để phát hiện nội dung trùng lặp, thiếu giải thích hoặc mâu thuẫn.

Agent được phép thực hiện lần lượt các giai đoạn và cập nhật cùng một file. Không được chia tài liệu thành nhiều file.

## 10. Tiêu chí nghiệm thu

Tài liệu chỉ được xem là hoàn thành khi:

- Toàn bộ năm giai đoạn đều được trình bày.
- Giai đoạn 1 và 2 có chiều sâu lý thuyết rõ ràng.
- Giai đoạn 3, 4 và 5 được giới thiệu đầy đủ nhưng không mở rộng quá mức.
- Các cơ chế quan trọng được giải thích bằng nguyên lý hoạt động.
- Có sơ đồ và bảng so sánh ở những vị trí phù hợp.
- Code C++ chỉ đóng vai trò minh họa, không làm tài liệu trở thành hướng dẫn thực hành.
- Toàn bộ nội dung nằm trong một file Markdown duy nhất.
- Văn phong tiếng Việt hoàn chỉnh, chuẩn ngữ pháp và nhất quán.
- Không sử dụng câu rút gọn hoặc những đoạn ghi chú rời rạc thay cho lời giải thích.
- Các thông tin kỹ thuật quan trọng có nguồn tham khảo đáng tin cậy.

**Kết quả cuối cùng:** Một tài liệu Network Programming bằng tiếng Việt, có chiều sâu về lý thuyết nền tảng và giao thức mạng, đồng thời cung cấp cái nhìn tổng quan về các kỹ thuật lập trình mạng và ứng dụng trong Backend Engineering.