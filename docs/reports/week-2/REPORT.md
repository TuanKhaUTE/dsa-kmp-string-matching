# WEEK 2 PROGRESS REPORT

## COURSE NAME: DATA STRUCTURES & ALGORITHMS

## KNUTH–MORRIS–PRATT STRING MATCHING

**Sinh viên:** Trần Tuấn Kha – 23110028<br>
**GVHD:** Huỳnh Xuân Phụng<br>
**Ngày báo cáo:** 14/12/2026<br>
**Repository:** [TuanKhaUTE/dsa-kmp-string-matching](https://github.com/TuanKhaUTE/dsa-kmp-string-matching) — Public

## 1. Phản hồi Week 1 và mục tiêu Week 2

Theo thông tin em báo lại, Week 1 được thầy duyệt ngày 11/12/2026. Email hoặc portal gốc không được mở lại để xác minh độc lập. Nội dung feedback được ghi trong lịch sử trao đổi em cung cấp nhắc em chuẩn bị ba thuật toán KMP, Naive và Rabin–Karp; ma trận benchmark 93 cells; phương án symbol-level cho alphabet 320; commit theo từng phần; và tự ghi ít nhất 8 giờ làm việc mỗi tuần. Mốc 8 giờ là yêu cầu được ghi lại, không phải số giờ em đã xác nhận hoàn thành.

Mục tiêu kỹ thuật Week 2 là bổ sung Rabin–Karp vào repository cá nhân, giữ nguyên KMP/Naive và lịch sử baseline của nhóm trước, kiểm tra correctness bằng edge/collision/differential/property tests, rồi đo đủ core matrix cho ba thuật toán. Phần thuật toán và benchmark kỹ thuật đã chạy; giờ làm của em, reflection cá nhân và teach-back vẫn chờ em xác nhận.

## 2. Nguồn kế thừa và phần triển khai Week 2

Baseline được giữ trong thư mục `baseline/`, cùng source và lịch sử tác giả gốc; em không nhận công viết KMP/Naive hoặc các commit nhóm trước. Em đã thêm `RabinKarpSearch` ở [`src/rabin_karp.cpp`](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/12470a7e63413dddac6ee09713b80d8738512c96/src/rabin_karp.cpp), test/harness bên ngoài `baseline/`, và không sửa `baseline/` hay `baseline/results/`.

Rabin–Karp tính polynomial hash modulo `2^64` bằng `uint64_t`, base 257; mỗi `char` được đổi qua `unsigned char` rồi cộng 1. Khi hash trùng, thuật toán xác minh từng byte trước khi thêm offset vào output. API giữ hợp đồng baseline: `std::string` vào, `std::vector<int>` trả về, byte offset zero-based tăng dần, cho phép overlap; pattern rỗng hoặc dài hơn text trả vector rỗng. Do API kế thừa dùng `int`, độ dài/vị trí vượt `INT_MAX` chưa được xác nhận hỗ trợ.

## 3. Walkthrough, invariants và complexity

### Prefix function và KMP

Trong `buildLPS`, trước khi xử lý index `i`, `len` là độ dài border proper dài nhất của prefix `pattern[0..i)`. Khi ký tự khớp, cả `i` và `len` tăng. Khi mismatch mà `len>0`, `len=lps[len-1]` giảm strict; khi `len==0`, ghi 0 và tăng `i`. `i` chỉ đi tới trước, còn failure-link fallback không quét lại prefix đã loại.

Trong `KMPSearch`, tại đầu vòng lặp, đoạn `text[i-j..i)` bằng `pattern[0..j)`, với `0<=j<m`. Nếu fallback xảy ra, `i` không giảm và LPS bảo đảm suffix còn lại tương ứng với prefix mới. Khi tìm thấy match, source ghi `i-j` rồi đặt `j=lps[m-1]`, nhờ đó không bỏ qua match overlap.

Source baseline có hai phép so sánh ký tự có thể chạy trong cùng vòng lặp: `pattern[j] == text[i]` rồi đến `pattern[j] != text[i]`. Nếu phép so sánh đầu mismatch, cặp ký tự ấy được xét lại; nếu match, phép so sánh sau có thể xét byte kế tiếp. Gọi `q` là số vòng. Mỗi vòng hoặc tăng `i`, hoặc khi `i` không tăng thì giảm `j` nghiêm ngặt. Có nhiều nhất `n` lần tăng `i`; tổng lần giảm `j` bị chặn bởi tổng lần tăng `j`, tối đa `n`, nên `q<=2n`. Mỗi vòng có nhiều nhất hai phép so sánh ký tự, do đó cận bảo thủ theo đúng source là `4n` operator evaluations, không phải `2n`. Đây là cận trên, không phải số đo hay cận chặt. Tổng KMP vẫn là `O(n+m+occ)`, auxiliary space `O(m)`, output space `O(occ)`.

### Naive Search

Naive thử từng start position và so pattern từ đầu. Mỗi vị trí tốn tối đa `m` so sánh nên worst case `O((n-m+1)m)`, thường ghi `O(nm)` khi `n>=m`. Nó được dùng làm oracle đơn giản cho differential tests.

### Rabin–Karp

Gọi `occ` là số match thật và `c` là số false hash-collision candidates. Khởi tạo hash tốn `O(m)`, rolling scan `O(n)`, mỗi match thật cần tối đa `m` byte comparisons và mỗi false candidate cũng cần tối đa `m` comparisons. Vì vậy:

`T = O(n + m + m*occ + m*c)`.

Với một phân bố input được nêu rõ và `occ` cố định (hoặc đã điều kiện hóa), `E[T] = O(n + m + m*occ + m*E[c])`. Nếu `occ` cũng ngẫu nhiên thì `E[T] = O(n + m + m*E[occ] + m*E[c])`. Muốn rút gọn thành `O(n+m+E[occ])` cần điều kiện cho cả hai verification terms: `m*E[occ] = O(n+E[occ])` và `m*E[c] = O(n+E[occ])`. Hash base 257 cố định không chứng minh các điều kiện đó. Worst case là `O(nm)`; output space `O(occ)`, auxiliary state ngoài output `O(1)`.

Chi tiết source-level reasoning nằm trong [COMPLEXITY_ANALYSIS.md](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/12470a7e63413dddac6ee09713b80d8738512c96/docs/reports/week-2/COMPLEXITY_ANALYSIS.md). Source KMP kế thừa: [`baseline/src/kmp.cpp`](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/f7b4e06d1ca7e6683258a197e5fd1b70e78e94d7/baseline/src/kmp.cpp); source mới: [`src/rabin_karp.cpp`](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/12470a7e63413dddac6ee09713b80d8738512c96/src/rabin_karp.cpp).

## 4. Automated test results

Validation transcript ghi lại command, compiler, seed, commit và stdout: [Phase 3 validation output](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/f7b4e06d1ca7e6683258a197e5fd1b70e78e94d7/docs/evidence/week-2/phase3-validation-2026-12-14.txt).

| Suite | Kết quả thực tế |
|---|---|
| Original baseline tests | 17/17 PASS. Đây là tests kế thừa. |
| Baseline benchmark validation | 5/5 PASS; kiểm tra correctness, không đo thời gian. |
| Week 2 core tests | 26/26 groups PASS; gồm 18 fixed cases và 4 collision assertions. |
| Differential checks | 10.000 random + 10.000 match-rich inputs PASS; seeds và phân bố scenario nằm trong transcript. |
| LPS properties | 10.000 patterns, độ dài 0–200, PASS. |
| Generator/schema checks | 2/2 groups PASS. |
| Full benchmark output validator | 93 cells, 2.511 raw rows, 279 medians, 93 diagnostics, 93 manifest rows; 8/8 cố ý làm hỏng CSV bị từ chối. |
| ASan / UBSan | Unavailable: GCC thiếu `-lasan` và `-lubsan`; compiler/runtime thay thế không có trong môi trường. Không tính là PASS. |

Week 1 hand-trace input `abacababcabacab` / `abacab` được test lại với prefix function `[0,0,1,0,1,2]` và positions `[0,9]`; overlap `aaaaa` / `aaa` trả `[0,1,2]`. Ảnh viết tay gốc do em cung cấp: [trang 1](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/f7b4e06d1ca7e6683258a197e5fd1b70e78e94d7/docs/evidence/week-1/hand_trace_page_1.webp), [trang 2](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/f7b4e06d1ca7e6683258a197e5fd1b70e78e94d7/docs/evidence/week-1/hand_trace_page_2.webp). Automated reproduction là kết quả test do tool chạy, không thay thế phần em tự giải thích.

## 5. Full benchmark: phương pháp và kết quả

Ma trận có 93 input cells: 48 random, 12 near-worst-case, 12 repeated-prefix/no-match, 16 dense-output và 5 DNA. Mỗi thuật toán/cell có một warm-up và 9 lượt đo; báo median lấy từ raw samples thứ 5 sau khi sắp xếp. Tổng là `93 × 3 × 9 = 2,511` raw timings và 279 median rows. Search call gồm preprocessing và tạo output vector; input generation, oracle, checksum, CSV I/O và Rabin–Karp diagnostics nằm ngoài timer. Không loại outlier.

Lệnh chạy đã ghi trong [validation transcript](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/f7b4e06d1ca7e6683258a197e5fd1b70e78e94d7/docs/evidence/week-2/phase3-validation-2026-12-14.txt). Môi trường là MSYS2 UCRT64 G++ 16.2.0, `-std=c++17 -O2 -Wall -Wextra`, Windows 10.0.26200, Intel Core i5-12450H, AC online. Source measured at `14fe399f1f1866e8c180733c60a20bea60c11bef`. Raw/summary/diagnostic CSV, manifest và metadata được giữ tại [`benchmark-full/`](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/tree/f7b4e06d1ca7e6683258a197e5fd1b70e78e94d7/docs/evidence/week-2/benchmark-full); không chạy lại để ghi đè dữ liệu.

| Family | Cells | KMP median of cell medians (ns) | Naive (ns) | Rabin–Karp (ns) |
|---|---:|---:|---:|---:|
| Random | 48 | 135,500 | 87,700 | 169,900 |
| Near-worst-case | 12 | 318,850 | 2,615,650 | 173,550 |
| Repeated-prefix / no-match | 12 | 392,050 | 4,879,500 | 355,100 |
| Dense output | 16 | 569,550 | 1,394,100 | 1,543,400 |
| DNA | 5 | 5,342,400 | 4,227,700 | 2,850,900 |

![Benchmark medians by input family and DNA pattern length](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/f7b4e06d1ca7e6683258a197e5fd1b70e78e94d7/docs/evidence/week-2/benchmark-full/benchmark_analysis.png)

KMP median thấp hơn Naive ở 39/93 cells; Naive thấp hơn ở 54/93. Median thấp nhất duy nhất theo cell thuộc KMP 15 lần, Naive 37, Rabin–Karp 41. KMP thắng Naive 12/12 near-worst-case và 12/12 repeated-prefix/no-match cells; Naive thắng 48/48 random cells. Đây là các kết quả trên input, compiler và máy nêu trên, không phải kết luận thuật toán nào luôn nhanh hơn.

Năm DNA cells dùng chung corpus 1 MiB, FNV-1a `d14fdf4fe58ff048`; năm độ dài pattern là 8, 16, 32, 64, 128 bytes. Lần chạy có số match tương ứng 20, 1, 1, 1, 1. Rabin–Karp có median thấp nhất cả năm cells trong run này, nhưng cỡ mẫu nhỏ và chỉ một corpus nên không khái quát ra dữ liệu DNA khác.

Diagnostics ở lượt riêng không instrument timing: 5,091,397 candidates, 5,091,397 true matches, 0 false collisions quan sát được và 215,071,040 verifier byte comparisons. Dense-output family chiếm 5,091,340 matches và 215,067,784 comparisons, minh họa chi phí `O(m*occ)`. Không thấy collision trong các input timing không làm mất nhu cầu xét `O(m*c)`; collision tests ép base 1 để xác nhận false candidate bị verifier loại.

Hạn chế tái lập: PRNG dùng `std::mt19937_64` và `std::uniform_int_distribution`; dãy có thể khác giữa các standard library. Manifest checksums nhận diện input thực tế; FNV-1a không phải checksum mật mã. Ma trận byte có alphabet tối đa 256. Research suite 600 cases và alphabet 320 chưa chạy; cần kernel symbol-level `uint16_t`, không UTF-8 encode 320 giá trị thành byte.

Chi tiết tables/chart/cell analysis: [BENCHMARK_ANALYSIS.md](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/12470a7e63413dddac6ee09713b80d8738512c96/docs/reports/week-2/BENCHMARK_ANALYSIS.md).

## 6. Vấn đề phát hiện, điều chỉnh và kiểm chứng

1. DNA generator ban đầu cấp text riêng cho từng pattern, không đúng yêu cầu một corpus chung. Generator test thất bại vì điều kiện common corpus chưa đạt; generator được sửa để chèn đủ năm pattern vào cùng một text. Kiểm chứng xác nhận năm cells cùng checksum corpus và test pattern/offset qua Naive oracle.
2. CSV validator ban đầu chấp nhận một biến thể trong đó match count của KMP khác hai thuật toán nhưng raw/summary KMP vẫn tự nhất quán. Một CSV cố ý sửa đã tái hiện lỗi. Validator được bổ sung kiểm tra đồng thuận giữa ba thuật toán cùng identity metadata; 8 trường hợp corruption đều bị từ chối.
3. ASan/UBSan build thử không tạo được binary vì thiếu runtime libraries. Kết quả được ghi là unavailable; regression thường vẫn chạy, nhưng sanitizer không được tính là đã kiểm tra.

Hai lỗi đầu là lỗi trong AI/tool-created generator/validator flow, được phát hiện bằng test âm có chủ đích và sửa bằng test/validation bổ sung. Em chưa cung cấp bằng chứng rằng chính em đã độc lập phát hiện hoặc xác minh những lỗi này.

## 7. Syllabus mapping và rubric checklist

Rubric PDF mục 3.1 yêu cầu core routine chạy được, test tái hiện Week 1 trace, complexity derivation draft, ghi nhận một AI output sai/thiếu cùng cách phát hiện, và teach-back cá nhân. Mục 3.2 chấm A1 evidence, A2 own-words/teach-back, A3 critical AI use, A4 syllabus linkage, A5 completeness/timeliness. Trong rubric Appendix A, Project 17 là KMP matching, thuộc String Algorithms; yêu cầu khái niệm prefix function, `O(n+m)`, naive worst case `O(nm)` và câu hỏi STRING.

| Tiêu chí | Bằng chứng | Trạng thái |
|---|---|---|
| A1 — Tiến độ và artifacts | Implementation/test/benchmark commits; logs, CSV, manifest, analysis và chart. | Có evidence kỹ thuật; giờ của em chưa cung cấp. |
| A2 — Giải thích riêng / teach-back | Walkthrough và invariants có trong báo cáo để ôn. | Em còn phải tự giải thích và làm live modification không có gợi ý. |
| A3 — Critical AI use | AI log ghi lỗi generator/validator, test phát hiện, cách sửa và giới hạn. | Evidence kỹ thuật có; reflection cá nhân của em còn chờ. |
| A4 — Syllabus linkage | Rubric Appendix A, Project 17 String Algorithms; LPS/failure links, KMP, Naive, hash verification và complexity. | Chưa đối chiếu wording với syllabus chính thức vì chưa có bản syllabus. |
| A5 — Completeness/timeliness | Báo cáo, portal, AI declaration, commits và evidence links. | Technical closeout chuẩn bị xong; em cần rà lại nội dung trước khi nộp. |
| B1 — Correctness | Fixed, trace, edge, collision, differential, LPS suites. | Tool tests PASS theo transcript. |
| B2 — Implementation/analysis | Rabin–Karp source, invariants, derivation và complexity. | Có bản phân tích; teach-back cá nhân vẫn chờ. |
| B3 — Experiments | 93-cell full run, 2,511 raw, medians, diagnostics, DNA corpus và chart. | Đã chạy; giới hạn benchmark được nêu. |
| B4 — Code/docs/history | 81 commit trước closeout, baseline/history được giữ; 13 commit Week 2. | Không rewrite hoặc force-push. |

Rubric cũng nêu defense cá nhân/live modification; phần đó không được tính là hoàn thành nhờ report hoặc AI-generated test output.

## 8. Commit evidence và work log

HEAD trước closeout là [`f7b4e06`](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/f7b4e06d1ca7e6683258a197e5fd1b70e78e94d7). Repository có 81 commit; 13 commit Week 2 là từ `64cd4a1` đến `f7b4e06`. Các commit từng bước gồm core implementation, tests, generator/runner, validation, benchmark data và analysis. Bảng đầy đủ SHA/link được giữ trực tiếp trong [`WEEK2_PORTAL_SUBMISSION.txt`](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/12470a7e63413dddac6ee09713b80d8738512c96/WEEK2_PORTAL_SUBMISSION.txt); thay đổi closeout sẽ có commit riêng.

| Hạng mục | Thời gian sinh viên | Thời gian công cụ đo được |
|---|---|---|
| Phase 1 core | Chưa được em cung cấp | Build/test run riêng 7.937 giây theo Stopwatch. |
| Phase 2 harness/smoke | Chưa được em cung cấp | Build/test/smoke 22.236 giây theo script. |
| Phase 3 regression/full benchmark/CSV validation | Chưa được em cung cấp | Build + regression + 93-cell run + validation: 68.342 giây. |

Các thời gian này đo script/tool, không phải giờ làm của em và không cộng vào yêu cầu 8 giờ. Chi tiết command, seed, compiler và output ở [WORK_LOG.md](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/12470a7e63413dddac6ee09713b80d8738512c96/docs/reports/week-2/WORK_LOG.md).

## 9. AI usage và phần em cần tự hoàn thiện

Codex hỗ trợ sửa/viết code, tests, benchmark harness, phân tích, tài liệu và kiểm tra artifacts. Em báo rằng ChatGPT đã kiểm tra độc lập 2,511 raw rows, 279 medians, 93 diagnostics và các phép so sánh, không tìm thấy sai lệch; đó là review do em tường thuật. Workspace hiện có tool output và validator riêng, nhưng em chưa cung cấp bản trao đổi ChatGPT để kiểm tra lại từng bước review đó.

AI/tool đã phát hiện và điều chỉnh các lỗi generator/validator nêu ở mục 6. Các command/test/chart và link checks trong repository là tool validation; không phải xác nhận của em. Chi tiết công cụ, prompt, output, chỉnh sửa và verification nằm trong [AI_USAGE_LOG.md](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/12470a7e63413dddac6ee09713b80d8738512c96/AI_USAGE_LOG.md) và [WEEK2_AI_DECLARATION.txt](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/12470a7e63413dddac6ee09713b80d8738512c96/WEEK2_AI_DECLARATION.txt).

### Phần cá nhân còn chờ em

- Tự viết lại KMP/Rabin–Karp invariant và complexity bằng lời của em, không chép từ draft.
- Giải thích vì sao source KMP có thể có hai phép so sánh ký tự trong một vòng lặp và live-fix một off-by-one/mismatch bug không dùng AI.
- Tự ghi số giờ thực tế, nếu có; không dùng thời gian tool.
- Viết reflection riêng: AI hỗ trợ chỗ nào, output nào sai/thiếu, em đã tự kiểm tra ra sao và lần sau sẽ đổi điều gì.
- Chỉ đánh dấu teach-back/independent verification hoàn tất sau khi em thực sự thực hiện.

## 10. Week 3 plan — chưa bắt đầu

Kế hoạch là (1) tái lập research suite 600 cases; (2) làm kernel symbol-level với `uint16_t` để hỗ trợ alphabet 320; (3) kiểm chứng claim định lượng của paper bằng protocol và dữ liệu gốc; (4) thử một optimization với before/after cùng điều kiện; (5) so sánh kết quả thực nghiệm với lý thuyết. Chưa có Week 3 code, run hay kết quả trong closeout này. Chi tiết: [WEEK3_PLAN.md](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/12470a7e63413dddac6ee09713b80d8738512c96/docs/reports/week-2/WEEK3_PLAN.md).
