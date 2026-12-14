# WEEK 2 PROGRESS REPORT

## COURSE NAME: DATA STRUCTURES & ALGORITHMS

## KNUTH–MORRIS–PRATT STRING MATCHING

**Sinh viên:** Trần Tuấn Kha – 23110028<br>
**GVHD:** Huỳnh Xuân Phụng<br>
**Ngày:** 14/12/2026<br>
**Repository:** [TuanKhaUTE/dsa-kmp-string-matching](https://github.com/TuanKhaUTE/dsa-kmp-string-matching) — Public

**Tệp nộp:** [Báo cáo Word](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/2b71781b24311a6e5a351337965ca4fc3ac6a8f6/docs/reports/week-2/DSA_Week2_ProgressReport_KMP.docx) · [Khai báo AI](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/2b71781b24311a6e5a351337965ca4fc3ac6a8f6/WEEK2_AI_DECLARATION.txt) · [Work log](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/2b71781b24311a6e5a351337965ca4fc3ac6a8f6/docs/reports/week-2/WORK_LOG.md)

## 1. Mục tiêu và kết quả tuần

Sau khi Week 1 được thầy duyệt ngày 11/12/2026, em tiếp tục các mục tiêu đã thống nhất: bổ sung Rabin–Karp, mở rộng kiểm thử KMP/Naive/Rabin–Karp, chạy ma trận benchmark 93 cells và lưu lại kết quả.

Trong repository, KMP và Naive Search là mã nguồn kế thừa ở baseline/. Phần Rabin–Karp, bộ kiểm thử, benchmark harness và tài liệu Week 2 được thêm bên ngoài baseline/. Ở mốc HEAD ccd8fdd trước lần biên tập này, lịch sử có 83 commits: 39 commits kế thừa và 15 commits mới của Week 2. Các commits biên tập hồ sơ lần này được ghi riêng trong Git history.

## 2. Rabin–Karp và API

Rabin–Karp mới nằm tại [src/rabin_karp.cpp](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/12470a7e63413dddac6ee09713b80d8738512c96/src/rabin_karp.cpp). Thuật toán tạo polynomial hash modulo 2^64 bằng uint64_t, dùng base 257 và đổi mỗi byte qua unsigned char trước khi cộng 1. Khi hash trùng, thuật toán so từng byte rồi mới thêm vị trí vào kết quả.

| Thuộc tính | Quy ước |
|---|---|
| API | std::string vào, std::vector<int> trả về |
| Vị trí | Byte offset 0-based, tăng dần |
| Overlap | Được giữ lại |
| Pattern rỗng hoặc dài hơn text | Trả vector rỗng như baseline |
| Giới hạn kế thừa | Độ dài/vị trí vượt INT_MAX chưa được xác nhận hỗ trợ |

Em giữ nguyên mã nguồn và lịch sử KMP/Naive của nhóm trước; không gán các phần kế thừa thành phần em viết.

## 3. Walkthrough và phân tích độ phức tạp

### Prefix function và KMP

Trong buildLPS, trước khi xử lý index i, len là độ dài border proper dài nhất của prefix pattern[0..i). Khi ký tự khớp, i và len tăng. Khi mismatch mà len > 0, len chuyển thành lps[len-1], nhỏ hơn giá trị cũ; khi len = 0, thuật toán ghi 0 rồi tăng i.

Trong KMPSearch, ở đầu vòng lặp, text[i-j..i) bằng pattern[0..j). Khi fallback, i giữ nguyên và j chuyển theo LPS; suffix còn khớp bằng prefix mới. Sau khi tìm thấy match, source ghi i-j rồi đặt j = lps[j-1] để vẫn tìm được match chồng lấp.

Source baseline kiểm tra pattern[j] == text[i] rồi có thể kiểm tra tiếp pattern[j] != text[i] trong cùng vòng lặp. Vì vậy một vòng có thể thực hiện hai phép so sánh ký tự. Có nhiều nhất 2n vòng; cận bảo thủ theo source là 4n phép đánh giá toán tử so sánh. Đây là cận trên để giải thích O(n), không phải cận chặt.

### Rabin–Karp và chi phí xác minh

Gọi occ là số match thật và c là số false hash-collision candidates. Hash khởi tạo tốn O(m), rolling scan tốn O(n); xác minh match thật tốn O(m·occ), còn xác minh false candidates tốn O(m·c).

- Worst case: T = O(n + m + m·occ + m·c) = O(nm).
- Với phân bố input được nêu rõ và occ cố định: E[T] = O(n + m + m·occ + m·E[c]).
- Nếu occ cũng ngẫu nhiên: E[T] = O(n + m + m·E[occ] + m·E[c]).

Muốn rút gọn expected bound cần xét đồng thời cả m·E[occ] và m·E[c]. Base 257 cố định không tự bảo đảm expected-linear time.

| Thuật toán | Thời gian | Auxiliary space | Output space |
|---|---|---:|---:|
| KMP | O(n + m + occ) | O(m) | O(occ) |
| Naive | O((n-m+1)m), worst O(nm) | O(1) | O(occ) |
| Rabin–Karp | O(n + m + m·occ + m·c), worst O(nm) | O(1) | O(occ) |

## 4. Kiểm thử và tái hiện hand trace Week 1

Các kết quả dưới đây lấy từ transcript chạy thật ở [phase3-validation-2026-12-14.txt](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/f7b4e06d1ca7e6683258a197e5fd1b70e78e94d7/docs/evidence/week-2/phase3-validation-2026-12-14.txt), dùng G++ 16.2.0, C++17, -O2 -Wall -Wextra.

| Bộ kiểm thử | Kết quả |
|---|---|
| Baseline tests kế thừa | 17/17 PASS |
| Baseline benchmark validation | 5/5 PASS; kiểm tra correctness, không phải timing |
| Week 2 core tests | 26/26 groups; 18 fixed cases và 4 collision assertions |
| Differential | 10.000 random + 10.000 match-rich inputs PASS |
| LPS properties | 10.000 patterns, độ dài tối đa 200, PASS |
| Generator/schema | 2/2 groups PASS |
| Full CSV validator | 93 cells; 2.511 raw rows; 279 medians; 93 diagnostics; 93 manifest rows; 8/8 dữ liệu hỏng bị từ chối |
| ASan/UBSan | Không khả dụng: GCC thiếu -lasan/-lubsan và không có compiler/runtime thay thế |

Week 1 trace được tái hiện bằng test: pattern abacab, prefix function [0,0,1,0,1,2], text abacababcabacab, match positions [0,9]. Ví dụ overlap aaaaa / aaa trả [0,1,2]. Hai trang trace viết tay do em cung cấp nằm ở [trang 1](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/f7b4e06d1ca7e6683258a197e5fd1b70e78e94d7/docs/evidence/week-1/hand_trace_page_1.webp) và [trang 2](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/f7b4e06d1ca7e6683258a197e5fd1b70e78e94d7/docs/evidence/week-1/hand_trace_page_2.webp).

## 5. Benchmark 93 cells

Ma trận gồm 48 random, 12 near-worst-case, 12 repeated-prefix/no-match, 16 dense-output và 5 DNA cells. Mỗi cell có một warm-up và 9 lần đo cho từng thuật toán. Median lấy từ 9 raw timings đã sắp xếp; không bỏ outlier. Tổng dữ liệu là 2.511 raw timing rows và 279 medians. Timer bao gồm search, preprocessing và tạo output vector; generation, oracle, diagnostics và CSV I/O nằm ngoài timer.

Đo trên MSYS2 UCRT64 G++ 16.2.0, Intel Core i5-12450H, Windows 10.0.26200, AC online. Mã nguồn được benchmark có SHA 14fe399f1f1866e8c180733c60a20bea60c11bef. Thời gian 68.342 giây trong transcript là tổng thời lượng build, regression, benchmark và CSV validation do script đo; đây không phải giờ làm của em.

| Nhóm input | Cells | KMP (ns) | Naive (ns) | Rabin–Karp (ns) |
|---|---:|---:|---:|---:|
| Random | 48 | 135,500 | 87,700 | 169,900 |
| Near-worst-case | 12 | 318,850 | 2,615,650 | 173,550 |
| Repeated-prefix / no-match | 12 | 392,050 | 4,879,500 | 355,100 |
| Dense output | 16 | 569,550 | 1,394,100 | 1,543,400 |
| DNA | 5 | 5,342,400 | 4,227,700 | 2,850,900 |

![Median timing theo nhóm input và độ dài pattern DNA](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/f7b4e06d1ca7e6683258a197e5fd1b70e78e94d7/docs/evidence/week-2/benchmark-full/benchmark_analysis.png)

KMP có median thấp hơn Naive ở 39/93 cells; Naive thấp hơn ở 54/93. Thuật toán có median thấp nhất là KMP ở 15 cells, Naive ở 37 và Rabin–Karp ở 41. KMP thắng 12/12 near-worst-case và 12/12 repeated-prefix cells; Naive thắng 48/48 random cells. Đây là kết quả của input và máy đã dùng trong lần chạy này.

Năm DNA pattern lengths 8, 16, 32, 64, 128 dùng chung text 1 MiB có FNV-1a d14fdf4fe58ff048; số match lần lượt là 20, 1, 1, 1, 1. Diagnostics riêng ghi 5,091,397 candidates, 0 false collisions quan sát được và 215,071,040 byte comparisons khi xác minh. Dense-output chiếm 5,091,340 matches và 215,067,784 comparisons.

Raw CSV: [raw.csv](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/f7b4e06d1ca7e6683258a197e5fd1b70e78e94d7/docs/evidence/week-2/benchmark-full/raw.csv) · Medians: [summary.csv](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/f7b4e06d1ca7e6683258a197e5fd1b70e78e94d7/docs/evidence/week-2/benchmark-full/summary.csv) · Diagnostics: [rabin_karp_diagnostics.csv](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/f7b4e06d1ca7e6683258a197e5fd1b70e78e94d7/docs/evidence/week-2/benchmark-full/rabin_karp_diagnostics.csv) · [Manifest và metadata](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/tree/f7b4e06d1ca7e6683258a197e5fd1b70e78e94d7/docs/evidence/week-2/benchmark-full)

## 6. Vấn đề phát hiện và cách giải quyết

| Vấn đề | Cách xử lý và kiểm chứng |
|---|---|
| DNA generator ban đầu tạo corpus riêng cho từng pattern | Test yêu cầu một corpus chung thất bại; generator được sửa để chèn cả năm pattern vào cùng text 1 MiB. Checksum chung và vị trí chèn được xác nhận. |
| CSV validator chấp nhận match count KMP sai nếu raw và summary của KMP tự nhất quán | Tạo mutation để tái hiện; validator được tăng cường kiểm tra ba thuật toán và identity metadata. Cả 8 trường hợp dữ liệu hỏng đều bị từ chối. |
| ASan/UBSan thiếu runtime | Ghi nhận unavailable; không tuyên bố sanitizer pass. |

## 7. Đối chiếu rubric và nội dung môn học

| Mục | Bằng chứng Week 2 | Trạng thái |
|---|---|---|
| A1 — Tiến độ và artifacts | Commits, tests, full benchmark, CSV, manifest, chart, work log | Có artifacts; giờ thực tế chờ em xác nhận |
| A2 — Hiểu bằng lời riêng | Walkthrough, complexity derivation, teach-back guide ở mục 10 | Hướng dẫn đã chuẩn bị; em cần tự thực hiện |
| A3 — Critical AI use | AI declaration ghi output được điều chỉnh, lỗi phát hiện và cách kiểm chứng | Reflection cá nhân còn chờ em viết |
| A4 — Syllabus mapping | Rubric Appendix A, Project 17 / String Algorithms; prefix function, KMP, Naive, hash verification | Chưa có syllabus chính thức để đối chiếu wording |
| A5 — Độ đầy đủ và đúng hạn | Report, portal text, Word, AI declaration, commit/evidence links | Hồ sơ được chuẩn bị; em cần rà lại trước khi nộp |

Rubric 3.1–3.2 cũng có phần defense cá nhân. Kết quả test và tài liệu hướng dẫn không thay phần em tự trình bày.

## 8. Git history và work log

Tại HEAD ccd8fdd trước lần biên tập này: 83 commits tổng cộng, 39 commits kế thừa từ baseline và 15 commits Week 2 (13 commit triển khai/benchmark cùng 2 commit closeout). Source kế thừa nằm ở baseline/; không viết lại lịch sử.

| Commit | Nội dung |
|---|---|
| [64cd4a1](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/64cd4a1476b871c08f34782a49d5d65f5f468676) | Rabin–Karp implementation |
| [8c58d78](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/8c58d789b15a20cfeeccec17cb681c22409d2a41) | Phase 1 validation |
| [fc8b078](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/fc8b0784dadab4cf00a9d56c1267d920e01f24ee) | Correct Phase 1 commit reference |
| [5ac5c00](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/5ac5c0089af4529c73d490531c5ef976fc5d3b33) | Expand KMP and Rabin–Karp tests |
| [cc785ba](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/cc785ba5927a7b1f7bd423f1026eeea220a23d6b) | Benchmark generator |
| [b9c00ed](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/b9c00edeb489cb22394709e50369aa89e4a28541) | Three-algorithm runner |
| [2817cdc](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/2817cdc7e1124dff8b0d9df4f449a134363b46e2) | Phase 2 validation |
| [d470323](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/d47032350995068e7fdbd82ed3d97f537100f5ac) | Phase 2 remote verification |
| [14fe399](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/14fe399f1f1866e8c180733c60a20bea60c11bef) | Full benchmark inputs and validation |
| [49f4ed7](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/49f4ed78115c924ba89c6b7fb87860af5ac8379c) | Full benchmark output |
| [c8ea987](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/c8ea98752c022418d030befe997c436d89c1569e) | Benchmark analysis |
| [d1ea7c2](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/d1ea7c2a3dfceff674a2afd1e9fa470918f65cdd) | Phase 3 documentation |
| [f7b4e06](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/f7b4e06d1ca7e6683258a197e5fd1b70e78e94d7) | Phase 3 push verification |
| [12470a7](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/12470a7e63413dddac6ee09713b80d8738512c96) | Week 2 closeout report and portal |
| [ccd8fdd](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/ccd8fdd4a1419d3a0e66117c278438753c520699) | Pin submission permalinks |

Biên tập cuối hồ sơ và teach-back guide được ghi ở [2b71781](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/2b71781b24311a6e5a351337965ca4fc3ac6a8f6). Commits này được thêm sau mốc 83 commits tại HEAD ccd8fdd.

### Work log

| Ngày | Công việc | Số giờ thực tế |
|---|---|---|
| 12/12/2026 | Baseline audit, Rabin–Karp, tests và complexity draft | Chờ em xác nhận |
| 13/12/2026 | Differential/LPS tests, benchmark generator/runner và smoke | Chờ em xác nhận |
| 14/12/2026 | Full benchmark, phân tích và hoàn thiện hồ sơ | Chờ em xác nhận |

Giờ thực tế do em bổ sung; không quy đổi tool runtime thành giờ làm.

## 9. AI usage và reflection cá nhân

Codex hỗ trợ tạo/sửa Rabin–Karp, tests, benchmark tools, phân tích complexity và hồ sơ. Em cho biết ChatGPT đã review 2.511 raw rows, 279 medians và 93 diagnostics; phần này được ghi nhận là review ChatGPT em báo lại. Các lỗi generator/validator và cách phát hiện nằm trong [AI Usage Log](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/2b71781b24311a6e5a351337965ca4fc3ac6a8f6/AI_USAGE_LOG.md) và [AI declaration](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/2b71781b24311a6e5a351337965ca4fc3ac6a8f6/WEEK2_AI_DECLARATION.txt).

### Reflection của em

Phần reflection này để em tự viết sau khi tự xem lại code và kết quả:

- Phần nào AI hỗ trợ hữu ích nhất, và vì sao?
- Output nào cần sửa? Test hoặc phép kiểm tra nào giúp em nhận ra?
- Em đã tự kiểm tra phần nào sau khi AI hỗ trợ?
- Lần sau em sẽ thay đổi cách dùng AI hoặc cách kiểm thử ra sao?

## 10. Hướng dẫn Individual Teach-back

Em có thể dùng thứ tự sau để luyện phần trình bày. Câu trả lời cá nhân và live modification cần làm bằng lời của em.

### 10.1 Walkthrough Rabin–Karp theo source

1. Trong byteCode, đổi char sang unsigned char rồi cộng 1 để mọi byte có mã 1–256.
2. Trước vòng quét, searchWithBase tính hash pattern, hash cửa sổ đầu và highestPower = base^(m-1) modulo 2^64.
3. Ở đầu mỗi start, windowHash biểu diễn text[start..start+m) modulo 2^64.
4. Nếu hash bằng nhau, verifier so byte từ đầu. Chỉ khi đủ m byte bằng nhau mới ghi start vào matches.
5. Trước cửa sổ kế tiếp, rolling formula trừ byte đầu, nhân base rồi cộng byte mới.
6. RabinKarpSearch gọi searchWithBase với base production 257; test seam cho phép ép collision bằng base khác.

### 10.2 Loop invariant

Trước khi xử lý mỗi start, windowHash bằng polynomial hash của text[start..start+m). Công thức rolling tạo hash chính xác của cửa sổ kế tiếp. Vì vậy không bỏ cửa sổ nào; verifier đảm bảo hash collision không trở thành false match.

### 10.3 Tính rolling hash bằng tay

Dùng pattern ab, base 257 và byteCode(a)=98, byteCode(b)=99:

- Hash ab = 98×257 + 99 = 25,285.
- highestPower = 257.
- Sau khi trượt từ ab sang ba: (25,285 − 98×257)×257 + 98 = 25,541.
- Tính trực tiếp hash ba = 99×257 + 98 = 25,541.

Hai cách ra cùng hash cho cửa sổ ba, đúng với rolling update.

### 10.4 Collision verification

Với test base 1, pattern ab và window ba có cùng hash vì 98+99 bằng 99+98. Verifier so byte đầu, thấy khác và loại candidate. Em hãy giải thích vì sao production vẫn phải xác minh byte, dù collision hiếm ở bộ benchmark.

### 10.5 Complexity derivation

- Hash pattern/cửa sổ đầu: O(m).
- Quét và cập nhật các cửa sổ: O(n).
- occ match thật có thể cần O(m·occ) byte verification.
- c false candidates có thể cần O(m·c) verification.
- Tổng: O(n + m + m·occ + m·c); output O(occ), auxiliary state ngoài output O(1).

### 10.6 Câu hỏi tự trả lời

1. WindowHash biểu diễn cửa sổ nào tại đầu mỗi vòng?
2. Hãy tính hash ab rồi rolling sang ba mà không nhìn phần trên.
3. Vì sao hash bằng nhau chưa đủ để trả vị trí match?
4. Term nào mô tả chi phí khi output có nhiều matches?
5. KMP đặt j = lps[m-1] sau match để giữ thông tin gì?
6. Điều kiện nào cần thêm trước khi rút gọn expected complexity của Rabin–Karp?
7. Em sẽ chọn phép sửa lỗi nhỏ nào để chứng minh hiểu code, và test nào xác nhận sửa đúng?

### 10.7 Reflection cá nhân sau teach-back

Em tự ghi bằng lời của mình: câu nào khó trả lời; lỗi AI/tool nào em hiểu rõ nhất; em đã tự xác minh điều gì; và bước học/kiểm thử nào em sẽ làm khác ở lần sau.

## 11. Week 3

Week 3 chưa bắt đầu. Kế hoạch sau khi Week 2 được nộp là tái lập 600 research cases, triển khai symbol-level uint16_t cho alphabet 320, kiểm chứng quantitative claim từ paper và chạy một optimization experiment có before/after. Xem [WEEK3_PLAN.md](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/12470a7e63413dddac6ee09713b80d8738512c96/docs/reports/week-2/WEEK3_PLAN.md).
