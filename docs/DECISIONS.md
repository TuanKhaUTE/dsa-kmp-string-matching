# Quyết định và câu hỏi còn mở

**Ngày cập nhật:** 10/12/2026

## Các quyết định dựa trên source đã xác minh

| ID | Quyết định / quan sát | Cơ sở | Trạng thái |
|---|---|---|---|
| D1 | Dùng C++17 và standard library cho code tiếp nối. | README/source baseline. | Xác nhận bởi baseline. |
| D2 | Giữ API `buildLPS`, `KMPSearch`, `NaiveSearch` nhận `std::string`, trả `std::vector<int>`. | `baseline/include/search.h`. | Xác nhận bởi baseline. |
| D3 | Index là zero-based byte/code-unit offset. | `std::string` và output `vector<int>`. | Xác nhận cho baseline; UTF-8 code-point indexing không có. |
| D4 | Empty pattern trả vector rỗng; `m>n` cũng trả vector rỗng. | Guards trong baseline source. | Xác nhận bởi baseline; hỏi giảng viên nếu rubric môn đòi khác. |
| D5 | Sau match, đặt `j=lps[m-1]`. | `baseline/src/kmp.cpp`; giữ overlap. | Xác nhận bởi source và test overlap. |
| D6 | Baseline không có Rabin-Karp. | README/source/tests tại main SHA. | Week 2 bổ sung nếu scope rubric giữ nguyên. |
| D7 | Differential test 10.000 cases và LPS property test 10.000 patterns <=200 là mục tiêu. | Test plan cá nhân. | Chưa triển khai/chạy; không phải kết quả. |
| D8 | Benchmark mỗi cell có warm-up và 9 lượt raw; median phần tử thứ 5. | Benchmark plan. | Kế hoạch, chưa timing. |
| D9 | Nếu không có corpus được phép, dùng DNA-style 1 MiB seed cố định và ít nhất 5 pattern. | R6. | Kế hoạch, chưa chạy. |
| D10 | Tích hợp source dưới `baseline/` và giữ ancestry nguyên gốc. | Merge commit `36299ed78615083eb04dc0d26c37bc7760e66ba0`, parent 2 là baseline SHA. | Đã làm local; push chờ kiểm tra cuối. |
| D11 | Research alphabet 320 dùng `vector<uint16_t>` symbol codes 0..319 với kernel riêng. | `std::string` chỉ biểu diễn tối đa 256 one-byte values. | Phương án, chưa triển khai. |
| D12 | Public visibility chỉ sau privacy/right-to-share review; không thay source repo visibility. | Yêu cầu hiện tại và lịch sử author metadata; upstream không có LICENSE file. | Repo cá nhân hiện private; review/decision còn chờ. |

## Việc cần xác nhận

- Syllabus Appendix A, weekly template và policy môn ở đâu?
- Giảng viên có yêu cầu empty-pattern convention khác baseline không?
- Có xác nhận/license riêng nào của tác giả baseline ngoài repo public và chỉ đạo tiếp tục mà em cung cấp không?
- Public repo có làm lộ thông tin author metadata trong 19 commit cá nhân trước tích hợp không? Cần giữ nguyên history theo yêu cầu.
- Username GitHub của giảng viên để cấp quyền nếu repo vẫn private.
- Máy/compiler được dùng cho timing benchmark và corpus nào được phép chia sẻ?

Không coi AI review là câu trả lời/confirmation của sinh viên hoặc giảng viên.
