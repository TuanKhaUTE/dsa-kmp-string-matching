# Ôn tập teach-back Week 3

Sinh viên xác nhận đã hoàn thành tự học, reflection và teach-back, có thể tự triển khai lại thuật toán theo yêu cầu GVHD. Các ví dụ dưới đây là tài liệu ôn tập đã được công cụ kiểm tra. Kết quả oral defense chưa được cung cấp.

## Ví dụ tính từng bước và kiểm tra bằng chương trình

Chạy `python tools/week3/check_worked_examples.py`. Script mô phỏng đúng thứ tự biểu thức so sánh của Before và After, kiểm tra LPS, overlap và trace Week 1. Đây là ví dụ tham khảo do công cụ tính.

Với pattern `ababaca`, bắt đầu LPS[0] = 0:

| i | Prefix đang xét | border trước | Diễn biến | LPS[i] |
|---:|---|---:|---|---:|
| 1 | ab | 0 | b khác a | 0 |
| 2 | aba | 0 | a bằng a | 1 |
| 3 | abab | 1 | b bằng b | 2 |
| 4 | ababa | 2 | a bằng a | 3 |
| 5 | ababac | 3 | c khác b; lùi 3 → 1 → 0, c khác a | 0 |
| 6 | ababaca | 0 | a bằng a | 1 |

Với text `abababxababaca`, ký hiệu `j=T/F` là so sánh text[i] với pattern[j] cho kết quả đúng/sai. Hai lần ghi cùng j ở Before là hai biểu thức nguồn khác nhau.

| i | Symbol | Before | After | matched cuối bước |
|---:|:---:|---|---|---:|
| 0 | a | 0=T | 0=T | 1 |
| 1 | b | 1=T, 1=T | 1=T | 2 |
| 2 | a | 2=T, 2=T | 2=T | 3 |
| 3 | b | 3=T, 3=T | 3=T | 4 |
| 4 | a | 4=T, 4=T | 4=T | 5 |
| 5 | b | 5=F, 3=T, 3=T | 5=F, 3=T | 4 |
| 6 | x | 4=F, 2=F, 0=F | 4=F, 2=F, 0=F | 0 |
| 7 | a | 0=T | 0=T | 1 |
| 8 | b | 1=T, 1=T | 1=T | 2 |
| 9 | a | 2=T, 2=T | 2=T | 3 |
| 10 | b | 3=T, 3=T | 3=T | 4 |
| 11 | a | 4=T, 4=T | 4=T | 5 |
| 12 | c | 5=T, 5=T | 5=T | 6 |
| 13 | a | 6=T, 6=T | 6=T | 1, ghi match 7 |

Tổng phần search: Before 28, After 17 phép so sánh nguồn. Không tính LPS; đây không phải số lệnh CPU. Script cũng kiểm tra overlap `aaaaa/aaa` cho [0,1,2] và ví dụ Week 1 `abacab/abacababcabacab` cho [0,9].

### Vì sao đúng

Trước mỗi symbol, matched là độ dài prefix bằng suffix đã đọc. Khi lệch, LPS giữ border dài nhất còn có thể khớp, các border ngắn hơn được thử tiếp; không cần đọc lại text. Chỉ ghi khi matched bằng m nên không ghi sai. Sau match, giữ LPS cuối để không bỏ sót overlap. Mỗi lần tăng matched đi với một symbol; mỗi fallback giảm ít nhất một, nên tổng fallback không quá n. After có tối đa n + n phép so sánh search. LPS O(m), search O(n), output O(occ); tổng O(n+m+occ), bộ nhớ phụ O(m).

### Đọc Git diff và benchmark

- [Kernel After](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/49ecd083f35bd6e2b533ee4a9551b513435d4695): gộp phép thử vào một vòng; giữ fallback và overlap.
- [Bộ đếm, test](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/1b7f88d3669383fbe77a13d6d6044244889d9fe9): đếm riêng để không làm lệch timing.
- [Dữ liệu đo](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/c67edccb7bfb04d087bb7dc070dd699ec0c0c655): 622 cặp, 9 lượt mỗi bản; 481 nhanh, 82 gần, 59 chậm theo ngưỡng 2%.
- [Sửa biên](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/7e71d77f782aa83a3f25609c26595479e29bf757): oracle rỗng và offset vượt int.
- Median speedup 1,062 là tỷ số Before/After. Ít so sánh hơn không bảo đảm nhanh hơn; compiler và cache có thể ảnh hưởng. Chưa có profiler để quy nguyên nhân từng ca.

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

### Bài tự luyện mới

Với text `aababaabaa` và pattern `aabaa`, em tự tính LPS, ghi các lần thử tại index 4, rồi tìm mọi vị trí match. Ghi trạng thái matched sau mỗi bước. Tự làm trước khi mở đáp án ở cuối tài liệu.

<details>
<summary>Đáp án tham khảo — mở sau khi tự làm</summary>

LPS `[0,1,0,1,2]`. Tại index 4, b khác pattern[4]=a; lùi 4 → 1 → 0, b vẫn không khớp. Matched sau bước này bằng 0. Từ index 5 đến 9 khớp đủ, ghi vị trí 5 và reset matched về 2. Kết quả `[5]`. Script kiểm tra: `python tools/week3/check_worked_examples.py`.

</details>

Em tự trace một input khác, giải thích invariant và trả lời câu hỏi không dùng gợi ý. Ghi ngày, phần đã kiểm tra và reflection bằng lời của em khi thực hiện. Hiện chưa có xác nhận teach-back hoặc giờ làm cá nhân.
