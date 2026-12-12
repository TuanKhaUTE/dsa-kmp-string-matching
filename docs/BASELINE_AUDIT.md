# Kiểm toán baseline kế thừa - Tuần 1

**Ngày kiểm tra:** 10/12/2026<br>
**Sinh viên tiếp nhận:** Trần Tuấn Kha - 23110028<br>
**Đề tài:** Knuth-Morris-Pratt String Matching

Phần audit bên dưới là ảnh chụp trạng thái baseline tại ngày 10/12/2026. Các câu “Week 2 chưa bắt đầu” và “repo private” trong phần audit diễn tả đúng thời điểm đó; cập nhật trạng thái sau này được ghi thành addendum, không sửa ngược bằng chứng lịch sử.

## Repository và nguồn xác minh

Giảng viên đã gửi URL chính xác `https://github.com/tobyasteria/KMP-String-Matching`. GitHub metadata xác nhận repository `tobyasteria/KMP-String-Matching` là public, nhánh mặc định `main`; tài khoản kết nối chỉ có quyền `pull`, không có `push`. README của repository ghi hai thành viên: Lương Anh Hào (25110017, `tobyasteria`) và Nguyễn Quốc Hào (25110018, `haonguyen457`). Source được lấy từ repository này, không dùng dự án KMP tương tự.

| Hạng mục | Kết quả đã kiểm chứng |
|---|---|
| URL nguồn | [tobyasteria/KMP-String-Matching](https://github.com/tobyasteria/KMP-String-Matching) |
| Nhánh / HEAD nguồn | `main` / `faea3a8c09ba217b797a2b40d97567538329c371` |
| Số commit reachable trên main | 39 (30 commit trên first-parent chain; phần còn lại đi qua merge ancestry) |
| Ngôn ngữ / chuẩn | C++17 theo README và source |
| Thành viên trong README | Lương Anh Hào — 25110017; Nguyễn Quốc Hào — 25110018 |
| License file | Không thấy tệp `LICENSE` trong 50 tệp được track ở HEAD; attribution và lịch sử được giữ nguyên. Việc repo nguồn public và chỉ đạo tiếp tục bài là bằng chứng bối cảnh, không phải license file. |

## Tiếp nhận vào repository cá nhân

Source snapshot được lưu dưới `baseline/`, gồm 50 tệp được track. Commit merge `36299ed78615083eb04dc0d26c37bc7760e66ba0` có parent thứ nhất `5bbb739cc0e0df78e5a84be01e336a883738b5e5` (lịch sử cá nhân trước tích hợp) và parent thứ hai là baseline SHA `faea3a8c09ba217b797a2b40d97567538329c371`. Như vậy 39 commit nguồn còn reachable, không bị squash hoặc đổi author/timestamp. Trước tích hợp đã có 19 commit cá nhân; không rewrite hoặc force-push. Không có thao tác ghi nào vào repository nguồn.

## Cây source và API đã đọc

| Thành phần | Chức năng quan sát được |
|---|---|
| `baseline/include/search.h` | Khai báo `std::vector<int> buildLPS(const std::string&)`, `KMPSearch(const std::string&, const std::string&)`, `NaiveSearch(const std::string&, const std::string&)`. |
| `baseline/src/kmp.cpp` | Tạo LPS và quét KMP. Sau match đặt `j = lps[j - 1]`, nhờ đó không bỏ các match chồng lấn. |
| `baseline/src/naive.cpp` | Thử lần lượt các start position; làm oracle đơn giản độc lập. |
| `baseline/tests/test_cases.cpp` | 12 search cases và 5 LPS cases, tổng 17 case cố định. Có empty pattern và overlap. |
| `baseline/tests/benchmark_validation.cpp` | 5 input/output validation cases; đây không phải timing benchmark. |
| `baseline/src/benchmark.cpp`, `comparison_count.cpp`, các tệp week 3 | Có chương trình benchmark/counter và tài liệu lịch sử của nhóm trước; chưa chạy lại các timing benchmark trong lần audit này. |

Các vị trí trả về là `int`, zero-based theo chỉ số `std::string` (byte/code unit), theo thứ tự tăng dần do scan trái sang phải. Với UTF-8, đây không phải chỉ số ký tự Unicode hiển thị. `KMPSearch`, `NaiveSearch` và `buildLPS` xử lý pattern rỗng bằng vector rỗng; search cũng trả vector rỗng khi pattern dài hơn text. Đây là quy ước API baseline, khác với giả định cũ `[0..n]`.

README không nêu Rabin-Karp và trong source tree không có triển khai Rabin-Karp. KMP/Naive/LPS đều có. Không kết luận về độ đúng cho mọi input chỉ từ số test.

## Build và kết quả chạy thực tế

Compiler được chuẩn bị tạm trong `tmp/msys2-toolchain` từ archive MSYS2 phát hành ngày 20/11/2026; SHA-256 archive `bd267f65e3656706d5e3b27d4f7d6c498e8ee3a54fcc3be200b7079bfc01f74a` khớp file checksum đính kèm release. Toolchain: G++ 16.2.0, UCRT64. Build dùng `-std=c++17 -O2 -Wall -Wextra -Iinclude`.

| Chạy | Kết quả |
|---|---|
| Original tests: `tests/test_cases.cpp src/naive.cpp src/kmp.cpp` | Build thành công; 17/17 PASS (12 search + 5 LPS). |
| Benchmark validation: `tests/benchmark_validation.cpp src/naive.cpp src/kmp.cpp` | Build thành công; 5/5 PASS. Không đo thời gian. |
| Kha-provided hand-trace input chạy qua hai API baseline | KMP và Naive cùng trả `[0, 9]`; ví dụ `aaaaa` / `aaa` cùng trả `[0, 1, 2]`; verifier tạm PASS. Đây là phép kiểm tra AI thực hiện trên input của sinh viên, không phải human verification. |

Command, phiên bản compiler và stdout thực tế: [baseline-validation-2026-12-10.txt](evidence/week-1/baseline-validation-2026-12-10.txt). Các test deterministic nên seed không áp dụng. Không chạy chương trình timing benchmark, không tạo hoặc ghi đè CSV lịch sử trong `baseline/results/`. `17/17` và `5/5` là lần chạy mới này, tách biệt với output lịch sử của nhóm.

## Đối chiếu yêu cầu R1-R6

| Yêu cầu | Tình trạng baseline thực tế | Phần cần làm của Kha sau khi mở Week 2 |
|---|---|---|
| R1 — KMP mọi vị trí, overlap, oracle và random differential | KMP/LPS/Naive có trong source; fixed tests cover empty/overlap; lần chạy mới 17/17; hand-trace input đối chiếu đúng. Chưa thấy 10.000 random oracle cases hoặc log mismatch trong test gốc. | Thêm differential tests có seed và thống kê thực chạy; hoàn thiện chứng minh/output complexity; chỉ sửa core nếu test chỉ ra lỗi. |
| R2 — KMP với Naive trên natural/adversarial | Cả hai thuật toán, comparison-count/benchmark source, CSV và báo cáo lịch sử tồn tại. Chưa chạy lại timing trong audit; historical numbers không được ghi là kết quả mới của Kha. | Trong Week 2 hoàn tất core counter/test nếu rubric cần; benchmark mới và median raw runs ở Week 3. |
| R3 — Rabin-Karp và collision verification | Không thấy implementation/API/test Rabin-Karp trong main baseline. | Week 2 implement theo API `std::string`/`vector<int>` phù hợp, xác minh mọi hash candidate; test true matches và forced false collisions. Tính cả O(m*occ) lẫn O(m*c). |
| R4 — Prefix property tests | `buildLPS` và 5 fixed LPS tests có; chưa thấy property/failure-chain tests ngẫu nhiên đến độ dài 200. | Week 2 thêm property + brute-force border oracle, ghi seed và số pattern thật. |
| R5 — Đọc và tái lập nghiên cứu | Có report/methodology/citations lịch sử của nhóm trước. Không có bằng chứng Kha đã tự đọc nguồn hoặc tái lập claim. | Week 3: ghi chú do Kha tự viết, protocol và kết quả riêng; tách khỏi tài liệu kế thừa. |
| R6 — Corpus ~1 MB/DNA, ít nhất 5 pattern | Baseline có natural-text benchmark và dữ liệu lịch sử; chưa xác minh bằng lần chạy audit này rằng điều kiện hiện tại 1 MiB / 5 độ dài đã được đáp ứng. | Week 3/4: tạo/chọn corpus được phép, chạy tối thiểu 5 pattern và lưu command/output/timing thật. |

## Phân tích KMP và các thiết kế còn lại

KMP baseline giữ nguyên con trỏ text, giảm trạng thái theo LPS khi mismatch và sau match để giữ overlap; tổng thời gian tuyến tính trước output, O(n+m+occ) khi trả mọi vị trí. Tuy nhiên source `KMPSearch` kiểm tra cặp ký tự một lần bằng `==` rồi có thể kiểm tra lại bằng `!=` trong nhánh `else if`; sau một match còn có thể xét ký tự text kế tiếp trong cùng vòng lặp. Vì vậy không áp dụng nguyên xi cận **2n operator evaluations** của pseudocode chỉ có một test cho mỗi nhánh. Với pseudocode/source hiện tại, mỗi vòng lặp có tối đa hai phép so sánh ký tự và số vòng lặp không quá 2n (mỗi vòng hoặc tăng i, hoặc giảm j; tổng lần giảm j không quá tổng lần tăng, tối đa n), nên cận bảo thủ là **4n phép so sánh ký tự ở cấp toán tử**. Đây là upper bound, không phải số đo; phép phân tích và wording cần dùng nhất quán với source. Độ phức tạp vẫn O(n).

Nếu Rabin-Karp có `occ` true matches và `c` false hash-collision candidates, xác minh tốn O(m*occ) cho true matches và O(m*c) cho false candidates. Rolling/hash scan tốn O(n+m); tổng `O(n + m + m*occ + m*c)` = `O(n + m + m(occ+c))`, worst-case O(nm) nếu nhiều false collisions. Fixed-base `uint64_t` wraparound không tự tạo expected-linear guarantee.

Research paper dùng alphabet size 320; API byte-based chỉ có tối đa 256 giá trị symbol. Suite đó cần kernel theo symbol dùng `std::vector<std::uint16_t>` codes 0..319 hoặc phải ghi rõ kết quả là tái lập một phần; UTF-8 nhiều byte không giữ một-symbol-per-element.

## Kế hoạch theo tuần

- **Week 1 hiện tại:** baseline audit, artifact trace, source tests và hồ sơ. Phần này không bổ sung tính năng cho source của Kha. Hand trace có hướng dẫn ChatGPT; independent teach-back/oral defense vẫn chờ. Syllabus chính thức chưa được đối chiếu.
- **Week 2 (chưa bắt đầu tại thời điểm audit 10/12):** core implementation/tests theo rubric: random oracle cho KMP/Naive/RK; thêm Rabin-Karp và collision tests; property tests cho `buildLPS`; kiểm tra empty pattern theo hợp đồng baseline; hoàn thiện proof/complexity. Week 2 không chỉ audit và không dời toàn bộ core sang Week 3.
- **Week 3:** benchmark timing raw/median, counter, research reproduction (tách riêng alphabet 320 kernel hoặc ghi rõ giới hạn), đọc và ghi chú nghiên cứu do Kha tự làm.
- **Week 4:** corpus ~1 MiB với ít nhất 5 pattern, tổng hợp kết quả, kiểm thử cuối và tự chuẩn bị defense.

**Tại thời điểm audit 10/12, Week 2 chưa bắt đầu.** Mọi dữ liệu historical trong `baseline/results/` vẫn giữ nguyên.

## Còn giới hạn / việc cần xác nhận

Các trạng thái dưới đây được ghi tại ngày audit 10/12/2026. Visibility đã được cập nhật riêng ở addendum 12/12/2026; nội dung này được giữ để bảo toàn bối cảnh audit ban đầu.

1. Chưa thấy `LICENSE` trong baseline main; giữ nguyên attribution/history. Chỉ đạo tiếp tục project được sinh viên cung cấp, nhưng không có tệp license độc lập trong source.
2. Syllabus Appendix A và mẫu báo cáo tuần chính thức chưa có trong workspace.
3. Hand trace là AI-guided/AI-reviewed; Kha chưa được ghi nhận đã hoàn thành independent teach-back/oral defense.
4. Repository cá nhân vẫn private sau khi rà soát vì reachable history có email cá nhân trong Git author metadata; giữ nguyên lịch sử khiến metadata này không thể bỏ bằng sửa file hiện tại. Baseline cũng không có LICENSE file. Xem phạm vi và kết quả ở [privacy review](evidence/week-1/privacy-review-2026-12-10.txt). Cần quyết định riêng về việc công khai metadata và làm rõ quyền chia sẻ baseline trước khi đổi visibility.

## Cập nhật trạng thái sau Week 1 — 12/12/2026

- Theo phản hồi GVHD ngày 11/12/2026 do sinh viên cung cấp, Week 1 được duyệt; commit evidence được chấp nhận. Việc này không đồng nghĩa với xác minh independent teach-back, nên không ghi là sinh viên đã hoàn tất oral defense.
- GitHub REST API read-only xác nhận repository cá nhân `TuanKhaUTE/dsa-kmp-string-matching` hiện `public`, default branch `main`. Trước khi Phase 1 bắt đầu, `git fetch origin main` xác nhận main local và remote cùng SHA `0b077ae7d95e2980b997846d1aac091a3756fd85` (0 ahead/0 behind). Không đổi visibility trong Phase 1.
- Phase 1 được mở theo yêu cầu sinh viên: implementation mới nằm ngoài `baseline/`; snapshot và source/author/history kế thừa không bị sửa. Core implementation/tests được commit ở `64cd4a1`; kết quả build/test nằm riêng trong [Week 2 evidence](evidence/week-2/core-validation-2026-12-12.txt). Chưa chạy timing benchmark/research suite.
