# Checklist rubric Tuần 1

**Nguồn:** `D:\School\DSA\rubric.pdf`, 12 trang; mục 3.1-3.2 và Week 2 requirements được đọc trực quan ngày 12/12/2026.<br>
**Ngày rà soát:** 12/12/2026<br>
**Tình trạng:** Week 1 được duyệt theo phản hồi sinh viên cung cấp; Phase 1 Week 2 correctness artifacts đã tạo; human teach-back còn chờ

Rubric yêu cầu báo cáo chung và phần teach-back cá nhân. Checklist này nêu artifact quan sát được, không dự đoán điểm và không đánh đồng công việc của nhóm trước với công việc mới của em.

| Tiêu chí | Bằng chứng hiện có | Trạng thái |
|---|---|---|
| A1. Tiến độ thật, artifact và lịch sử (2.0) | Hai ảnh hand trace thật do em cung cấp; baseline main SHA/39 commit đã tích hợp dưới `baseline/`; original tests 17/17, validation 5/5, custom trace verifier PASS; output được lưu. | Có artifact và kiểm chứng chạy được; phần trace có hướng dẫn AI, chưa chứng minh teach-back. |
| A2. Hiểu bằng lời riêng / teach-back (2.5) | Có giải thích và câu hỏi tự luyện trong report. | Còn chờ em tự viết lại và giải thích độc lập. |
| A3. AI log và xác minh (1.5) | `AI_USAGE_LOG.md` phân biệt prompt/đầu ra AI, AI review, human verification, command/test thật và giới hạn. | Có log; em cần rà soát nội dung khai báo trước khi nộp. |
| A4. Syllabus mapping (1.0) | Map Project 17 tới `baseline/src/kmp.cpp`, `baseline/src/naive.cpp`, `baseline/tests/test_cases.cpp`; rubric yêu cầu xác nhận Appendix A. | Tạm thời; syllabus chính thức chưa có. |
| A5. Đủ mục và đúng hạn (0.5) | Report Word/portal, commit links, ảnh trace, test output và baseline audit. | Phản hồi sinh viên cho biết GVHD duyệt Week 1 ngày 11/12; sinh viên vẫn cần xác nhận nội dung của mình và đối chiếu syllabus. Deadline brief 11/12/2026. |

## Rubric checks

- [x] Bài toán và contract baseline được mô tả; gồm empty pattern và overlap.
- [x] Hand trace thật có ảnh; ghi rõ ChatGPT hướng dẫn và AI review.
- [x] Original tests và benchmark-validation command/output thật được lưu.
- [x] KMP proof không còn khẳng định 2n khi source có comparison operators lặp; baseline-specific cận bảo thủ được giải thích.
- [x] Research alphabet 320 có phương án `uint16_t` riêng hoặc giới hạn tái lập.
- [ ] Em tự làm independent teach-back/oral defense.
- [ ] Đối chiếu syllabus Appendix A / weekly template chính thức.
- [x] Repository cá nhân được GitHub REST API read-only xác nhận Public ngày 12/12/2026; privacy review 10/12 vẫn là historical snapshot.
- [ ] Em rà lại report, AI declaration, commit links và xác nhận dữ kiện trước khi nộp.

Không ghi nhận hoàn thành độc lập phần nào chỉ dựa trên AI review.

## Week 2 Phase 1 checkpoints từ rubric

| Tiêu chí rubric | Artifact hiện có | Trạng thái / việc còn lại |
|---|---|---|
| B1 — correctness/completeness | 17 original tests, 5 baseline validations, fixed edge/trace tests, 10.000 differential cases, 10.000 LPS properties và forced-collision checks. | Các lệnh do AI/tool chạy và log có thể tái lập; sinh viên cần tự walkthrough/review. |
| B2 — implementation/complexity | `src/rabin_karp.cpp`; complexity draft ở `docs/reports/week-2/COMPLEXITY_ANALYSIS.md`. | Bản nháp có AI hỗ trợ; Kha cần tự diễn đạt derivation và invariants trong teach-back. |
| B3 — experiments/evidence | Core correctness evidence và 93-cell benchmark plan. | Không có timing benchmark ở Phase 1; benchmark/research suite còn chờ phase sau. |
| B4 — code/docs/history | Build script PowerShell; source/tests ngoài baseline; code commit `64cd4a1`; tài liệu/evidence được cập nhật trong commit docs đi kèm. | Code validation đã PASS trước commit; lịch sử và snapshot baseline được giữ nguyên. |
| A2/D — individual teach-back/defense | Chưa có bản teach-back riêng do sinh viên viết hoặc bằng chứng oral defense. | Chưa hoàn thành; AI không viết thay phần xác nhận cá nhân. |
| E — AI transparency/reflection | AI Usage Log ghi cả công cụ, kiểm tra, lệnh test sai ban đầu và cách xử lý. | Sinh viên cần thêm reflection của mình về điều khó, AI hỗ trợ/chưa tốt và điều sẽ làm khác. |
