# Ôn tập teach-back Week 3

Tài liệu ôn tập do Codex chuẩn bị. Em dùng ví dụ để tự vẽ bảng, giải thích lại và ghi phần xác nhận cá nhân riêng khi đã thực hiện. Các bảng dưới đây là ví dụ tham khảo do công cụ tính.

## Before và After

KMP giữ `matched` là số symbol đầu pattern đang khớp với đoạn cuối của text đã đọc. Khi gặp symbol khác, LPS cho biết độ dài prefix ngắn hơn còn khớp. Sau một match, thuật toán ghi vị trí rồi dùng LPS để tìm cả match chồng lấn.

Before kiểm tra khác nhau trong `while`, sau đó kiểm tra bằng nhau trong `if`. Nếu `matched > 0` và cặp symbol bằng nhau, hai biểu thức có thể kiểm tra cùng một cặp. After dùng một phép so sánh trong mỗi lần thử. Khi lệch, nó lùi theo LPS rồi thử lại cùng symbol text.

## Trace có nhiều lần lùi

Text `abababxababaca`, pattern `ababaca`, LPS `[0,0,1,2,3,0,1]`. Cột trạng thái ghi độ dài prefix sau khi xử lý symbol.

| Index | Symbol | Lần thử và fallback | matched sau bước | Match |
|---:|:---:|---|---:|---|
| 0 | a | a khớp | 1 | |
| 1 | b | b khớp | 2 | |
| 2 | a | a khớp | 3 | |
| 3 | b | b khớp | 4 | |
| 4 | a | a khớp | 5 | |
| 5 | b | chờ c, lùi 5 → 3, b khớp | 4 | |
| 6 | x | chờ a, lùi 4 → 2 → 0, vẫn lệch | 0 | |
| 7 | a | a khớp | 1 | |
| 8 | b | b khớp | 2 | |
| 9 | a | a khớp | 3 | |
| 10 | b | b khớp | 4 | |
| 11 | a | a khớp | 5 | |
| 12 | c | c khớp | 6 | |
| 13 | a | a khớp, reset về LPS[6] | 1 | 7 |

## Trace overlap

Text `aaaaa`, pattern `aaa`, LPS `[0,1,2]`.

| Index | matched trước | matched sau khi khớp | Reset | Match |
|---:|---:|---:|---:|---:|
| 0 | 0 | 1 | 1 | |
| 1 | 1 | 2 | 2 | |
| 2 | 2 | 3 | 2 | 0 |
| 3 | 2 | 3 | 2 | 1 |
| 4 | 2 | 3 | 2 | 2 |

## Chi phí và biểu diễn

Mỗi lần tăng `matched` đi cùng một symbol text. Mỗi fallback giảm nó ít nhất một. Vì vậy tổng fallback không vượt số lần tăng, tối đa n. After có n + f phép so sánh trong vòng tìm kiếm với f fallback, tối đa 2n. Cận này bỏ qua việc dựng LPS. Dựng LPS tốn O(m), quét O(n), ghi kết quả O(occ). Bộ nhớ phụ O(m), output O(occ).

Alphabet 320 cần ít nhất 320 giá trị khác nhau. Một byte chỉ có 256 giá trị. Kernel riêng dùng `uint16_t`, lưu trực tiếp mã 0–319 và trả vị trí theo symbol. API byte vẫn trả byte offsets.

## 15 câu hỏi và đáp án tham khảo

1. **KMP giữ gì khi quét?** Độ dài prefix của pattern bằng suffix của text đã đọc.
2. **LPS là gì?** Độ dài prefix proper dài nhất đồng thời là suffix của từng prefix.
3. **Vì sao lùi theo LPS?** Prefix ngắn hơn vẫn khớp với suffix vừa đọc, tránh quét lại text.
4. **Vì sao reset sau match?** Giữ suffix hợp lệ để tìm overlap, ví dụ aaa trong aaaaa.
5. **Before lặp ở đâu?** Khi `matched > 0` và cặp bằng nhau, `while` kiểm tra rồi `if` kiểm tra lại.
6. **After thay đổi gì?** Mỗi lần thử chỉ so một cặp rồi tăng hoặc lùi trạng thái.
7. **Một symbol có thể lùi nhiều lần không?** Có, ví dụ x tại index 6 trong trace trên.
8. **Vì sao quét vẫn tuyến tính?** Tổng số lần giảm bị chặn bởi tổng số lần tăng trạng thái.
9. **Cận 2n tính gì?** Phép so sánh symbol của vòng After, chưa tính dựng LPS.
10. **Pattern rỗng trả gì?** Danh sách rỗng theo hợp đồng dự án.
11. **Vì sao uint16_t?** Alphabet 320 vượt 256 giá trị của một byte.
12. **Rabin–Karp xử lý hash trùng thế nào?** So lại toàn bộ symbol trước khi ghi match.
13. **Kết quả paper và dự án giống nhau không?** Paper báo 3/600 lần KMP thắng Naive, dự án ghi 97/600 theo median. Protocol và môi trường có khác biệt.
14. **Vì sao ít comparisons vẫn có thể chậm?** Compiler có thể tối ưu Before, còn nhánh, cấp phát và tải máy ảnh hưởng thời gian. Chưa có profiler để xác định nguyên nhân từng ca.
15. **Đọc speedup 0,731 ở case 561 thế nào?** Median After dài hơn Before. Tỷ số Before/After dưới 1, nên ca này chậm hơn.

## Phần em tự hoàn thành

Em tự trace một input khác, giải thích invariant và trả lời câu hỏi không dùng gợi ý. Ghi ngày, phần đã kiểm tra và reflection bằng lời của em khi thực hiện. Hiện chưa có xác nhận teach-back hoặc giờ làm cá nhân.
