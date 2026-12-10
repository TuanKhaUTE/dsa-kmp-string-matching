# Kế hoạch Final Project bốn tuần

**Sinh viên:** Trần Tuấn Kha (23110028)<br>
**Đề tài:** KMP String Matching<br>
**Ngày cập nhật:** 10/12/2026<br>
**Giai đoạn:** Hoàn tất hồ sơ Week 1; Week 2 chưa bắt đầu

## Mục tiêu

Tiếp tục đúng baseline do giảng viên gửi, giữ riêng source/history nhóm trước với công việc của em, rồi bổ sung phần còn thiếu theo R1-R6. Repository đã xác minh là [tobyasteria/KMP-String-Matching](https://github.com/tobyasteria/KMP-String-Matching), SHA `faea3a8c09ba217b797a2b40d97567538329c371`, 39 commit reachable, C++17. Chi tiết nằm trong [BASELINE_AUDIT.md](BASELINE_AUDIT.md).

## Week 1 — tìm hiểu, tiếp nhận và lập kế hoạch

- Tiếp nhận baseline dưới `baseline/`, đọc README, API, source và test; bảo toàn 39 commit bằng merge ancestry.
- Build/test baseline với G++ 16.2.0: 17/17 original cases, 5/5 benchmark-validation cases. Dùng verifier tạm để so hand-trace inputs với KMP/Naive; raw output đã lưu.
- Hai ảnh hand trace là ảnh thật em cung cấp. Em làm theo hướng dẫn ChatGPT; ChatGPT review. Independent teach-back/oral defense vẫn còn chờ.
- Cập nhật thiết kế/API cho `std::string`, `vector<int>`, empty pattern -> empty vector, byte offset 0-based và overlap.
- Không thêm thuật toán/tính năng của em trong Week 1. Không chạy timing benchmark.
- Appendix A syllabus chính thức chưa tìm thấy; mapping còn tạm theo rubric PDF.

## Week 2 — core implementation và correctness tests (chưa bắt đầu)

Week 2 phải có phần triển khai và kiểm thử core theo rubric, không chỉ audit và không dời toàn bộ implementation sang Week 3.

1. Giữ nguyên, build và rerun tests gốc trước mỗi thay đổi.
2. Bổ sung differential oracle tests giữa `KMPSearch`, `NaiveSearch` và Rabin-Karp trên input cố định và tối thiểu mục tiêu 10.000 input sinh bằng seed đã ghi; lưu số case và mismatch thực tế.
3. Implement `RabinKarpSearch` phù hợp API `std::string` / `vector<int>` vì audit không tìm thấy Rabin-Karp. Xác minh từng hash candidate bằng symbol thật; thêm test true matches và test seam tạo false collision.
4. Bổ sung property tests cho `buildLPS` trên mẫu tối đa 200 symbol, kiểm tra bounds, border oracle và failure-link chain giảm nghiêm ngặt tới 0.
5. Chốt chứng minh correctness/complexity theo source thật; giữ empty-pattern behavior của baseline là vector rỗng trừ khi có hướng dẫn chính thức khác.
6. Chạy lại original tests và toàn bộ test mới; lưu command, compiler, output, seed và giới hạn. Không chạy timing benchmark trước khi output/correctness qua.

## Week 3 — phân tích thực nghiệm và nghiên cứu

- Chạy benchmark KMP/Naive/Rabin-Karp trên random và adversarial inputs; lưu raw CSV, warm-up và ít nhất 5 lượt/cell (kế hoạch hiện dùng 9), báo median.
- Chạy bộ kiểm tra tham chiếu nghiên cứu tách riêng. Alphabet 320 cần `std::vector<std::uint16_t>` với kernel symbol-level; core `std::string` không thể biểu diễn 320 giá trị one-byte symbols. Nếu không triển khai kernel, báo rõ là tái lập một phần.
- Đọc bài KMP gốc và bài thực nghiệm; Kha tự ghi chú, tái lập một claim định lượng và nêu khác biệt protocol.
- Kiểm tra counters riêng để instrumentation không làm thay đổi timing.

## Week 4 — corpus, tổng hợp và bảo vệ

- Tạo/chọn corpus được phép dài khoảng 1 MiB hoặc DNA-style tái lập; chạy ít nhất 5 pattern độ dài khác nhau, lưu nguồn/seed/command/output/thời gian thật.
- Rerun original + new tests từ trạng thái sạch; kiểm tra toàn bộ CSV, links và hướng dẫn build.
- Hoàn thiện báo cáo/AI log, cập nhật rubric, chuẩn bị defense dựa trên source và tự tập giải thích/đổi mã.

## Cổng hoàn tất Week 1 và các việc còn thiếu

- Baseline audit/test: đã chạy; xem [output](evidence/week-1/baseline-validation-2026-12-10.txt).
- Hand trace: có hai ảnh thật, có hướng dẫn và AI review; teach-back chưa xác minh.
- Cần em tự rà lại và viết lại phần giải thích bằng lời mình; cần syllabus Appendix A và mẫu tuần chính thức.
- Repository cá nhân hiện private trong lúc rà soát author metadata/quyền công khai; baseline root không có LICENSE file. Không push vào repo nguồn.

Không bắt đầu Week 2 cho tới khi em chủ động mở giai đoạn đó.
