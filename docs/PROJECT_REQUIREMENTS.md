# Yêu cầu và phạm vi đồ án

**Cập nhật:** 10/12/2026<br>
**Giai đoạn:** Hoàn tất hồ sơ Week 1; Week 2 chưa bắt đầu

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

| Mã | Yêu cầu | Tình trạng baseline / bằng chứng còn cần |
|---|---|---|
| R1 | KMP tìm mọi vị trí kể cả overlap; phân tích `O(n+m+occ)`; đối chiếu oracle độc lập và random cases có thống kê thực tế. | KMP, Naive, fixed edge/overlap tests có; original suite 17/17 và trace inputs PASS. Chưa thấy random differential suite; cần bổ sung/chạy trong Week 2. |
| R2 | So sánh KMP với Naive trên random và adversarial data; phân tích khi nào mỗi thuật toán nhanh/chậm. | Source benchmark/counter và dữ liệu lịch sử kế thừa có; lần audit này không chạy timing. Kha cần có benchmark mới, raw CSV, seed, median và phân tích riêng trong Week 3. |
| R3 | Rabin-Karp dùng rolling 64-bit hoặc double hash; xác minh symbol thật khi hash trùng; so sánh cả ba; median từ ít nhất 5 lượt mỗi cell. | Chưa có RK implementation trong baseline. Week 2 implement core và collision tests; Week 3 đo. True matches tốn `O(m*occ)` và false collisions tốn `O(m*c)`. |
| R4 | Prefix property tests trên mẫu tối đa 200; mọi failure-link giảm nghiêm ngặt đến 0. | `buildLPS` và 5 fixed LPS cases có; chưa thấy property/failure-chain suite. Bổ sung trong Week 2. |
| R5 | Đọc nguồn KMP và bài thực nghiệm; tự tái lập một claim định lượng; cite và nêu khác biệt thư mục. | Tài liệu/citations của nhóm trước có; không có bằng chứng Kha tự đọc hoặc tái lập. Ghi chú và phép tái lập của Kha còn chờ. |
| R6 | Corpus thực tế khoảng 1 MB hoặc DNA-style; tối thiểu 5 pattern với độ dài khác nhau; ghi thời gian thật. | Baseline có natural-text benchmark history; audit này chưa xác nhận lần chạy 1 MiB/5 pattern. Thực hiện và lưu evidence trong Week 3/4. |

## Yêu cầu bổ sung

- Lưu từng timing run thô vào CSV và tính median từ dữ liệu đó.
- Có edge cases, large inputs, hand trace, giải thích correctness/complexity và Self-Explanation.
- Báo seed, compiler, command, dữ liệu và giới hạn quan sát; không thay historical CSV của nhóm trước bằng kết quả mới.
- Có hướng dẫn build/run, báo cáo tuần, AI Usage Log và kế hoạch bảo vệ.
- Tài liệu giải thích viết bằng tiếng Việt tự nhiên; tên hàm/biến và commit message dùng tiếng Anh.

## Nguồn và giả định

Brief R1-R6 do em cung cấp. Rubric cục bộ `D:\School\DSA\rubric.pdf` có Project 17 “KMP matching” và yêu cầu trace bằng tay, nhưng PDF yêu cầu so khớp Appendix A với syllabus chính thức. Syllabus, weekly template và quy định liêm chính riêng chưa tìm thấy.

Các giả định cũ `string_view`, `vector<size_t>` và empty pattern trả `[0..n]` đã được thay bằng API/behavior quan sát trực tiếp từ baseline. Research alphabet size 320 cần biểu diễn symbol riêng (ví dụ `vector<uint16_t>` 0..319); `std::string` không thể biểu diễn 320 giá trị one-byte symbols.

## Baseline vòng trước

Theo email ngày 10/12/2026 do em cung cấp, thầy Huỳnh Xuân Phụng chỉ đạo tạo repo riêng và tiếp tục bài của hai bạn trước. Repository nguồn đã xác minh, được đặt nguyên snapshot dưới `baseline/`; 39 commit được giữ qua merge ancestry. Trước tích hợp có 19 commit cá nhân; merge commit không sửa hoặc thay thế history. Xem [BASELINE_AUDIT.md](BASELINE_AUDIT.md).

## Việc cần xác nhận

1. Đối chiếu Project 17 với syllabus/Appendix A chính thức.
2. Xác nhận empty-pattern convention với rubric môn; hiện baseline trả vector rỗng.
3. Xin weekly report template/policy chính thức nếu có.
4. Chốt quyền truy cập giảng viên vào repo cá nhân và hoàn tất privacy/license review trước khi public.
