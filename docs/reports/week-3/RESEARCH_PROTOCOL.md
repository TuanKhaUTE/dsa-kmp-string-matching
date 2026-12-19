# Week 3 Phase 2 — Protocol tái lập nghiên cứu

Ngày lập 17/12/2026 UTC. Phase 2 chỉ thực hiện exact matching. Phase 3 và báo cáo nộp cuối tuần nằm ngoài phạm vi này.

## Nguồn và đối chiếu

- Ora Amir, Amihood Amir, Aviezri Fraenkel và David Sarne, [On the Practical Power of Automata in Pattern Matching](https://doi.org/10.1007/s42979-024-02679-7), SN Computer Science 5, 400 (2024), mục Our Experiments và Table 1.
- [Source do bài báo liên kết](https://github.com/Ora70/Automaton-algorithm-for-pattern-matching) dùng C++, `vector<size_t>`, `Algorithm<false>` và `naive<false>`. `main.cpp` đo Naive rồi KMP bằng high_resolution_clock, tính cả khởi tạo thuật toán, reserve output trước timer. Source công khai nhận đường dẫn input qua CSV và đọc số từ file. Repository này không chứa script Python sinh dữ liệu trong cây file quan sát được.
- Bài báo nêu 600 test và chỉ 3 lần KMP nhanh hơn Naive trong exact matching. Table 3 tổng hợp trung bình 10 test cho mỗi cặp tham số, Table 4 dùng phân bố khác. Audit ngày 19/12 đối chiếu lại bài gốc. Đây là claim thực nghiệm trên máy và implementation của tác giả.
- Text cuối dài 1.000.000 symbol, 6 độ dài pattern 32–1024 và 10 alphabet từ 2 đến 320 theo bảng bên dưới. Tác giả sinh text đều ngẫu nhiên bằng Python, chèn 100 bản sao pattern tại chỉ số ngẫu nhiên đã sắp xếp rồi dịch các chỉ số còn lại theo độ dài pattern để tránh chồng lấp. Có thêm biến thể phân bố cuối text trong bài, Phase 2 này dùng phân bố đều.

| Tham số | Giá trị |
|---|---|
| Pattern | 32, 64, 128, 256, 512, 1024 |
| Alphabet | 2, 4, 6, 8, 10, 20, 40, 80, 160, 320 |
| Inputs | 10 seed độc lập mỗi cặp, tổng 600 |
| Đo | 1 warm-up và 9 lượt/thuật toán/input, xoay thứ tự từng lượt |

## Thiết kế tái lập có điều chỉnh

Sinh pattern và nền dài `n - 100*m` bằng PRNG xác định, chọn 100 vị trí chèn phân biệt trên nền, sắp xếp rồi chèn theo thứ tự. Nhờ vậy text cuối đúng n và 100 đoạn chèn không chồng lấp. Có thể có match tự nhiên hoặc overlap ngoài các đoạn chèn, nên số match được tính bằng oracle và lưu thực tế. Mỗi case dùng cùng text/pattern cho ba thuật toán. Seed, vị trí chèn và checksum symbol little-endian được lưu trong manifest.

Kernel dùng `uint16_t` cho mọi alphabet. PRNG, biểu diễn 16 bit, thuật toán KMP/Rabin–Karp, phần cấp phát output trong timer, thứ tự xoay vòng và số lượt đo khác tác giả. Timer steady_clock bao gồm preprocessing và tạo kết quả. Sinh dữ liệu, oracle, kiểm tra và I/O nằm ngoài timer. Diagnostics Rabin–Karp được thu riêng. Median 9 lượt là chỉ số chính. Mean 9 lượt theo case và mean của 10 case theo tổ hợp hỗ trợ đối chiếu với cách tổng hợp của paper. Không có kỳ vọng phải đạt đúng 3/600.

Lưu raw, summary, manifest, metadata, diagnostics và kiểm tra lại toàn bộ ma trận. Định danh input bằng FNV-1a 64-bit, không dùng như hash mật mã. Phân tích chỉ áp dụng cho dữ liệu và môi trường được đo.
