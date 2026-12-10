# Checklist rubric Tuần 1

**Nguồn:** `D:\School\DSA\rubric.pdf`, mục 3.1-3.2.<br>
**Ngày rà soát:** 10/12/2026<br>
**Tình trạng:** Baseline đã xác minh và test; syllabus chính thức/teach-back còn chờ

Rubric yêu cầu báo cáo chung và phần teach-back cá nhân. Checklist này nêu artifact quan sát được, không dự đoán điểm và không đánh đồng công việc của nhóm trước với công việc mới của em.

| Tiêu chí | Bằng chứng hiện có | Trạng thái |
|---|---|---|
| A1. Tiến độ thật, artifact và lịch sử (2.0) | Hai ảnh hand trace thật do em cung cấp; baseline main SHA/39 commit đã tích hợp dưới `baseline/`; original tests 17/17, validation 5/5, custom trace verifier PASS; output được lưu. | Có artifact và kiểm chứng chạy được; phần trace có hướng dẫn AI, chưa chứng minh teach-back. |
| A2. Hiểu bằng lời riêng / teach-back (2.5) | Có giải thích và câu hỏi tự luyện trong report. | Còn chờ em tự viết lại và giải thích độc lập. |
| A3. AI log và xác minh (1.5) | `AI_USAGE_LOG.md` phân biệt prompt/đầu ra AI, AI review, human verification, command/test thật và giới hạn. | Có log; em cần rà soát nội dung khai báo trước khi nộp. |
| A4. Syllabus mapping (1.0) | Map Project 17 tới `baseline/src/kmp.cpp`, `baseline/src/naive.cpp`, `baseline/tests/test_cases.cpp`; rubric yêu cầu xác nhận Appendix A. | Tạm thời; syllabus chính thức chưa có. |
| A5. Đủ mục và đúng hạn (0.5) | Report Word/portal, commit links, ảnh trace, test output và baseline audit. | Gần hoàn tất artifact; privacy/right-to-share decision, student review/teach-back và syllabus check còn mở. Deadline brief 11/12/2026. |

## Rubric checks

- [x] Bài toán và contract baseline được mô tả; gồm empty pattern và overlap.
- [x] Hand trace thật có ảnh; ghi rõ ChatGPT hướng dẫn và AI review.
- [x] Original tests và benchmark-validation command/output thật được lưu.
- [x] KMP proof không còn khẳng định 2n khi source có comparison operators lặp; baseline-specific cận bảo thủ được giải thích.
- [x] Research alphabet 320 có phương án `uint16_t` riêng hoặc giới hạn tái lập.
- [ ] Em tự làm independent teach-back/oral defense.
- [ ] Đối chiếu syllabus Appendix A / weekly template chính thức.
- [ ] Quyết định việc công khai email author có sẵn trong history và làm rõ quyền chia sẻ baseline chưa có LICENSE; repository cá nhân hiện private.
- [ ] Em rà lại report, AI declaration, commit links và xác nhận dữ kiện trước khi nộp.

Không ghi nhận hoàn thành độc lập phần nào chỉ dựa trên AI review.
