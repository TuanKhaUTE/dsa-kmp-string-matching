# Yêu cầu và phạm vi đồ án

**Cập nhật:** 10/12/2026<br>
**Giai đoạn:** Tuần 1 - tìm hiểu và lập kế hoạch

Tài liệu này chép lại các yêu cầu trong đề bài do sinh viên cung cấp, rồi tách chúng thành điều kiện có thể kiểm tra. Chúng chưa phải bằng chứng rằng tính năng đã được cài đặt.

## Thông tin dự án

| Trường | Thông tin |
|---|---|
| Môn học | Data Structures & Algorithms |
| Đề tài | Knuth-Morris-Pratt String Matching |
| Sinh viên | Trần Tuấn Kha |
| Mã số sinh viên | 23110028 |
| Nhóm | Cá nhân; đề bài cho biết đã được giảng viên duyệt |
| Giảng viên | Huỳnh Xuân Phụng |
| Tài khoản GitHub | TuanKhaUTE |
| Repository dự kiến | dsa-kmp-string-matching |
| Hạn Tuần 1 | 11/12/2026 (định dạng ngày/tháng/năm theo đề bài) |

## Sáu yêu cầu bắt buộc

| Mã | Yêu cầu | Bằng chứng cần có ở giai đoạn cuối |
|---|---|---|
| R1 | Cài đặt KMP tìm mọi vị trí, kể cả chồng lấn; phân tích O(n + m + occ); so sánh với oracle độc lập; chạy kiểm thử ngẫu nhiên không có sai khác và báo số lượng case thực tế. | Mã, ví dụ trace, kiểm thử oracle, log số case và 0 sai khác nếu kết quả thực tế xác nhận. |
| R2 | So sánh KMP với tìm kiếm ngây thơ trên dữ liệu ngẫu nhiên và dữ liệu bất lợi, gồm họ chuỗi gần như toàn ký tự a rồi kết thúc bằng b. Phân tích tình huống KMP nhanh hơn và không nhanh hơn. | Sinh dữ liệu có seed, kết quả đo, bảng hoặc biểu đồ và diễn giải trung thực. |
| R3 | Cài đặt Rabin-Karp với hash cuộn 64-bit hoặc double hashing; xác minh ký tự thật khi hash trùng để xử lý va chạm; so sánh cả ba thuật toán; báo median từ ít nhất 5 lần đo cho mỗi ô benchmark. | Mã, kiểm thử va chạm, CSV từng lần chạy và quy tắc median. |
| R4 | Kiểm tra thuộc tính prefix function với mẫu ngẫu nhiên dài tối đa 200; mọi chuỗi failure-link phải giảm nghiêm ngặt đến 0. | Kiểm thử tự động, seed và số mẫu đã kiểm tra. |
| R5 | Đọc TAOCP tập 1 mục 6.4 hoặc phân tích gốc Morris-Pratt/Knuth; đọc thêm một bài về string matching thực tiễn; tái lập một kết quả định lượng bằng thí nghiệm riêng; xác minh và trích dẫn hai nguồn; ghi rõ mọi bất nhất thư mục. | Ghi chú đọc của sinh viên, trích dẫn kiểm chứng, protocol tái lập, số liệu tự đo và giới hạn so sánh. |
| R6 | Dùng văn bản thực tế khoảng 1 MB hoặc chuỗi DNA phù hợp; tìm ít nhất 5 mẫu với độ dài khác nhau; báo thời gian thực tế. | Nguồn hoặc cách sinh corpus có thể lặp lại, danh sách mẫu, đầu ra và wall-clock time thật. |

## Yêu cầu bổ sung

- Lưu timing thô từng lần chạy vào CSV; không chỉ lưu median.
- Có ví dụ trace ngắn, kiểm thử biên và đầu vào quy mô lớn.
- Giải thích KMP bằng lập luận thế năng/charging và giải thích expected complexity cùng giới hạn va chạm của Rabin-Karp.
- Thêm Self-Explanation cho từng yêu cầu được đánh số trong đề.
- Có hướng dẫn build/run, báo cáo, AI Usage Log và chuẩn bị bảo vệ.
- Báo cáo dùng tiếng Việt tự nhiên; định danh kỹ thuật và commit message dùng tiếng Anh.

## Phân biệt yêu cầu đã xác nhận và giả định

### Có trong đề bài được cung cấp

R1-R6, các yêu cầu bổ sung ở trên, cấu trúc tài liệu gợi ý, cách trình bày, thông tin sinh viên và lộ trình bốn tuần đều được lấy từ brief mà sinh viên gửi trong cuộc trò chuyện này. Trong phần tài liệu DSA đã có trước (ngoài workspace dự án hiện tại) tại D:\School\DSA, chưa tìm thấy README gốc của môn học hoặc thư mục final_project để đối chiếu độc lập.

Đã tìm thấy D:\School\DSA\rubric.pdf, tiêu đề “DSA Final Project - Assessment Rubric (LLM-Era Edition)”. PDF gồm 12 trang, có hàng Project 17: KMP matching và yêu cầu Tuần 1 có trace làm bằng tay. Tài liệu này còn ghi chú cần kiểm tra cột syllabus với syllabus chính thức. Chưa tìm thấy mẫu WEEKLY_REPORT_TEMPLATE.md hay văn bản chính sách liêm chính học thuật riêng. Vì vậy không coi các tệp còn thiếu là đã được xác nhận.

### Giả định thiết kế cần được duyệt hoặc kiểm tra

- Ngôn ngữ, API và cấu trúc hiện chưa biết do chưa tìm được repo kế thừa. C++17, `string_view` và byte indexing trong tài liệu thiết kế chỉ là đề xuất trước đó, không được coi là đặc tính baseline.
- Đơn vị ký tự/chỉ số và quy ước overlap sẽ được đối chiếu với source và yêu cầu chính thức sau khi có repository.
- Mẫu rỗng dự kiến khớp tại mọi ranh giới từ 0 đến n. Đây là quyết định đề xuất, cần hỏi giảng viên nếu đề môn có quy ước khác.
- Dùng bộ kiểm thử tự viết nhỏ để tránh phụ thuộc thư viện ngoài; có thể thay đổi sau khi xác nhận môi trường.
- Dùng chuỗi DNA sinh tái lập được dài 1 MiB nếu không có corpus thực tế được phép dùng.

## Baseline vòng trước

Ngày 10/12/2026, theo email do sinh viên cung cấp, giảng viên Huỳnh Xuân Phụng chỉ đạo: “Em tạo repo mới, clone bài 2 bạn kia về làm tiếp.” Vì vậy phạm vi project chuyển sang tiếp nhận source của nhóm MSSV 25110018 và 25110017. Brief nêu 17 automated tests và 39 commits; hai con số này chưa được xác minh vì repository nguồn chưa tìm thấy.

Repo đích `TuanKhaUTE/dsa-kmp-string-matching` là project riêng của Trần Tuấn Kha, không phải repo nguồn. Tại thời điểm đầu công việc tiếp nhận, repo đích có 12 commit tài liệu; nhánh backup `backup/pre-baseline-audit-2026-12-10` giữ nguyên SHA `62f37961d51e243397b21a171cc94395de44d863`. Chưa nhập source/test/commit của nhóm trước, không push vào repo gốc, không force-push và không đổi visibility. Xem [BASELINE_AUDIT.md](BASELINE_AUDIT.md).

## Việc cần xác nhận

1. Ngôn ngữ, compiler và cách nộp chính thức của môn.
2. Quy ước cho pattern rỗng và đơn vị chỉ số.
3. Syllabus Appendix A bản chính thức và mẫu báo cáo tuần.
4. Cách xin quyền xem repository riêng cho giảng viên.
5. URL repository nguồn chính xác và quyền truy cập; topic/member cần đối chiếu với README hoặc metadata repo.
