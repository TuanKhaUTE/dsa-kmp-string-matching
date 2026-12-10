# Đối chiếu syllabus - Project 17

**Ngày:** 10/12/2026<br>
**Trạng thái:** Tạm theo rubric tìm thấy; cần so khớp syllabus chính thức

Mapping này mô tả yêu cầu môn học, không phải kết quả kiểm kê source baseline. Repository của nhóm vòng trước chưa tìm thấy nên chưa thể gắn các chủ đề với file/hàm cụ thể. Cập nhật code locations sau khi audit, không suy đoán chức năng đã có.

Rubric cục bộ liệt kê Project 17 “KMP matching” với các chủ đề: String algorithms; prefix function; KMP O(n+m); naive worst case. Ghi chú trong chính PDF yêu cầu kiểm tra và chỉnh cột syllabus theo syllabus chính thức trước khi dùng. Vì vậy mapping dưới đây là tạm thời.

| Chủ đề được liệt kê cho Project 17 | Phần dự kiến trong đồ án | Bằng chứng dự kiến |
|---|---|---|
| String algorithms | Định nghĩa text/pattern, mọi lần xuất hiện chính xác, chỉ số và overlap. | API search, test biên, ví dụ và report. |
| Prefix function | Bảng pi và quan hệ border/failure-link. | Code prefix function, property tests trên mẫu <=200 byte, trace mẫu abacab. |
| KMP O(n+m) | Preprocess O(m); scan có tối đa 2n phép so sánh ký tự với pseudocode tránh so sánh lặp. Khi xuất toàn bộ kết quả, tổng là O(n+m+occ). | Chứng minh thế năng/charging, test oracle, phần phân tích report. |
| Naive worst case | So sánh từng vị trí; worst-case O(nm). | Họ lặp tiền tố, số đo/thời gian nếu có instrumentation, benchmark CSV và giải thích. |

Rabin-Karp là yêu cầu bổ sung của brief, không được tự gắn vào Project 17 nếu syllabus chính thức không liệt kê. Có thể dùng phần hash collision để mở rộng thảo luận nếu giảng viên đồng ý, nhưng nội dung được chấm theo mapping chính thức.

## Self-Explanation prompts cho từng yêu cầu

- R1: Giải thích vì sao reset j = pi[m-1] sau khi báo match giữ được kết quả chồng lấn và vì sao output làm tổng thời gian có thêm occ.
- R2: Tự chỉ ra mẫu nào làm Naive Search lặp lại nhiều ký tự và mẫu ngẫu nhiên nào khiến nó có thể tránh được phần lớn so sánh.
- R3: Giải thích vì sao hash bằng nhau chưa chứng minh hai chuỗi bằng nhau; mô tả vai trò bước xác minh.
- R4: Giải thích vì sao pi[j-1] phải nhỏ hơn j và vì sao chuỗi failure-link phải dừng ở 0.
- R5: Nêu bài gốc, bài thực nghiệm, cách chọn claim và những điểm khác nhau giữa protocol gốc với máy/benchmark của mình.
- R6: Nêu cách sinh hoặc nguồn corpus, cách chọn năm pattern và cách phân biệt thời gian đọc/generating với wall-clock search.

## Việc cần đối chiếu

1. Lấy syllabus/Appendix A chính thức và ghi lesson/chapter theo đúng tên môn dùng.
2. So sánh với Project 17 trong rubric, sửa mapping nếu thứ tự/chương khác.
3. Lưu tên tệp hoặc URL tài liệu đã đối chiếu trong report; không dựa riêng vào PDF rubric.
