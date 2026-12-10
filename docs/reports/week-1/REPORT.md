# WEEK 1 PROGRESS REPORT

## COURSE NAME: DATA STRUCTURES & ALGORITHMS

## KNUTH–MORRIS–PRATT STRING MATCHING

Sinh viên: Trần Tuấn Kha – 23110028; Giảng viên hướng dẫn: Huỳnh Xuân Phụng; Ngày: 11/12/2026.
Phạm vi: Week 1; Week 2 chưa bắt đầu

## 1. Tiến độ và baseline

Tuần này em tiếp nhận baseline đúng do giảng viên gửi, đọc source/API/test và chạy lại các kiểm tra gốc. Kết quả được phân biệt với phần em làm: baseline là source kế thừa của nhóm trước; công việc Week 1 của em là audit, kiểm tra đầu vào hand trace, lập kế hoạch và hoàn thiện hồ sơ. Em không nhận công viết baseline.

Repository nguồn [tobyasteria/KMP-String-Matching](https://github.com/tobyasteria/KMP-String-Matching) có main tại faea3a8c09ba217b797a2b40d97567538329c371, 39 commit reachable và C++17. README nguồn ghi Lương Anh Hào (25110017) và Nguyễn Quốc Hào (25110018). Em giữ attribution và lịch sử; không push vào repository nguồn. Tích hợp local nằm trong [baseline snapshot](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/tree/f04ab24a7153afd3739eb120c1240ca02daa6123/baseline).

API baseline có buildLPS, KMPSearch và NaiveSearch; nhận std::string, trả std::vector<int> với byte offsets 0-based tăng dần, bao gồm match chồng lấn. Pattern rỗng và pattern dài hơn text trả vector rỗng. Baseline chưa có Rabin-Karp. Ma trận yêu cầu R1-R6 và source audit nằm trong [BASELINE_AUDIT.md](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/f04ab24a7153afd3739eb120c1240ca02daa6123/docs/BASELINE_AUDIT.md).

Trước lần cập nhật hồ sơ này, lịch sử có 67 commit reachable. Các commit hiện có được giữ nguyên; thay đổi hiện tại chỉ bổ sung tài liệu và file nộp. Repository cá nhân tiếp tục private vì author history có email cá nhân và baseline nguồn không có LICENSE; chưa xác định đủ quyền để công khai baseline. Phạm vi scan được ghi trong [privacy review](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/f04ab24a7153afd3739eb120c1240ca02daa6123/docs/evidence/week-1/privacy-review-2026-12-10.txt).

## 2. Bài toán và phân tích thuật toán

Em cần tìm mọi vị trí bắt đầu mà pattern P xuất hiện liền nhau trong text T, theo thứ tự tăng dần và vẫn trả match chồng lấn. Ví dụ T=aaaaa, P=aaa cho [0,1,2]. Baseline đo vị trí theo byte của std::string; với UTF-8, đây không phải vị trí ký tự Unicode hiển thị. Prefix function của baseline trả vector rỗng khi pattern rỗng.

KMP tiền xử lý LPS trong O(m), quét text trong O(n), và ghi kết quả trong O(occ), tổng O(n+m+occ). Auxiliary space là O(m); output space là O(occ). Source baseline kiểm tra ký tự bằng == và có thể kiểm tra lại bằng != trong cùng vòng lặp. Theo source/pseudocode này, số vòng lặp không quá 2n: mỗi vòng hoặc tăng i, hoặc giảm j; tổng lần giảm j không vượt tổng lần tăng j, tối đa n. Mỗi vòng có tối đa hai phép so sánh ký tự, nên dùng cận bảo thủ 4n operator evaluations. Đây là upper bound, không phải số đo; không dùng cận 2n cho source này. Source: [kmp.cpp](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/f04ab24a7153afd3739eb120c1240ca02daa6123/baseline/src/kmp.cpp).

Naive Search thử lần lượt các vị trí, worst case O((n-m+1)m), thường viết O(nm) khi n>=m. Có thể dùng làm oracle đơn giản, độc lập với LPS.

Rabin-Karp chưa có trong baseline. Trong kế hoạch, nếu có occ true matches và c false hash-collision candidates thì scan/hash rolling tốn O(n+m), xác minh true matches tốn O(m*occ), false collisions tốn O(m*c). Tổng O(n+m+m*occ+m*c), worst case O(nm). Hash bằng nhau chỉ tạo candidate; phải so sánh symbol thật. Đây là phân tích/kế hoạch, không phải kết quả triển khai.

Bài báo nghiên cứu dùng alphabet size 320, vượt quá 256 giá trị byte của std::string. Để tái lập cell này, kế hoạch dùng kernel symbol-level với std::vector<std::uint16_t>, mã 0..319; UTF-8 nhiều byte không được xem là một symbol. Nếu kernel chưa được triển khai và kiểm thử, kết quả phải ghi là tái lập một phần. Nguồn: [bài báo 2024](https://doi.org/10.1007/s42979-024-02679-7).

## 3. Hand trace do em cung cấp

| Thành phần | Giá trị |
|---|---|
| Pattern | abacab |
| Prefix function | [0,0,1,0,1,2] |
| Text | abacababcabacab |
| Match positions | [0,9] |

Tại i=7, j=3, byte b khác P[3]=c. Em dùng pi[2]=1, so sánh lại cùng byte với P[1], rồi tiếp tục tại j=2; con trỏ text không quay về đầu cửa sổ. Ví dụ overlap riêng T=aaaaa, P=aaa cho [0,1,2]. Trace ghi O(n+m+occ) time, O(m) auxiliary space và O(occ) output space.

Em viết hai trang theo hướng dẫn ChatGPT và cung cấp ảnh thật; ChatGPT đã review kết quả. Đây là AI-guided/AI-reviewed trace, không phải bằng chứng independent teach-back hoặc oral defense. Ảnh gốc được giữ nguyên: [trang 1](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/f04ab24a7153afd3739eb120c1240ca02daa6123/docs/evidence/week-1/hand_trace_page_1.webp) và [trang 2](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/f04ab24a7153afd3739eb120c1240ca02daa6123/docs/evidence/week-1/hand_trace_page_2.webp).

## 4. Kiểm tra baseline đã chạy

Toolchain là MSYS2 UCRT64, G++ 16.2.0. Build flags: -std=c++17 -O2 -Wall -Wextra -Iinclude.

| Kiểm tra | Kết quả thật |
|---|---|
| Original automated tests | 17/17 PASS: 12 search và 5 LPS cases. |
| Benchmark validation | 5/5 PASS; chỉ kiểm tra input/output, không đo thời gian. |
| Input trace abacab | KMP và Naive cùng trả [0,9]; verifier tạm PASS. |
| Overlap aaaaa / aaa | KMP và Naive cùng trả [0,1,2]; verifier tạm PASS. |
| Seed | Không áp dụng; inputs deterministic. |
| Timing benchmark | Chưa chạy; 0 timing cells. |

Raw commands/stdout: [baseline-validation-2026-12-10.txt](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/f04ab24a7153afd3739eb120c1240ca02daa6123/docs/evidence/week-1/baseline-validation-2026-12-10.txt). Các test gốc thuộc baseline kế thừa; trace verifier là kiểm tra AI tạm trên input em cung cấp. Không có thay đổi nào ghi đè baseline/results/.

## 5. Test Plan dự kiến — chưa chạy

Các mục sau là kế hoạch cho giai đoạn tiếp theo; chưa chạy và không được tính là kết quả Week 1.

- Differential testing: mục tiêu 10.000 cặp T/P; |T| từ 0..500, |P| từ 0..200, alphabet {a,b,c,d}, seed 0x4B4D505F32303236. So sánh toàn bộ vector của KMP, Naive và Rabin-Karp với Naive làm oracle độc lập. Ghi số inputs thực chạy và mismatch đầu tiên.
- LPS property tests: mục tiêu 10.000 patterns độ dài 0..200, seed 0x50495F50524F5031. Kiểm tra kích thước vector, 0<=pi[i]<=i, longest proper prefix/suffix bằng brute-force oracle trên các mẫu kiểm tra, và failure link giảm nghiêm ngặt tới 0.
- Collision tests: tạo test seam để ép hash candidate trùng fingerprint nhưng symbol khác; false candidate không được trả ra. Kiểm tra true match và false collision đều được xác minh symbol-by-symbol; ghi hash_candidate_count, false_collision_count và verification_symbol_comparisons.
- Edge cases: empty text, empty pattern theo hợp đồng baseline (trả []), pattern dài hơn text, một ký tự, exact match, không match, nhiều match, overlap và pattern/text periodic.
- Adversarial inputs: T=a^n, P=a^(m-1)b cho mismatch/fallback dài; T=a^n, P=a^m cho output dày; so sánh KMP/Naive/Rabin-Karp bằng cùng input.
- Khi chạy, lưu command, compiler/version, commit SHA, seed, dữ liệu và stdout/stderr. Chỉ báo số pass/mismatch từ log thực tế.

Chi tiết hiện có: [TEST_PLAN.md](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/f04ab24a7153afd3739eb120c1240ca02daa6123/docs/TEST_PLAN.md).

## 6. Benchmark Plan dự kiến — chưa chạy

Core suite dự kiến có 93 cells. Mỗi cell dùng cùng input cho KMP, Naive và Rabin-Karp:

| Họ dữ liệu | Số cell dự kiến |
|---|---:|
| Random: 4 giá trị n × 4 giá trị m × 3 alphabet sizes | 48 |
| Near-worst case: 4 n × 3 m | 12 |
| Prefix mismatch/no match: 4 n × 3 m | 12 |
| Output dày: 4 n × 4 m | 16 |
| DNA text 1 MiB, 5 pattern lengths | 5 |
| Tổng core suite | 93 |

Protocol: một warm-up không ghi, sau đó 9 timing runs cho mỗi algorithm/input cell; lưu đủ raw CSV và tính median từ 9 lượt (phần tử thứ 5 sau khi sắp xếp). Dự kiến core suite có 93×3×9=2.511 raw timing rows, chưa tính warm-up. Timer bao gồm preprocessing/hash setup, scan và tạo output; sinh dữ liệu và checksum nằm ngoài vùng đo. Xác minh output ba thuật toán giống nhau trước khi giữ timing. Không âm thầm bỏ outlier; ghi riêng mọi lượt lỗi.

CSV raw tối thiểu lưu suite, cell/input id, family, algorithm, seed, length unit, text/pattern length, alphabet size, hash base, run index, elapsed_ns, match_count, compiler, flags và commit SHA. Counters collision của Rabin-Karp lưu file diagnostics riêng. File mới tách khỏi baseline/results/; không ghi đè CSV lịch sử.

Research reproduction là suite riêng: dự kiến 600 input cases, text 1.000.000 symbols, 6 pattern lengths, 10 alphabet sizes và 10 seeds/cặp, có 100 vị trí match được chèn theo protocol. Đối chiếu claim trong bài về số case KMP nhanh hơn Naive; mỗi case chạy cả ba thuật toán 9 lần, dự kiến 16.200 raw timing rows. Alphabet size 320 dùng symbol kernel std::vector<std::uint16_t>; nếu chưa triển khai thì báo phần tái lập tương ứng là chưa làm, không tuyên bố đủ 600 cases.

DNA suite dự kiến dùng text 1 MiB, seed 0x444E415F32303236 và ít nhất 5 pattern lengths: 8, 16, 32, 64, 128. Các vị trí chèn mẫu được cố định/tái lập để ba thuật toán nhận cùng dữ liệu. Hiện chưa chạy core timing, research reproduction hay DNA timing.

Chi tiết protocol và ma trận: [BENCHMARK_PLAN.md](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/f04ab24a7153afd3739eb120c1240ca02daa6123/docs/BENCHMARK_PLAN.md).

## 7. Syllabus mapping và rubric Week 1

| Rubric/topic | Evidence | Tình trạng |
|---|---|---|
| A1 — progress/evidence | 39 commit baseline, source audit, original test output, hai ảnh trace | Evidence có; phần trace được AI hướng dẫn/review. |
| A2 — individual understanding | Trace explanation và câu hỏi tự ôn | Em cần tự giải thích/teach-back; chưa ghi nhận hoàn tất. |
| A3 — AI usage | Log và các trường declaration bên dưới | AI review tách khỏi human verification; em cần rà declaration trước khi nộp. |
| A4 — syllabus mapping | Project 17 map tới KMP, Naive, LPS source/tests | Tạm thời; Appendix A chính thức chưa có. |
| A5 — report completeness | Portal copy, Word, evidence và commit links | Hồ sơ đã chuẩn bị; student review còn chờ. |

Mapping: string matching/overlap ở baseline/src/kmp.cpp và baseline/tests/test_cases.cpp; prefix function ở buildLPS; Naive worst case ở baseline/src/naive.cpp. Official syllabus Appendix A và weekly template chưa có. [RUBRIC_CHECKLIST.md](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/f04ab24a7153afd3739eb120c1240ca02daa6123/docs/RUBRIC_CHECKLIST.md) và [SYLLABUS_MAPPING.md](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/f04ab24a7153afd3739eb120c1240ca02daa6123/docs/SYLLABUS_MAPPING.md).

## 8. Evidence, tài liệu và commit history

- [Báo cáo Word](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/f04ab24a7153afd3739eb120c1240ca02daa6123/DSA_Week1_ProgressReport_KMP.docx)
- [Baseline audit](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/f04ab24a7153afd3739eb120c1240ca02daa6123/docs/BASELINE_AUDIT.md)
- [AI usage log](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/f04ab24a7153afd3739eb120c1240ca02daa6123/AI_USAGE_LOG.md)
- [Portal submission TXT](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/main/WEEK1_PORTAL_SUBMISSION.txt)
- [AI declaration TXT](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/main/WEEK1_AI_DECLARATION.txt)

Các commit đại diện:

| SHA | Nội dung | Link |
|---|---|---|
| fe02e48588df0e9cbd70b189b25a0ec9f1ce3411 | Thêm hai ảnh hand trace gốc | [commit](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/fe02e48588df0e9cbd70b189b25a0ec9f1ce3411) |
| c785b8ada964514fc1eb9a4074360a639b61ff4c | Tích hợp trace vào hồ sơ | [commit](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/c785b8ada964514fc1eb9a4074360a639b61ff4c) |
| 36299ed78615083eb04dc0d26c37bc7760e66ba0 | Merge baseline, giữ source SHA làm parent | [commit](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/36299ed78615083eb04dc0d26c37bc7760e66ba0) |
| e37a3ade8318711a47db62ca3386f6f960e11004 | Baseline audit và validation | [commit](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/e37a3ade8318711a47db62ca3386f6f960e11004) |
| 3011e0fe2b6037684817191790328a6db5346ebb | AI/privacy evidence, README và rubric | [commit](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/3011e0fe2b6037684817191790328a6db5346ebb) |
| a56c04c704312c89dc86d7896e3bc7058bb94524 | Portal report trước | [commit](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/a56c04c704312c89dc86d7896e3bc7058bb94524) |
| dea4d31a326414e43cfdebd9fe58e817d43e71e8 | Word report | [commit](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/dea4d31a326414e43cfdebd9fe58e817d43e71e8) |
| 1c155ef3576359fcaf2b8fe12b4fbfb6f5deb798 | Portal commit links | [commit](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/1c155ef3576359fcaf2b8fe12b4fbfb6f5deb798) |
| 46f9e2105b626ecf947c6697078a2433564856d0 | Validation closeout | [commit](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/46f9e2105b626ecf947c6697078a2433564856d0) |
| e032d2d762267e5b9a9409d91eb1928130baf1f1 | Remote-state sync | [commit](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/e032d2d762267e5b9a9409d91eb1928130baf1f1) |
| f04ab24a7153afd3739eb120c1240ca02daa6123 | Xác minh remote trước lần cập nhật portal này | [commit](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/f04ab24a7153afd3739eb120c1240ca02daa6123) |
| faea3a8c09ba217b797a2b40d97567538329c371 | Baseline source main | [source commit](https://github.com/tobyasteria/KMP-String-Matching/commit/faea3a8c09ba217b797a2b40d97567538329c371) |

Tại lần làm hồ sơ này, repo đang private và có 67 commit reachable trước thay đổi tài liệu. Cập nhật portal không nhận công của baseline và không rewrite history.

## 9. AI usage

ChatGPT đã hướng dẫn/review hand trace theo thông tin em cung cấp; trước đó em báo ChatGPT đã review 14 tệp Markdown, 8 commits và 16 internal links tại HEAD d58be7a. Model của lượt ChatGPT đó không được cung cấp. Codex/GPT-6 đã audit baseline, chạy lệnh kiểm tra, viết verifier tạm và chỉnh hồ sơ. Các hoạt động này là AI review/tool validation, không phải human verification. Hai ảnh chữ viết tay do em cung cấp, không do AI tạo.

## 10. Việc em cần hoàn thành

- Em tự đọc lại và diễn đạt thuật toán, proof và trace để chuẩn bị teach-back; hiện chưa ghi nhận independent teach-back/oral defense.
- Em đối chiếu Appendix A và weekly template chính thức với giảng viên.
- Em rà từng AI declaration và xác nhận phần mình đã tự làm.
- Các test mở rộng và benchmark ở trên là kế hoạch, chưa chạy; Week 2 chưa bắt đầu.

## 11. AI declaration fields cho portal

Declaration fields: Các mục AI tool(s), model/version, prompt(s), AI-generated output, cách em sửa, verification method, human verification và limitations được chuẩn bị riêng trong [WEEK1_AI_DECLARATION.txt](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/main/WEEK1_AI_DECLARATION.txt). Em cần rà lại và xác nhận từng trường trước khi dán. AI review/tool checks được ghi riêng, không tính là human verification.
