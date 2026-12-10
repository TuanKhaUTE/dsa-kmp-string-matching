# Đối chiếu syllabus - Project 17

**Ngày:** 10/12/2026<br>
**Trạng thái:** Tạm theo rubric cục bộ; cần so khớp Appendix A chính thức

Rubric PDF trong `D:\School\DSA\rubric.pdf` liệt kê Project 17 “KMP matching” và các chủ đề dưới đây. Ghi chú trong PDF yêu cầu kiểm tra cột syllabus với syllabus chính thức; tệp chính thức chưa tìm thấy. Code locations dưới đây là baseline kế thừa, không phải code do Kha viết.

| Chủ đề | Code/evidence baseline | Liên hệ và phần cần bổ sung |
|---|---|---|
| String algorithms | `baseline/include/search.h`, `baseline/src/kmp.cpp`, `baseline/src/naive.cpp`; 0-based `std::string` positions, overlap, empty pattern -> `[]`. | Định nghĩa exact matching; giữ API baseline và test mọi match. |
| Prefix function | `buildLPS` trong `baseline/src/kmp.cpp`; 5 fixed LPS tests trong `baseline/tests/test_cases.cpp`. | Pi là longest proper border; Week 2 thêm random property/failure-link checks tới độ dài 200. |
| KMP O(n+m) | `KMPSearch` trong `baseline/src/kmp.cpp`; output cần thêm O(occ). | Source là O(n) scan nhưng có nhánh `==`/`!=` có thể đếm lặp; cận bảo thủ 4n operator evaluations theo pseudocode/source, không dùng 2n khi không khớp cách đếm. |
| Naive worst case | `NaiveSearch` trong `baseline/src/naive.cpp`; benchmark/counter source và historical CSV có trong baseline. | Tối đa O(nm) worst case; timing mới và median còn cần thực hiện. |

Rabin-Karp là yêu cầu bổ sung trong brief, không được tự gắn vào Project 17 nếu syllabus chính thức không liệt kê. Audit baseline không tìm thấy implementation; Week 2 plan của Kha có core implementation và collision tests. Tính xác minh phải bao gồm O(m*occ) cho true matches và O(m*c) cho false collisions.

## Self-Explanation prompts

- R1: Vì sao `j = lps[m-1]` sau match vẫn tìm được overlap? Vì sao output cần O(occ)?
- R2: Dùng mẫu nào để làm Naive lặp nhiều phép so sánh? Khi nào Naive có thể nhanh hơn?
- R3: Vì sao hash bằng nhau chưa chứng minh symbol sequence bằng nhau? Tách chi phí true match và false collision.
- R4: Vì sao mỗi failure link giảm nghiêm ngặt và chuỗi dừng ở 0?
- R5: Nêu nguồn đã tự đọc, claim tái lập và khác biệt protocol.
- R6: Nêu corpus/seed, 5 pattern, cách đo search và giới hạn.

## Việc cần đối chiếu

1. Lấy syllabus/Appendix A chính thức, ghi đúng tên lesson/chapter.
2. So với Project 17 và sửa mapping nếu thứ tự/chủ đề khác.
3. Lưu nguồn tài liệu đã đối chiếu; không coi rubric PDF hoặc AI search là xác minh syllabus chính thức.
