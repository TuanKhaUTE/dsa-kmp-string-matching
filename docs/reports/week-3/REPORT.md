# WEEK 3 PROGRESS REPORT

## 1. Mục tiêu và tiến độ

Tuần 3 em mở rộng KMP sang dữ liệu symbol có alphabet 320, đối chiếu thí nghiệm của Amir và cộng sự, sau đó đo một thay đổi nhằm giảm phép so sánh lặp. Baseline của nhóm trước và dữ liệu các tuần trước được giữ nguyên. Phạm vi Codex hỗ trợ được ghi trong khai báo AI.

| Ngày UTC | Công việc | Kết quả |
|---|---|---|
| 17/12 | Kernel symbol và research | API 16 bit, test và 600 input |
| 18/12 | Tối ưu KMP | After, bộ đếm và 622 cặp đo |
| 19/12 | Audit | Tính lại CSV, sửa oracle và kiểm tra offset |
| 20–21/12 | Hoàn thiện hồ sơ | Mapping rubric, ví dụ và giải thích diff |

Giờ làm cá nhân được ghi riêng trong [work log](WEEK3_WORK_LOG.md) khi em xác nhận số giờ thực tế. Timestamp Git ghi thời điểm commit.

## 2. Thiết kế thuật toán

API byte của baseline giữ nguyên. API symbol dùng `uint16_t` để lưu trực tiếp các giá trị 0–319 và trả vị trí theo symbol bằng `size_t`. Pattern rỗng hoặc dài hơn text trả danh sách rỗng. Kết quả tăng dần và giữ các match chồng lấn.

LPS lưu độ dài prefix proper dài nhất cũng là suffix của mỗi prefix. Trước khi đọc symbol tiếp theo, `matched` là độ dài prefix đang bằng suffix của text đã đọc. Khi lệch, thuật toán đặt `matched = lps[matched-1]` và thử lại cùng symbol. Khi đủ pattern, thuật toán ghi vị trí rồi giữ border theo LPS để tìm overlap.

Before có thể so sánh cùng cặp ở điều kiện while và if. After chỉ so một lần cho mỗi lần thử. Mỗi lần tăng matched đi cùng một symbol text, mỗi fallback giảm ít nhất một. Vì vậy số fallback không vượt n và số so sánh search của After là n + f ≤ 2n. Dựng LPS tốn O(m), quét O(n), ghi kết quả O(occ). Tổng O(n+m+occ), bộ nhớ phụ O(m), output O(occ).

Naive thử từng cửa sổ, tệ nhất O((n−m+1)m) với 0 < m ≤ n. Rabin–Karp cập nhật hash cửa sổ rồi xác minh từng symbol khi hash trùng. Với c false collisions, cận là O(n+m+m·occ+m·c).

## 3. Nghiên cứu và thực nghiệm

Em đối chiếu [Amir et al. (2024)](https://doi.org/10.1007/s42979-024-02679-7). Text dài 1.000.000 symbol, pattern dài 32, 64, 128, 256, 512, 1024. Alphabet gồm 2, 4, 6, 8, 10, 20, 40, 80, 160, 320. Mỗi tổ hợp có 10 input, tổng 600. Mỗi input được chèn 100 bản pattern. Oracle đếm đúng 100 match trong từng input đã lưu.

KMP, Naive và Rabin–Karp chạy trên cùng input, mỗi thuật toán có một lượt làm nóng và 9 lượt đo. Thứ tự chạy được xoay theo lượt. Có 16.200 dòng raw và 1.800 dòng summary. Theo median, KMP nhanh hơn Naive ở 97/600 input. Bài báo nêu 3/600. Theo mean 9 lượt, dự án có 103/600. Nếu lấy mean của 10 input mỗi tổ hợp thì có 5/60 tổ hợp.

Đây là tái lập có điều chỉnh. Cách sinh dữ liệu, biểu diễn symbol, thứ tự đo và cách tính thời gian khác nhau. Chưa có thí nghiệm tách riêng từng yếu tố để giải thích toàn bộ chênh lệch. Naive có thể dừng sớm khi gặp symbol khác, trong khi KMP còn chi phí dựng LPS.

## 4. Tối ưu Before và After

Ngoài 600 input nghiên cứu, thí nghiệm có 22 ca random, adversarial, repeated, dense và edge. Hai phiên bản chạy trên cùng input, 9 lượt mỗi bản. Timer gồm dựng LPS và tạo output. Bộ đếm so sánh chạy riêng. Speedup bằng median Before chia median After.

| Nhóm | Số ca | Nhanh | Gần bằng | Chậm | Median speedup |
|---|---:|---:|---:|---:|---:|
| Research | 600 | 470 | 75 | 55 | 1,063 |
| Random | 4 | 2 | 2 | 0 | 1,012 |
| Adversarial | 4 | 1 | 2 | 1 | 1,000 |
| Repeated | 4 | 4 | 0 | 0 | 1,143 |
| Dense | 4 | 0 | 2 | 2 | 0,972 |
| Edge | 6 | 4 | 1 | 1 | 1,172 |
| Tổng | 622 | 481 | 82 | 59 | 1,0623 |

Ngưỡng phân loại thời gian là 2%. Với speedup s, mức giảm thời gian tương ứng là 100 × (1 − 1/s)%. Median của các tỷ số không biểu diễn mức giảm tổng thời gian.

Số so sánh symbol ở mức source giảm từ 723.690.478 xuống 669.037.259, tương đương 7,552%. Hai bản đều có 67.689.247 fallback. Bộ đếm không đo lệnh CPU. Ca 399 đạt speedup 1,401, còn ca 561 đạt 0,731. Compiler, nhánh và cache có thể ảnh hưởng kết quả. Chưa có profiling để xác định nguyên nhân từng ca chậm.

## 5. Kiểm thử và kiểm toán

| Kiểm tra | Kết quả đã lưu |
|---|---|
| Baseline | 17/17 và validation 5/5 |
| Week 2 | Core 26/26, 20.000 differential, 10.000 LPS |
| Week 3 | 20.000 differential symbol, 10.000 LPS, 20.000 differential After |
| Benchmark audit | 715 fingerprint, kiểm tra thống kê và output |
| Sanitizer Linux | GCC 13.3.0 trên Ubuntu 24.04, symbol và KMP After đều PASS, exit 0. Leak probe phát hiện 123 byte cố ý rò, exit 1 như dự kiến. |

Ngày 22/12 UTC, Codex cấu hình GitHub Actions chạy với `-fsanitize=address,undefined -fno-sanitize-recover=all`. ASan bật `detect_leaks=1`. Hai bộ test kết thúc không có báo cáo lỗi sanitizer. [Lệnh và output](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/b65a5af86441317520d57eb98836e5a5a0f20da1/docs/evidence/week-3/linux-sanitizers-2026-12-22.txt) và [lượt chạy](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/actions/runs/50955220486) ghi kết quả thực tế. Toolchain Windows trước đó thiếu runtime.

Audit phát hiện oracle nghiên cứu chưa chặn pattern rỗng và phép ép offset sang int có thể vượt giới hạn. Guard được thêm trước vòng tìm kiếm và helper kiểm tra INT_MAX trước khi ép kiểu. Test kiểm tra helper tại biên. Chưa chạy end to end với text nhiều GiB.

## 6. Ví dụ và liên hệ DSA

Pattern ababaca có LPS [0,0,1,2,3,0,1]. Với text abababxababaca, tại index 5 thuật toán lùi matched từ 5 xuống 3 rồi khớp b. Tại index 6, matched lùi 4 → 2 → 0. Kết quả [7]. Mô phỏng search đếm Before 28 và After 17 phép so sánh. Với aaaaa và aaa, các vị trí overlap là [0,1,2].

Project 17 yêu cầu prefix function, O(n+m) và phân tích trường hợp tệ nhất của Naive. LPS lưu thông tin suffix để tránh đọc lại text. Naive có thể thử gần hết pattern ở mỗi cửa sổ khi prefix lặp.

## 7. Teach-back và reflection

Em đã xác nhận hoàn thành tự học, reflection và teach-back. Em có thể tự triển khai lại thuật toán theo yêu cầu GVHD. Phần giải thích kỹ thuật ở trên nêu invariant, ví dụ và chi phí của chính kernel trong dự án. Kết quả oral defense chưa được ghi nhận.

Điểm đáng chú ý là Naive nhanh hơn KMP ở 503/600 input. Chi phí dựng LPS và việc Naive gặp mismatch sớm giúp em hiểu vì sao cận tệ nhất chưa dự đoán được thời gian từng ca. Sau tối ưu vẫn có 59 ca chậm hơn. Em cần xem phép đếm source cùng với thời gian thực đo và kiểm tra thêm trên môi trường khác nếu có điều kiện.

## 8. Giới hạn và kế hoạch

Kết quả phụ thuộc máy, compiler và dữ liệu. ASan/UBSan đã chạy trên hai bộ test Linux, gồm kiểm tra leak. Kết quả áp dụng cho các đường chạy đã kiểm thử. Kế hoạch Week 4 gồm rà soát báo cáo cuối, mapping yêu cầu, giới hạn và chuẩn bị defense. Giờ làm thực tế được bổ sung khi có số liệu cá nhân.

## 9. Evidence

- [Timeline và work log](WEEK3_WORK_LOG.md)
- [Giải thích Git diff](GIT_DIFF_EXPLANATION.md)
- [Research protocol](RESEARCH_PROTOCOL.md) và [phân tích](RESEARCH_ANALYSIS.md)
- [Phase 3](PHASE3.md) và [audit](PHASE4_AUDIT.md)
- [Research raw](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/tree/0192de989c503a0364afbf575dacf9afa36f10c9/docs/evidence/week-3/research-full)
- [Optimization raw](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/tree/0192de989c503a0364afbf575dacf9afa36f10c9/docs/evidence/week-3/optimization-full)
- [AI Usage Log](../../../AI_USAGE_LOG.md)
