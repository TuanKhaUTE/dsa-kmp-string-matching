# Quyết định và câu hỏi còn mở

**Ngày cập nhật:** 10/12/2026

## Quyết định đề xuất

| ID | Quyết định | Lý do | Trạng thái |
|---|---|---|---|
| D1 | Dự kiến C++17 và chỉ dùng thư viện chuẩn. | Phù hợp bài DSA, dễ build và giải thích; chưa thấy quy định ngôn ngữ chính thức. | Đề xuất, chờ kiểm tra. |
| D2 | API nhận string_view và trả vector<size_t>. | Truy cập theo chỉ số rõ ràng, không sao chép input; bảng pi cần random access. | Đề xuất. |
| D3 | Chỉ số trả về là byte offset zero-based. | Dễ ánh xạ vào std::string_view và nhất quán với test ASCII/DNA. | Đề xuất, ghi rõ giới hạn UTF-8. |
| D4 | Mẫu rỗng trả các ranh giới [0..n]. | Quy ước hữu hạn, dễ kiểm thử và tương ứng cách hiểu “mọi vị trí”. | Chờ giảng viên nếu có quy ước chính thức khác. |
| D5 | KMP sau match đặt j = pi[m-1]. | Giữ tiền tố có thể mở đầu cho match chồng lấn. | Cần chứng minh/test trong Tuần 2. |
| D6 | Rabin-Karp dùng uint64_t polynomial hash modulo 2^64 và so sánh bytes khi hash bằng nhau. | Candidate verification có thể tốn O(m * occ) cho match thật và O(m * c) cho c false collisions; fixed-base wraparound hash không tự bảo đảm expected-linear time. | Đề xuất; kiểm thử va chạm ở Tuần 3. |
| D7 | Test ngẫu nhiên correctness mục tiêu 10.000 cặp; property test 10.000 mẫu <=200 byte. | Mục tiêu đủ cụ thể và dễ ghi số lượng case thực chạy. | Kế hoạch, chưa chạy. |
| D8 | Benchmark 9 lượt đo sau một warm-up, median là giá trị thứ 5. | Lượt lẻ cho median đơn giản; vượt yêu cầu tối thiểu 5. | Kế hoạch, chưa đo. |
| D9 | Nếu chưa có corpus được phép dùng, sinh DNA 1 MiB bằng seed cố định. | Đạt điều kiện DNA-style và tránh chia sẻ dữ liệu không rõ quyền. | Kế hoạch, chưa sinh. |
| D10 | Repository mới phải private trừ khi môn học cho phép public; sau đó mời giảng viên. | Theo brief và tránh đưa tài liệu môn học ra công khai. | Đã tạo repo private rỗng và push `main`; chờ username GitHub của giảng viên để cấp quyền. |
| D11 | Research suite tái lập alphabet 320 bằng `std::vector<std::uint16_t>` symbol codes 0..319 và kernel indexable riêng; core API tiếp tục byte-based. | Một byte chỉ có 256 giá trị; UTF-8 encoding không giữ nguyên một symbol = một phần tử. | Đề xuất cho suite riêng; chưa cài đặt hay đo. |
| D12 | Tiếp tục project từ repo bài 2 của nhóm MSSV 25110018 và 25110017 theo chỉ đạo của giảng viên ngày 10/12/2026. Chỉ nhập khi xác minh được đúng repo; nếu không tìm thấy thì dừng, không thay bằng repo tương tự. | Giữ đúng chỉ đạo, attribution và nguồn gốc history; tránh nhận nhầm code. | Hướng kế thừa đã được sinh viên trích dẫn; repo nguồn chưa tìm thấy. Xem `BASELINE_AUDIT.md`. |

## Vấn đề chưa được quyết định

- Ngôn ngữ và cách build có bắt buộc không?
- Mẫu rỗng được định nghĩa ra sao trong đề chính thức?
- Syllabus Appendix A và WEEKLY_REPORT_TEMPLATE.md nằm ở đâu?
- Có chính sách liêm chính học thuật riêng cần liên kết không?
- Giảng viên có username GitHub nào để cấp quyền vào repo private?
- URL/quyền truy cập repo nguồn của nhóm MSSV 25110018 và 25110017 là gì?
- Máy nào sẽ dùng cho benchmark và compiler nào đã được môn chấp thuận?

Không coi câu trả lời cho các mục trên là đã có cho tới khi có tài liệu hoặc xác nhận thực tế.
