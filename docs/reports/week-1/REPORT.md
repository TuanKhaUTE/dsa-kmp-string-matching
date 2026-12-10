# WEEK 1 PROGRESS REPORT

## COURSE NAME: DATA STRUCTURES & ALGORITHMS

## KNUTH–MORRIS–PRATT STRING MATCHING

**Sinh viên:** Trần Tuấn Kha – 23110028
**Giảng viên hướng dẫn:** Huỳnh Xuân Phụng
**Ngày:** 11/12/2026
**Tuần:** Week 1 – tiếp nhận baseline, tìm hiểu và lập kế hoạch

## 1. Tóm tắt tiến độ

Tuần này em tiếp nhận repository baseline đúng do giảng viên gửi, đọc API/source/test, chạy lại test gốc, đối chiếu đầu vào hand trace của em với chương trình, rồi cập nhật hồ sơ và kế hoạch. Baseline đã build bằng G++ 16.2.0 với C++17; original tests đạt 17/17 và benchmark-validation đạt 5/5. Đây là test output của code kế thừa, không phải code do em viết mới.

Em đã làm hai trang hand trace theo hướng dẫn của ChatGPT và cung cấp ảnh thật. ChatGPT đã kiểm tra kết quả; chương trình baseline cũng trả cùng vị trí match trong một verifier tạm. Việc đó chưa xác nhận em có thể tự giải thích độc lập hoặc đã vượt oral defense/teach-back.

Week 1 không thêm thuật toán vào source. Week 2 chưa bắt đầu. Repository cá nhân đang private vì lịch sử có email cá nhân trong Git author metadata và baseline nguồn chưa có LICENSE; em chưa quyết định công khai các dữ liệu này hoặc xác nhận quyền chia sẻ baseline.

## 2. Repository baseline và tiếp nhận

Giảng viên gửi [tobyasteria/KMP-String-Matching](https://github.com/tobyasteria/KMP-String-Matching). README xác nhận nhóm trước gồm Lương Anh Hào (25110017) và Nguyễn Quốc Hào (25110018). Main HEAD là `faea3a8c09ba217b797a2b40d97567538329c371`, có 39 commit reachable, C++17. Source snapshot được đặt ở [`baseline/`](../../../baseline/); merge commit giữ nguyên baseline SHA làm parent thứ hai, cùng với 19 commit lịch sử cá nhân có trước khi tích hợp.

Baseline có `buildLPS`, `KMPSearch`, `NaiveSearch`; API nhận `std::string`, trả `std::vector<int>`, dùng chỉ số byte 0-based, giữ match chồng lấn. Pattern rỗng trả vector rỗng. Không tìm thấy Rabin-Karp trong source tree. Thông tin và ma trận R1-R6 chi tiết: [BASELINE_AUDIT.md](../../BASELINE_AUDIT.md).

Không có thay đổi nào được push vào repository nguồn. Baseline root không có `LICENSE` file; attribution và lịch sử nguồn được giữ nguyên. Repository cá nhân hiện vẫn private: lịch sử giữ email cá nhân ở Git author metadata, và quyền chia sẻ baseline chưa được xác định bằng license. Kết quả rà soát: [privacy evidence](../../evidence/week-1/privacy-review-2026-12-10.txt).

## 3. Bài toán em đang giải

Cho text T có n byte và pattern P có m byte, cần trả tất cả vị trí bắt đầu mà P xuất hiện liên tiếp trong T, theo thứ tự tăng dần và không bỏ match chồng lấn. Ví dụ `T = aaaaa`, `P = aaa` cho `[0,1,2]`. Trong baseline, vị trí là byte offset của `std::string`; khi dùng UTF-8, chỉ số này không đồng nghĩa ký tự Unicode hiển thị.

Theo source baseline, pattern rỗng và pattern dài hơn text trả `[]`. Vì vậy em bỏ giả định thiết kế trước đây trả `[0..n]` cho pattern rỗng.

## 4. Thuật toán và độ phức tạp

### 4.1 KMP kế thừa

`buildLPS` tạo prefix/failure table. Khi mismatch, KMP theo `lps[j-1]` mà không lùi con trỏ text; khi match hết mẫu, đặt `j = lps[m-1]` để tìm tiếp overlap. Baseline có code ở [`baseline/src/kmp.cpp`](../../../baseline/src/kmp.cpp).

Với source hiện tại, scan là O(n), preprocessing O(m), ghi output O(occ), tổng thời gian O(n+m+occ). Bảng LPS chiếm auxiliary O(m); output chiếm O(occ).

Baseline có `if (P[j] == T[i])` và có thể kiểm tra lại bằng `P[j] != T[i]` trong `else if`; sau khi tăng i, nhánh sau cũng có thể xét ký tự kế tiếp trong cùng vòng. Vì thế em không ghi cận 2n operator evaluations cho source này. Theo pseudocode/source, mỗi vòng lặp có tối đa hai phép so sánh ký tự; số vòng tối đa 2n vì mỗi vòng hoặc tăng i hoặc giảm j, tổng lượng giảm j không vượt tổng lượng tăng (tối đa n). Cận bảo thủ là 4n operator evaluations, vẫn là O(n). Đây là chứng minh upper bound, không phải phép đo số comparisons.

### 4.2 Naive Search kế thừa

Naive thử mọi start position và so sánh từ đầu pattern. Trong worst case có thể tốn O((n-m+1)m), thường ghi O(nm) khi n>=m. Cấu trúc đơn giản, có thể dùng làm oracle độc lập.

### 4.3 Rabin-Karp còn thiếu

Baseline không có Rabin-Karp; phần này được lên kế hoạch cho Week 2. Gọi `occ` là số true matches và `c` là số false hash-collision candidates. Hash/rolling scan tốn O(n+m); xác minh true matches tốn O(m*occ), còn xác minh false collisions tốn O(m*c). Tổng là `O(n+m+m*occ+m*c)` = `O(n+m+m(occ+c))`, worst case O(nm) khi nhiều false collisions. Hash bằng nhau chỉ là candidate, phải so sánh symbol thật. Fixed-base `uint64_t` modulo 2^64 không tự bảo đảm expected-linear time.

Bài báo nghiên cứu dùng alphabet size 320. Core `std::string` chỉ biểu diễn tối đa 256 giá trị byte; nếu tái lập cell 320, cần suite symbol-level dùng `std::vector<std::uint16_t>` codes 0..319. Nếu chưa có kernel đó, phải ghi rõ là tái lập một phần, không ghi đủ 600 tests.

## 5. Hand trace do em cung cấp

Pattern: `abacab`
Prefix function: `[0,0,1,0,1,2]`
Text: `abacababcabacab`
Match positions: `[0,9]`

Tại `i=7`, trạng thái `j=3` gặp `T[7]=b`, khác `P[3]=c`; KMP dùng `pi[2]=1`, so sánh lại cùng byte `b` với `P[1]`, rồi tiếp tục tại `j=2`. Con trỏ text không quay về đầu cửa sổ.

Ví dụ overlap riêng: `T=aaaaa`, `P=aaa`, vị trí `[0,1,2]`. Độ phức tạp ghi trên trace là `O(n+m+occ)`, auxiliary space `O(m)`, output space `O(occ)`.

Hai ảnh gốc không chỉnh sửa chữ viết tay:

- [Hand trace trang 1](../../evidence/week-1/hand_trace_page_1.webp)
- [Hand trace trang 2](../../evidence/week-1/hand_trace_page_2.webp)

Các ảnh do em cung cấp; em làm theo hướng dẫn ChatGPT và ChatGPT đã review. Không ghi nhận oral defense hay independent teach-back.

## 6. Build và kiểm tra baseline

Toolchain tạm: MSYS2 UCRT64, G++ 16.2.0. Commands dùng trong `baseline/`:

~~~powershell
g++ -std=c++17 -O2 -Wall -Wextra -Iinclude tests/test_cases.cpp src/naive.cpp src/kmp.cpp -o tests.exe
.\tests.exe
g++ -std=c++17 -O2 -Wall -Wextra -Iinclude tests/benchmark_validation.cpp src/naive.cpp src/kmp.cpp -o validation.exe
.\validation.exe
~~~

| Kiểm tra | Kết quả thực tế |
|---|---|
| Original automated test cases | 17/17 PASS: 12 search tests và 5 LPS tests. |
| Benchmark validation | 5/5 PASS; đây là input/output validation, không phải timing benchmark. |
| Trace input `abacab` | KMP và Naive cùng trả `[0,9]`; verifier tạm PASS. |
| Overlap input `aaaaa` / `aaa` | KMP và Naive cùng trả `[0,1,2]`; verifier tạm PASS. |
| Random seed | Không áp dụng; các bộ vừa chạy là deterministic. |
| Timing benchmark | Chưa chạy; 0 timing cells. Không ghi đè CSV kế thừa. |

Raw compiler banner/commands/stdout: [baseline-validation-2026-12-10.txt](../../evidence/week-1/baseline-validation-2026-12-10.txt). Test gốc đến từ repository nhóm trước; trace verifier là phép kiểm tra tạm của AI trên input do em cung cấp, không phải bộ test chính thức.

## 7. Syllabus mapping và rubric

Rubric cục bộ ghi Project 17 KMP matching với string algorithms, prefix function, KMP O(n+m) và naive worst case. Mapping đã gắn với source/test file baseline. Appendix A syllabus chính thức và weekly report template chưa tìm thấy, nên mapping còn tạm. Checklist chi tiết ở [RUBRIC_CHECKLIST.md](../../RUBRIC_CHECKLIST.md); matrix R1-R6 ở [BASELINE_AUDIT.md](../../BASELINE_AUDIT.md).

## 8. AI usage và cách xác minh

ChatGPT trước đó hướng dẫn cách làm hand trace và review kết quả theo thông tin em cung cấp. Codex/GPT-6 trong phiên này đọc baseline, sửa các tài liệu, chạy build/test, tạo verifier tạm cho đúng hai input trace, kiểm tra Markdown/DOCX và Git. Các kiểm tra của ChatGPT/Codex đều là AI review.

Human verification độc lập của em hoặc giảng viên chưa được ghi nhận cho phần phân tích, test output, benchmark, nghiên cứu hay syllabus. Em chưa được ghi nhận là đã đọc/reproduce paper, hoàn thành teach-back hoặc qua oral defense. Ảnh viết tay là của em, không phải ảnh AI tạo.

AI Usage Log: [AI_USAGE_LOG.md](../../../AI_USAGE_LOG.md). Các trường declaration riêng để copy portal nằm ở mục 13 bên dưới.

## 9. Syllabus mapping tóm tắt

| Chủ đề | Evidence hiện có | Phần còn lại |
|---|---|---|
| String matching / overlap | Source KMP/Naive và fixed tests | Random oracle mở rộng trong Week 2 |
| Prefix function | `buildLPS`, 5 fixed LPS tests | Random property tests, chain-to-zero |
| KMP complexity | O(n+m+occ), baseline-specific conservative 4n operator upper bound | Em tự giải thích lại; không gọi 4n là số đo |
| Naive worst case | Source + inherited historical benchmark/counter files | Timing benchmark mới có raw data trong Week 3 |

## 10. Commit evidence

Các permalinks đại diện cho hand trace, tích hợp baseline và các thay đổi đã push:

| SHA | Nội dung | Permalink |
|---|---|---|
| `fe02e48588df0e9cbd70b189b25a0ec9f1ce3411` | Thêm ảnh hand trace gốc | [commit](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/fe02e48588df0e9cbd70b189b25a0ec9f1ce3411) |
| `c785b8ada964514fc1eb9a4074360a639b61ff4c` | Tích hợp hand trace vào báo cáo Week 1 | [commit](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/c785b8ada964514fc1eb9a4074360a639b61ff4c) |
| `5bbb739cc0e0df78e5a84be01e336a883738b5e5` | Ghi privacy review và evidence trước baseline intake | [commit](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/5bbb739cc0e0df78e5a84be01e336a883738b5e5) |
| `36299ed78615083eb04dc0d26c37bc7760e66ba0` | Merge tích hợp baseline, parent thứ hai là source SHA | [commit](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/36299ed78615083eb04dc0d26c37bc7760e66ba0) |
| `e37a3ade8318711a47db62ca3386f6f960e11004` | Ghi baseline kế thừa, audit R1-R6 và kết quả validation | [commit](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/e37a3ade8318711a47db62ca3386f6f960e11004) |
| `3011e0fe2b6037684817191790328a6db5346ebb` | Ghi AI log, privacy scan và cập nhật README/rubric | [commit](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/3011e0fe2b6037684817191790328a6db5346ebb) |
| `a56c04c704312c89dc86d7896e3bc7058bb94524` | Hoàn thiện portal report Week 1 | [commit](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/a56c04c704312c89dc86d7896e3bc7058bb94524) |
| `dea4d31a326414e43cfdebd9fe58e817d43e71e8` | Đồng bộ Word report với baseline audit | [commit](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/dea4d31a326414e43cfdebd9fe58e817d43e71e8) |
| `1c155ef3576359fcaf2b8fe12b4fbfb6f5deb798` | Bổ sung liên kết commit cho portal và Word | [commit](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/1c155ef3576359fcaf2b8fe12b4fbfb6f5deb798) |
| `46f9e2105b626ecf947c6697078a2433564856d0` | Ghi validation Week 1 cuối cùng | [commit](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/46f9e2105b626ecf947c6697078a2433564856d0) |
| `e032d2d762267e5b9a9409d91eb1928130baf1f1` | Đồng bộ portal và AI log với remote state | [commit](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/e032d2d762267e5b9a9409d91eb1928130baf1f1) |
| `faea3a8c09ba217b797a2b40d97567538329c371` | Baseline source main | [source commit](https://github.com/tobyasteria/KMP-String-Matching/commit/faea3a8c09ba217b797a2b40d97567538329c371) |

Các commit audit, AI/privacy, portal và Word trong bảng đã được tạo sau validation. Push thường đầu tiên đưa `main` tới `46f9e2105b626ecf947c6697078a2433564856d0`; commit portal/AI closeout `e032d2d762267e5b9a9409d91eb1928130baf1f1` sau đó được push fast-forward. Ngay sau push đó, `git ls-remote` xác nhận remote `HEAD` và `main` cùng tại SHA `e032d2d762267e5b9a9409d91eb1928130baf1f1`; repository vẫn private. Full log: [main commit history](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commits/main).

## 11. Rubric Week 1 và mục còn thiếu

- **A1 – tiến độ/artifact:** có hai ảnh thật, source baseline được xác minh, original tests/validation và trace comparator đã chạy; trace có hướng dẫn AI.
- **A2 – teach-back:** còn chờ em tự diễn đạt và trả lời độc lập.
- **A3 – AI log:** đã ghi AI tools, output, checks và phân biệt AI review/human verification; em cần rà soát declaration trước khi nộp.
- **A4 – syllabus:** mapping Project 17 hiện tạm vì thiếu Appendix A chính thức.
- **A5 – đủ mục/đúng hạn:** portal và Word có nội dung, evidence/commit links; còn student review, teach-back và quyết định quyền công khai/permission đối với baseline.

## 12. Week 2 plan (chưa bắt đầu)

1. Rerun original suite trước thay đổi.
2. Bổ sung random differential tests cho KMP/Naive/RK và log số case/mismatch.
3. Implement Rabin-Karp theo API baseline, có true-match/false-collision verification tests.
4. Thêm LPS property/failure-chain tests cho pattern tối đa 200.
5. Xác minh output/API/empty pattern và proof theo source; chạy toàn bộ test trước khi bắt đầu timing.

Không có implementation Week 2 trong report này.

## 13. AI declaration fields cho portal

| Trường portal | Nội dung khai báo |
|---|---|
| **AI tool(s)** | ChatGPT (theo tương tác sinh viên cung cấp); Codex desktop; GitHub connected tools; web search; PowerShell/Git cho kiểm tra repo và chạy lệnh. |
| **Model/version** | Phiên ChatGPT review trước không có model/version được cung cấp. Codex runtime hiển thị GPT-6; build cụ thể không được cung cấp. |
| **Prompt(s) used** | Yêu cầu sửa các phát hiện review về Rabin-Karp/KMP/alphabet 320; tích hợp ảnh hand trace thật; tiếp nhận đúng baseline do giảng viên cung cấp; audit R1-R6; chạy build/tests/trace verification; cập nhật docs/Word/portal; kiểm tra quyền riêng tư trước khi public; không bắt đầu Week 2 hoặc tạo evidence giả. |
| **AI-generated output** | Bản nháp tài liệu/portal, thiết kế và kế hoạch; review ảnh trace; audit source/API/test; verifier tạm; build/test commands và evidence; nội dung report/Word và checklist. Hai ảnh chữ viết tay do em cung cấp, không do AI tạo. |
| **How output was modified** | Tài liệu được cập nhật theo source/API/output thật. Em cần tự rà, sửa thành lời của mình và xác nhận nội dung trước khi nộp. Ảnh gốc không bị chỉnh sửa. |
| **Verification method** | G++ 16.2.0 build C++17; original test output 17/17; benchmark-validation 5/5; verifier trace KMP/Naive PASS; Markdown links, git diff, DOCX XML/style/images. |
| **Human verification** | Chưa có xác minh độc lập được ghi nhận từ em/giảng viên cho proof, tests, nghiên cứu hay syllabus. Teach-back/oral defense chưa hoàn thành. |
| **Limitations** | Timing benchmark chưa chạy; syllabus/template chính thức chưa có; research claim chưa được em đọc/reproduce; bản Word cuối chưa render trực quan; history có email cá nhân trong author metadata và baseline chưa có LICENSE nên repo vẫn private. |

## 14. Phần cá nhân cần em tự hoàn thành trước khi nộp

Các câu dưới đây chỉ là khung tự ôn, không phải lời giải thích đã được em xác nhận độc lập:

1. Vì sao sau match KMP đặt `j = lps[m-1]` để không bỏ overlap?
2. Vì sao pattern rỗng trong baseline trả vector rỗng?
3. Nêu một input làm Naive kiểm tra nhiều lần cùng prefix.
4. Vì sao Rabin-Karp cần xác minh hash candidate, và chi phí xác minh true matches/false collisions là gì?
5. Em tự giải thích cách lần theo failure link tại i=7 trong hand trace.

Em cần tự trả lời/viết lại bằng lời mình; báo cáo này không tuyên bố đã làm xong phần đó.
