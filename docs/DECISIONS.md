# Quyết định và câu hỏi còn mở

**Ngày cập nhật:** 14/12/2026

## Các quyết định dựa trên source đã xác minh

| ID | Quyết định / quan sát | Cơ sở | Trạng thái |
|---|---|---|---|
| D1 | Dùng C++17 và standard library cho code tiếp nối. | README/source baseline. | Xác nhận bởi baseline. |
| D2 | Giữ API `buildLPS`, `KMPSearch`, `NaiveSearch` nhận `std::string`, trả `std::vector<int>`. | `baseline/include/search.h`. | Xác nhận bởi baseline. |
| D3 | Index là zero-based byte/code-unit offset. | `std::string` và output `vector<int>`. | Xác nhận cho baseline; UTF-8 code-point indexing không có. |
| D4 | Empty pattern trả vector rỗng; `m>n` cũng trả vector rỗng. | Guards trong baseline source. | Xác nhận bởi baseline; hỏi giảng viên nếu rubric môn đòi khác. |
| D5 | Sau match, đặt `j=lps[m-1]`. | `baseline/src/kmp.cpp`; giữ overlap. | Xác nhận bởi source và test overlap. |
| D6 | Baseline không có Rabin-Karp; phần mới đặt ngoài `baseline/`. | Baseline source audit và `src/rabin_karp.cpp`. | Phase 1 implementation đã thêm; correctness output ghi trong Week 2 evidence. |
| D7 | 10.000 original + 10.000 match-rich differential cases và 10.000 LPS property patterns <=200; summaries phải đếm cases thực chạy. | `tests/week2_core_tests.cpp`, fixed seeds trong TEST_PLAN. | Đã PASS; đây là AI/tool validation, không phải human verification. |
| D8 | Benchmark mỗi cell có warm-up và 9 lượt raw; median phần tử thứ 5. | `tools/week2/benchmark_runner.cpp`, BENCHMARK_PLAN. | Full 93 cells đã đo, kiểm median từ raw và validator PASS; phân tích/evidence lưu riêng. |
| D9 | Nếu không có corpus được phép, dùng DNA-style 1 MiB seed cố định và ít nhất 5 pattern trên cùng nội dung. | R6. | Full run có 5 pattern lengths 8/16/32/64/128 trên corpus chung, chèn lần lượt tại 1k/100k/250k/500k/900k; offsets/checksum/median lưu trong manifest/CSV. |
| D10 | Tích hợp source dưới `baseline/` và giữ ancestry nguyên gốc. | Merge commit `36299ed78615083eb04dc0d26c37bc7760e66ba0`, parent 2 là baseline SHA. | History đã push trước Phase 1; không rewrite/force-push. |
| D11 | Research alphabet 320 dùng `vector<uint16_t>` symbol codes 0..319 với kernel riêng. | `std::string` chỉ biểu diễn tối đa 256 one-byte values. | Phương án chưa triển khai; research reproduction 600 cases chưa chạy. |
| D12 | Không thay visibility repo nguồn. Repository cá nhân hiện Public theo phản hồi GVHD sinh viên cung cấp; GitHub REST API read-only xác nhận ngày 12/12/2026. | Instructor feedback (reported by student) và metadata GitHub (`visibility=public`, `default_branch=main`); lịch sử privacy review giữ nguyên theo thời điểm 10/12. | Visibility đã Public; không đổi tiếp nếu chưa có chỉ đạo mới. Giữ attribution/history, không rewrite. |

## Việc cần xác nhận

- Syllabus Appendix A và weekly report template chính thức ở đâu để đối chiếu?
- Có xác nhận/license riêng nào của tác giả baseline ngoài repo public và chỉ đạo tiếp tục mà em cung cấp không?
- Máy/compiler được dùng cho timing benchmark và corpus nào được phép chia sẻ?

Không coi AI review là câu trả lời/confirmation của sinh viên hoặc giảng viên.
