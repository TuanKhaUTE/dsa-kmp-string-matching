# Yêu cầu và phạm vi đồ án

**Cập nhật:** 14/12/2026<br>
**Giai đoạn:** Week 1 được duyệt theo phản hồi sinh viên cung cấp; Week 2 Phase 1–3 technical artifacts đã hoàn tất; research reproduction và teach-back còn chờ

Tài liệu này ghi yêu cầu R1-R6 theo brief do em cung cấp và đối chiếu với baseline đã xác minh. “Có trong baseline” nghĩa là source kế thừa có chức năng đó, không có nghĩa là Kha đã tự triển khai hoặc đã hoàn thành yêu cầu cuối kỳ.

## Thông tin dự án

| Trường | Thông tin |
|---|---|
| Môn | Data Structures & Algorithms |
| Đề tài | Knuth-Morris-Pratt String Matching |
| Sinh viên | Trần Tuấn Kha (23110028) |
| Nhóm | Cá nhân theo brief; em cho biết giảng viên đã chấp thuận |
| GVHD | Huỳnh Xuân Phụng |
| Repository cá nhân | `TuanKhaUTE/dsa-kmp-string-matching` |
| Baseline | `tobyasteria/KMP-String-Matching`, main `faea3a8c09ba217b797a2b40d97567538329c371`, 39 commit reachable |
| Hạn Week 1 theo brief | 11/12/2026 |

## Hợp đồng API baseline đã xác nhận

- C++17; API nhận `const std::string&`, trả `std::vector<int>`.
- Hàm có sẵn: `buildLPS`, `KMPSearch`, `NaiveSearch`.
- Kết quả zero-based theo chỉ số byte/code unit của `std::string`, theo thứ tự tăng dần; overlap được giữ.
- Pattern rỗng và pattern dài hơn text trả vector rỗng. Không dùng giả định cũ trả `[0..n]`.
- Không tìm thấy Rabin-Karp trong source tree `main` tại baseline SHA.
- Original tests chạy được 17/17 và benchmark-validation 5/5; raw output ở [bằng chứng kiểm thử](evidence/week-1/baseline-validation-2026-12-10.txt).

## Sáu yêu cầu bắt buộc

Ma trận bên dưới giữ bối cảnh Week 2. [Audit Phase 4](reports/week-3/PHASE4_AUDIT.md) cập nhật R1–R6 sau khi đối chiếu source và raw CSV Week 3.

| Mã | Yêu cầu | Tình trạng baseline / bằng chứng còn cần |
|---|---|---|
| R1 | KMP tìm mọi vị trí kể cả overlap; phân tích `O(n+m+occ)`; đối chiếu oracle độc lập và random cases có thống kê thực tế. | Baseline source giữ nguyên; original suite 17/17; trace assertions; 10.000 original + 10.000 match-rich differential cases và 10.000 LPS properties PASS tại [Phase 3 evidence](evidence/week-2/phase3-validation-2026-12-14.txt). |
| R2 | So sánh KMP với Naive trên random và adversarial data; phân tích khi nào mỗi thuật toán nhanh/chậm. | Full 93-cell raw/summary đã đo; KMP nhanh hơn Naive ở adversarial 24/24, Naive nhanh hơn ở random 48/48; phân tích/giới hạn tại [benchmark analysis](reports/week-2/BENCHMARK_ANALYSIS.md). |
| R3 | Rabin-Karp dùng rolling 64-bit hoặc double hash; xác minh symbol thật khi hash trùng; so sánh cả ba; median từ ít nhất 5 lượt mỗi cell. | Runner C++17 dùng base257/uint64 rolling hash và byte verifier; full 93 cells × 9 measured runs, output agreement, CSV validation PASS; diagnostics ở `benchmark-full/rabin_karp_diagnostics.csv`. Kết quả chỉ áp dụng cho inputs/máy đã đo. |
| R4 | Prefix property tests trên mẫu tối đa 200; mọi failure-link giảm nghiêm ngặt đến 0. | 10.000 LPS patterns độ dài 0..200 PASS với brute-force border oracle/failure-link checks; seed/output ở [Phase 2 evidence](evidence/week-2/phase2-validation-2026-12-13.txt). |
| R5 | Đọc nguồn KMP và bài thực nghiệm; tự tái lập một claim định lượng; cite và nêu khác biệt thư mục. | Tài liệu/citations của nhóm trước có; không có bằng chứng Kha tự đọc hoặc tái lập. Ghi chú và phép tái lập của Kha còn chờ. |
| R6 | Corpus thực tế khoảng 1 MB hoặc DNA-style; tối thiểu 5 pattern với độ dài khác nhau; ghi thời gian thật. | Full run dùng chung DNA-style 1 MiB corpus và 5 patterns dài 8/16/32/64/128 bytes trên cùng text; insertion offsets, checksums và timing lưu trong manifest/CSV. Historical benchmark không bị thay đổi. |

## Yêu cầu bổ sung

- Lưu từng timing run thô vào CSV và tính median từ dữ liệu đó.
- Có edge cases, large inputs, hand trace, giải thích correctness/complexity và Self-Explanation.
- Báo seed, compiler, command, dữ liệu và giới hạn quan sát; không thay historical CSV của nhóm trước bằng kết quả mới.
- Có hướng dẫn build/run, báo cáo tuần, AI Usage Log và kế hoạch bảo vệ.
- Tài liệu giải thích viết bằng tiếng Việt tự nhiên; tên hàm/biến và commit message dùng tiếng Anh.

## Nguồn và giả định

Brief R1-R6 do em cung cấp. Rubric cục bộ `D:\School\DSA\rubric.pdf` (12 trang; được đọc trực quan ngày 12/12/2026) liệt kê Project 17 “KMP matching”, yêu cầu weekly report, core tests/trace, complexity derivation và individual teach-back; Appendix A vẫn yêu cầu đối chiếu với syllabus chính thức. Syllabus và weekly template chính thức chưa có trong workspace.

Các giả định cũ `string_view`, `vector<size_t>` và empty pattern trả `[0..n]` đã được thay bằng API/behavior quan sát trực tiếp từ baseline. Research alphabet size 320 cần biểu diễn symbol riêng (ví dụ `vector<uint16_t>` 0..319); `std::string` không thể biểu diễn 320 giá trị one-byte symbols.

## Baseline vòng trước

Theo email ngày 10/12/2026 do em cung cấp, thầy Huỳnh Xuân Phụng chỉ đạo tạo repo riêng và tiếp tục bài của hai bạn trước. Repository nguồn đã xác minh, được đặt nguyên snapshot dưới `baseline/`; 39 commit được giữ qua merge ancestry. Trước tích hợp có 19 commit cá nhân; merge commit không sửa hoặc thay thế history. Xem [BASELINE_AUDIT.md](BASELINE_AUDIT.md).

## Việc cần xác nhận

1. Đối chiếu Project 17 với syllabus/Appendix A chính thức.
2. Xác nhận empty-pattern convention với rubric môn; hiện baseline trả vector rỗng.
3. Xin weekly report template/policy chính thức nếu có.
4. Repository cá nhân hiện Public theo phản hồi GVHD do sinh viên cung cấp; GitHub REST API xác nhận read-only ngày 12/12/2026. Visibility không đổi trong Week 2. Privacy review ngày 10/12 được giữ như bằng chứng lịch sử khi repo còn private.
