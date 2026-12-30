# FINAL PROJECT REPORT WEEK 4

## Data Structures & Algorithms

**Knuth–Morris–Pratt String Matching**

Sinh viên Trần Tuấn Kha – 23110028

Giảng viên hướng dẫn Huỳnh Xuân Phụng

Repository https://github.com/TuanKhaUTE/dsa-kmp-string-matching

Checkpoint kỹ thuật 121626ff97f578d4216e8453a9e957e7efb9822f

## 1. Mục tiêu và quá trình

Em tổng hợp kết quả bốn tuần của dự án tìm mọi vị trí xuất hiện của pattern trong text. Week 1 em tiếp nhận và kiểm tra baseline, lập trace và kế hoạch. Week 2 bổ sung Rabin–Karp, kiểm thử và benchmark. Week 3 mở rộng symbol 16 bit, tái lập nghiên cứu và đo phương án KMP After. Theo xác nhận của em, GVHD đã duyệt Week 3. Week 4 em tập trung vào rà soát kết quả, báo cáo cuối và chuẩn bị bảo vệ.

Baseline giữ nguồn và attribution của nhóm trước tại [baseline](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/121626ff97f578d4216e8453a9e957e7efb9822f/baseline/README.md). Lịch sử nguồn có 39 commit. Phần mới của dự án nằm ở source, test, công cụ và tài liệu ngoài baseline. [Kiểm toán baseline](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/121626ff97f578d4216e8453a9e957e7efb9822f/docs/BASELINE_AUDIT.md) ghi hợp đồng API và nguồn kế thừa.

| Tuần | Kết quả | Evidence |
|---|---|---|
| 1 | Trace, audit baseline, kế hoạch | [Báo cáo Week 1](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/121626ff97f578d4216e8453a9e957e7efb9822f/docs/reports/week-1/REPORT.md) |
| 2 | Rabin–Karp, test và benchmark 93 cells | [Báo cáo Week 2](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/121626ff97f578d4216e8453a9e957e7efb9822f/docs/reports/week-2/REPORT.md) |
| 3 | Symbol 320, research 600, Before/After 622 cặp | [Báo cáo Week 3](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/121626ff97f578d4216e8453a9e957e7efb9822f/docs/reports/week-3/REPORT.md) |
| 4 | Build sạch, kiểm tra dữ liệu cũ, tổng hợp và chuẩn bị bảo vệ | [Log chạy sạch](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/2fe4e9c6c626a238ad91c3270c073d5e244cd6db/docs/evidence/week-4/correctness-clean-20261227T073128Z.txt) |

## 2. Hợp đồng và thuật toán

API byte dùng std::string và trả std::vector<int> theo offset byte 0-based. Pattern rỗng hoặc dài hơn text trả danh sách rỗng. Kết quả tăng dần và giữ overlap. Rabin–Karp kiểm tra offset vượt INT_MAX trước khi ép kiểu. API symbol dùng uint16_t và size_t, biểu diễn trực tiếp mã 0–319 và các giá trị uint16_t khác. Với UTF-8, một byte không nhất thiết là một ký tự hiển thị. [API byte](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/121626ff97f578d4216e8453a9e957e7efb9822f/include/search.h) và [API symbol](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/121626ff97f578d4216e8453a9e957e7efb9822f/include/symbol_search.h) mô tả các quy ước.

### LPS và KMP

LPS tại i là độ dài prefix proper dài nhất của pattern[0..i] cũng là suffix của đoạn đó. Khi dựng bảng, border là độ dài phần đã khớp. Nếu symbol lệch, border chuyển về lps[border−1]. Giá trị giảm và vẫn là một border hợp lệ. Khi khớp, tăng border rồi lưu vào bảng. Mỗi lần tăng gắn với một vị trí mới, tổng số lần giảm bị chặn bởi số lần tăng. Dựng bảng tốn O(m) thời gian và O(m) bộ nhớ.

| i | Pattern[0..i] | LPS |
|---|---|---|
| 0 | a | 0 |
| 1 | ab | 0 |
| 2 | aba | 1 |
| 3 | abac | 0 |
| 4 | abaca | 1 |
| 5 | abacab | 2 |

Trước mỗi symbol text, matched là độ dài prefix của pattern bằng suffix của text đã đọc. Khi lệch, LPS cho phép thử border ngắn hơn mà giữ nguyên vị trí text. Khi khớp đủ, ghi index + 1 − matched và đặt matched = lps[matched−1]. Bước này giữ các match chồng lấn. Với aaaaa và aaa, kết quả là [0,1,2].

Với pattern abacab và text abacababcabacab, trace theo từng đoạn cho kết quả sau.

| Vị trí text | Diễn biến | matched sau đoạn |
|---|---|---:|
| 0–5 | Khớp abacab, ghi 0 rồi giữ border | 2 |
| 6 | a khớp tiếp prefix | 3 |
| 7 | b lệch với c, lùi 3 → 1 rồi khớp b | 2 |
| 8 | c lệch với a, lùi 2 → 0 | 0 |
| 9–14 | Khớp abacab, ghi 9 rồi giữ border | 2 |

Kết quả [0,9] khớp trace Week 1. [Trace và test](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/121626ff97f578d4216e8453a9e957e7efb9822f/tests/week2_core_tests.cpp) kiểm tra lại các trường hợp này.

Ở After, mỗi lần thử có một phép so sánh symbol. Với input hợp lệ, n symbol tạo n lần thử đầu và f lần thử thêm do fallback. Mỗi fallback giảm matched ít nhất một, mỗi lần tăng matched gắn với một symbol text. Vì vậy f ≤ n và số phép so sánh search là n + f ≤ 2n. Cận này không gồm dựng LPS. Tổng thời gian O(n+m+occ), bộ nhớ phụ O(m), output O(occ). Before vẫn tuyến tính, có thể so cùng cặp ở while và if. [Before](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/121626ff97f578d4216e8453a9e957e7efb9822f/src/symbol_search.cpp) và [After](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/121626ff97f578d4216e8453a9e957e7efb9822f/src/student_kmp.cpp) giữ cùng quy tắc kết quả.

### Naive và Rabin–Karp

Naive thử từng cửa sổ và dừng khi gặp symbol lệch. Với 0 < m ≤ n, trường hợp xấu tốn O((n−m+1)m). Khi alphabet lớn, nhiều cửa sổ có thể lệch ngay ở symbol đầu.

Rabin–Karp giữ hash của cửa sổ hiện tại. Khi trượt, bỏ đóng góp của symbol đầu, nhân base và cộng symbol mới. Mã dùng số nguyên unsigned modulo 2^64. Hash trùng tạo một candidate cần xác minh từng byte hoặc symbol. Với base 257, mã a=98 và b=99, hash ab là 25285. Trượt sang ba được (25285−98×257)×257+98 = 25541. Với base 1, ab và ba cùng hash 197. So byte đầu loại candidate sai. Test dùng base 1 để ép collision qua verifier. [Rabin–Karp](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/121626ff97f578d4216e8453a9e957e7efb9822f/src/rabin_karp.cpp) và [test core](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/121626ff97f578d4216e8453a9e957e7efb9822f/tests/week2_core_tests.cpp) kiểm tra đường này.

Nếu có occ match thật và c false collisions, cận là O(n+m+m·occ+m·c). Khi hash trùng nhiều, chi phí xác minh có thể đạt O(nm). Phân tích kỳ vọng cần mô hình cho số collision và tính cả chi phí match thật.

## 3. Kiểm tra sạch

Ngày 27/12 UTC, em có kết quả chạy công cụ trên một thư mục build mới với GCC 16.2.0 MSYS2, C++17 và O2. Log ghi lệnh, output, exit code, SHA và thời gian UTC. Các bộ test do Codex chạy. Kết quả ASan/UBSan Linux GCC 13.3.0 đã lưu ở [log Linux](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/121626ff97f578d4216e8453a9e957e7efb9822f/docs/evidence/week-3/linux-sanitizers-2026-12-22.txt).

| Kiểm tra | Kết quả |
|---|---|
| Baseline | 17/17 và validation 5/5, exit 0 |
| Week 2 | Core 26/26, 20.000 differential, 10.000 LPS; benchmark unit 2/2, CSV 93 cells và 8 test âm PASS |
| Symbol | 20.000 differential, 10.000 LPS, edge và collision PASS |
| After | 20.000 differential và bộ đếm, exit 0 |
| Research và audit edge | Generator, oracle, offset biên PASS |
| CSV | Research 600, optimization 622, validator PASS |
| Fingerprint | 715 fingerprint, audit đối chiếu dữ liệu đã lưu |

[Log chạy sạch](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/2fe4e9c6c626a238ad91c3270c073d5e244cd6db/docs/evidence/week-4/correctness-clean-20261227T073128Z.txt) · [Audit JSON](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/2fe4e9c6c626a238ad91c3270c073d5e244cd6db/docs/evidence/week-4/benchmark-audit-20261227T073128Z.json) · [Audit kỹ thuật](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/121626ff97f578d4216e8453a9e957e7efb9822f/docs/reports/week-3/PHASE4_AUDIT.md)

Audit tái tạo fingerprint bằng generator của dự án và tính lại thống kê. Cách này kiểm tra tính nhất quán với dữ liệu đã lưu. FNV dùng nhận diện input và có giới hạn collision. Không đo lại timing trong lượt audit này.

## 4. Kết quả thực nghiệm

### Benchmark Week 2

| Nhóm | Số cells |
|---|---:|
| Random | 48 |
| Near worst case | 12 |
| Repeated prefix | 12 |
| Dense output | 16 |
| DNA | 5 |

Mỗi thuật toán có một warm-up và 9 lượt đo mỗi cell. Có 2.511 raw rows, 279 medians và 93 diagnostics. KMP nhanh hơn Naive ở 39/93 cells, Naive nhanh hơn ở 54/93. KMP thắng Naive ở 24/24 ca near worst case và repeated prefix, Naive thắng 48/48 random. Nhanh nhất trong ba thuật toán là KMP 15, Naive 37, Rabin–Karp 41 cells.

Năm DNA pattern dài 8, 16, 32, 64, 128 dùng cùng corpus 1 MiB, FNV-1a d14fdf4fe58ff048. Số match lần lượt 20, 1, 1, 1, 1. Metadata ghi vị trí chèn và seed. [Metadata](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/121626ff97f578d4216e8453a9e957e7efb9822f/docs/evidence/week-2/benchmark-full/metadata.txt) · [Manifest](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/121626ff97f578d4216e8453a9e957e7efb9822f/docs/evidence/week-2/benchmark-full/input_manifest.csv) · [Phân tích](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/121626ff97f578d4216e8453a9e957e7efb9822f/docs/reports/week-2/REPORT.md)

### Tái lập nghiên cứu Week 3

Thí nghiệm đối chiếu [Amir và cộng sự 2024](https://doi.org/10.1007/s42979-024-02679-7) dùng text 1.000.000 symbol, 6 độ dài pattern và 10 alphabet, mỗi tổ hợp 10 input. Mỗi input chèn 100 pattern. Oracle đếm 100 match ở các input đã lưu. Có 16.200 raw rows và 1.800 medians. Theo median, KMP nhanh hơn Naive ở 97/600 input. Theo mean 9 lượt là 103/600. Mean theo 10 input mỗi tổ hợp cho 5/60 tổ hợp. Bài báo nêu 3/600. Generator, biểu diễn, thứ tự và vùng tính thời gian có khác biệt. Chưa có thí nghiệm tách riêng từng nguyên nhân.

[Protocol và nguồn](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/121626ff97f578d4216e8453a9e957e7efb9822f/docs/reports/week-3/RESEARCH_PROTOCOL.md) · [Phân tích](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/121626ff97f578d4216e8453a9e957e7efb9822f/docs/reports/week-3/RESEARCH_ANALYSIS.md) · [Manifest](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/121626ff97f578d4216e8453a9e957e7efb9822f/docs/evidence/week-3/research-full/manifest.csv) · [Raw](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/121626ff97f578d4216e8453a9e957e7efb9822f/docs/evidence/week-3/research-full/raw.csv) · [Summary](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/121626ff97f578d4216e8453a9e957e7efb9822f/docs/evidence/week-3/research-full/summary.csv)

### Tối ưu Before và After

Hai bản chạy cùng input, 9 lượt mỗi bản. Timer gồm dựng LPS và tạo output. Bộ đếm so sánh chạy riêng. Speedup là median Before chia median After. Ngưỡng thay đổi thời gian 2% dùng để phân loại mô tả.

| Nhóm | Ca | Nhanh | Gần bằng | Chậm | Median speedup |
|---|---:|---:|---:|---:|---:|
| Research | 600 | 470 | 75 | 55 | 1,063 |
| Random | 4 | 2 | 2 | 0 | 1,012 |
| Adversarial | 4 | 1 | 2 | 1 | 1,000 |
| Repeated | 4 | 4 | 0 | 0 | 1,143 |
| Dense | 4 | 0 | 2 | 2 | 0,972 |
| Edge | 6 | 4 | 1 | 1 | 1,172 |
| Tổng | 622 | 481 | 82 | 59 | 1,0623 |

Có 11.196 raw timing rows. So sánh symbol ở source giảm từ 723.690.478 xuống 669.037.259, khoảng 7,552%. Fallback hai bản đều 67.689.247. Ca 399 đạt speedup 1,401, ca 561 đạt 0,731. Số so sánh source không đo số lệnh CPU. Compiler, nhánh và cache có thể ảnh hưởng thời gian, nhưng chưa có profiling để xác định nguyên nhân từng ca chậm. Mức giảm thời gian ứng với tỷ số s là 100 × (1−1/s)%. Median của tỷ số không biểu diễn mức giảm tổng runtime.

[Phân tích Phase 3](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/121626ff97f578d4216e8453a9e957e7efb9822f/docs/reports/week-3/PHASE3.md) · [Raw](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/121626ff97f578d4216e8453a9e957e7efb9822f/docs/evidence/week-3/optimization-full/raw.csv) · [Summary](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/121626ff97f578d4216e8453a9e957e7efb9822f/docs/evidence/week-3/optimization-full/summary.csv) · [Biểu đồ](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/121626ff97f578d4216e8453a9e957e7efb9822f/docs/evidence/week-3/optimization-analysis/speedup.svg)

## 5. Thay đổi quan trọng và giới hạn

| Commit | Thay đổi và lý do |
|---|---|
| [12470a7](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/12470a7e63413dddac6ee09713b80d8738512c96) | Thêm Rabin–Karp ngoài baseline. Hash trùng được xác minh từng byte, test ép collision kiểm tra nhánh loại. |
| [43931d2](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/43931d29fdfe892efe886570c13cd13fd42689fe) | Sinh input research theo seed, chèn 100 pattern và lưu checksum để tái lập. |
| [70a3e4e](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/70a3e4e70cd72d4312c46967dfff0fd40cfb3124) | Runner xoay thứ tự đo và so output với oracle ngoài timer. |
| [1b7f88d](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/1b7f88d3669383fbe77a13d6d6044244889d9fe9) | Thêm bộ đếm riêng và test After. Phép đo thời gian không bật bộ đếm. |
| [8364094](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/8364094586e9e97ce546d307595f7147038b05db) | Thêm API symbol để biểu diễn alphabet 320. |
| [49ecd08](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/49ecd083f35bd6e2b533ee4a9551b513435d4695) | After dùng vòng for, so sánh một lần, tăng matched khi khớp và lùi qua LPS khi lệch. |
| [7e71d77](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/7e71d77f782aa83a3f25609c26595479e29bf757) | Chặn pattern rỗng ở oracle và kiểm tra offset trước khi ép int. |
| [b65a5af](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/b65a5af86441317520d57eb98836e5a5a0f20da1) | Lưu log sanitizer Linux và probe leak. |

[Giải thích diff](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/121626ff97f578d4216e8453a9e957e7efb9822f/docs/reports/week-3/GIT_DIFF_EXPLANATION.md) ghi thêm các thay đổi generator, runner và validator. Kết quả timing phụ thuộc máy, compiler, input và tải hệ thống. Test sanitizer bao phủ các đường chạy đã thực hiện. Chưa kiểm thử end to end với text nhiều GiB. Không có số đo profiler phần cứng.

## 6. Đối chiếu rubric

| Mục | Evidence và trạng thái |
|---|---|
| A1 | Có commit, trace, log và diff theo tuần. |
| A2 | Em đã xác nhận tự học, reflection và teach-back Week 3. Phần bảo vệ trực tiếp chờ GVHD. |
| A3 | Có AI log, lỗi và cách kiểm tra, khai báo theo từng tuần. |
| A4 | Project 17 thuộc String algorithms. Prefix function nằm ở buildLPS, O(n+m) được giải thích ở mục 2, naive worst case ở phần Naive. |
| A5 | Có hồ sơ cuối. Thời điểm nộp do portal ghi nhận. |

R1 có lịch sử diff trung gian. R2 có ví dụ và câu hỏi ôn tập, khả năng trình bày trực tiếp chờ GVHD kiểm tra. R3 đối chiếu source với báo cáo và test. R4 giữ attribution baseline, chưa có dữ liệu nhóm khác để so sánh. R5 có log và audit số liệu. R6 ghi nguồn gốc code và thay đổi qua AI log. Các dấu hiệu này dùng để chuẩn bị câu hỏi kiểm tra.

### Project 17 trong Appendix A

| Nội dung | Source và test | Báo cáo và commit |
|---|---|---|
| Prefix function | [buildLPS](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/121626ff97f578d4216e8453a9e957e7efb9822f/src/symbol_search.cpp) · [LPS properties](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/121626ff97f578d4216e8453a9e957e7efb9822f/tests/week3_symbol_tests.cpp) | Mục 2 và trace · [API symbol](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/8364094586e9e97ce546d307595f7147038b05db) |
| O(n+m) của KMP | [KMP After](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/121626ff97f578d4216e8453a9e957e7efb9822f/src/student_kmp.cpp) · [Differential After](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/121626ff97f578d4216e8453a9e957e7efb9822f/tests/week3_optimization_tests.cpp) | Chứng minh ở mục 2 · [After](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/49ecd083f35bd6e2b533ee4a9551b513435d4695) |
| Trường hợp xấu của Naive | [Naive](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/121626ff97f578d4216e8453a9e957e7efb9822f/src/symbol_search.cpp) · [Adversarial tests](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/121626ff97f578d4216e8453a9e957e7efb9822f/tests/week3_symbol_tests.cpp) | Mục 2 và bảng thực nghiệm mục 4 · [API symbol](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/8364094586e9e97ce546d307595f7147038b05db) |

| Phần rubric | Đối chiếu |
|---|---|
| B1–B2 | Test đối chiếu oracle, invariant và độ phức tạp ở mục 2. |
| B3–B4 | Bảng đo ở mục 4, script chạy sạch, README và lịch sử diff. |
| C1–C3 | Prefix function, O(n+m) và naive worst case ở bảng Project 17. Hash và collision được giải thích ở mục 2. |
| D1–D4 | Câu hỏi và bài sửa ở mục 7 hỗ trợ chuẩn bị. Kết quả bảo vệ chờ GVHD. |
| E1–E2 | AI log, khai báo và reflection ở mục 8–9. Reflection ở mục 8; phần trình bày trực tiếp chờ GVHD đánh giá. |

Kết quả chấm thuộc GVHD.

## 7. Chuẩn bị bảo vệ

1. LPS lưu gì? Độ dài border proper dài nhất của mỗi prefix.
2. Vì sao fallback đúng? Mọi ứng viên còn khả thi là border của phần đã khớp, LPS chọn border dài nhất tiếp theo.
3. Vì sao giữ overlap? Sau match đầy đủ, giữ suffix theo LPS để đọc symbol tiếp.
4. KMP After khác Before ở đâu? After thử mỗi cặp một lần, Before có thể thử lại ở if.
5. Cận 2n áp dụng ở đâu? Vòng search After có n + f ≤ 2n phép so sánh, chưa tính LPS.
6. Naive có thể nhanh khi nào? Khi mismatch sớm và chi phí dựng LPS chiếm phần đáng kể.
7. Hash trùng có đủ kết luận match không? Không. Cần so dữ liệu gốc để loại collision.
8. Rolling hash cập nhật thế nào? Bỏ số hạng đầu, nhân base, cộng symbol mới theo modulo.
9. Vì sao 97/600 khác 3/600? Protocol, máy, biểu diễn và cách đo khác nhau. Chưa tách riêng tác động từng yếu tố.
10. Vì sao 59 ca chậm hơn? Đây là kết quả đo. Nhánh, compiler và cache là giả thuyết cần profiling.

### Tự kiểm tra và sửa trực tiếp

Self-quiz 1. Với pattern aaa, LPS cuối là bao nhiêu? 2. Khi gặp match ở vị trí 0 trong aaaaa, matched được đặt lại bao nhiêu? 3. Hash trùng có bảo đảm match không? Đáp án để đối chiếu lần lượt là 2, 2 và không. Em có thể giải thích từng bước trước khi đối chiếu.

Tự tính LPS của abacab rồi đối chiếu [0,0,1,0,1,2]. Với text abacababcabacab, dự đoán [0,9]. Thử aaaaa và aaa để kiểm tra overlap. Khi sửa theo yêu cầu không chồng lấn, dự đoán kết quả [0] rồi cập nhật test trên bản làm việc riêng. Thử đổi base hash sang 1 và giải thích vì sao verifier vẫn loại ba khi tìm ab. Một bài sửa khác là giả lập lỗi đặt matched = 0 sau match, dự đoán mất overlap rồi dùng aaaaa/aaa để phát hiện. Khi tự kiểm tra, giải thích invariant trước khi chạy test và so output sau khi chạy.

### Câu hỏi bổ sung cho D3 và D4

- Nếu lưu LPS bằng linked list thay vì vector, truy cập lps[matched−1] có còn O(1) không? Truy cập tuần tự có thể làm tăng thời gian. Vector phù hợp vì cần truy cập theo chỉ số.
- Binary search và KMP đều loại ứng viên bằng cách nào? Binary search cần dữ liệu đã sắp xếp và thu hẹp khoảng tìm kiếm. KMP dùng border để bỏ các trạng thái không thể khớp, không yêu cầu text được sắp xếp.
- AI đã bỏ sót gì? Oracle chưa chặn pattern rỗng và phép ép offset có thể vượt INT_MAX. Guard và kiểm tra biên được thêm rồi kiểm tra lại bằng test. Nếu có thêm thời gian, em sẽ thử dữ liệu lớn và đo bằng profiler.

## 8. Reflection và phần cá nhân

Kết quả 97/600 và 59 ca chậm sau tối ưu cho thấy thời gian thực nghiệm chịu ảnh hưởng của nhiều yếu tố. Điểm cần chú ý là phân biệt phép so sánh trong source với thời gian CPU. Hai lỗi oracle và offset nhắc em kiểm tra hợp đồng ở biên. Nếu có thêm hai tuần, em có thể đo trên nhiều máy, dùng profiler và thử các phân phối dữ liệu khác. Khi ôn lại, em thấy cần tách số phép so sánh trong source khỏi thời gian chạy. Em sẽ dùng profiler và lặp lại trên nhiều máy nếu có thêm hai tuần để kiểm tra các giả thuyết về trường hợp chậm. [Reflection Week 3](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/121626ff97f578d4216e8453a9e957e7efb9822f/docs/reports/week-3/REFLECTION.md)

## 9. Khai báo AI

Công cụ và model: Codex, runtime GPT-6 (theo AI Usage Log).

Output AI: Codex viết script audit, chạy build và test, đối chiếu fingerprint và CSV, biên tập báo cáo, Word, portal và câu hỏi ôn tập. Trong các tuần trước, Codex cũng viết kernel, test, generator, runner, validator và KMP After. Nguồn baseline được ghi riêng.

Phần em tự làm: Em đã ôn lại báo cáo Week 4 và thuật toán. Em đối chiếu LPS, fallback, overlap và kết quả Before/After để chuẩn bị giải thích khi bảo vệ. Giờ học cá nhân Week 4 là 8 giờ theo work log.

Cách kiểm chứng: Em đối chiếu kết quả với log build, test và CSV đã lưu. Công cụ chạy differential, LPS, collision và audit fingerprint. Lỗi oracle pattern rỗng, kiểm tra offset và định dạng hash được ghi cùng cách sửa trong AI Usage Log. Kết quả sanitizer Linux có log riêng.

[AI Usage Log](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/main/AI_USAGE_LOG.md) · [Khai báo riêng](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/main/WEEK4_AI_DECLARATION.txt)

## 10. Work log và mục còn thiếu

[Work log Week 3](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/121626ff97f578d4216e8453a9e957e7efb9822f/docs/reports/week-3/WEEK3_WORK_LOG.md) ghi 11 giờ đã được em xác nhận. [Work log Week 2](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/121626ff97f578d4216e8453a9e957e7efb9822f/docs/reports/week-2/WORK_LOG.md) giữ các ô giờ chưa xác nhận. Week 4 có 8 giờ học theo ngày trong [work log Week 4](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/main/docs/reports/week-4/WORK_LOG.md). Thời gian chạy công cụ không tính thành giờ học.

Em đã ôn tập Week 4 và ghi 8 giờ theo work log. Kết quả bảo vệ và thời điểm nộp chờ GVHD và portal. [Checklist rubric](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/1871cb0989904cc9770393989b2a284bc127d3fd/docs/RUBRIC_CHECKLIST.md) · [Timeline](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/121626ff97f578d4216e8453a9e957e7efb9822f/docs/reports/week-3/WEEK3_EVIDENCE_INDEX.md)