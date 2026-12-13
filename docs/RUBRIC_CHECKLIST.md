# Checklist rubric Tuần 1

**Nguồn:** `D:\School\DSA\rubric.pdf`, 12 trang; mục 3.1-3.2 và Week 2 requirements được đọc trực quan ngày 12/12/2026.<br>
**Ngày rà soát:** 13/12/2026<br>
**Tình trạng:** Week 1 được duyệt theo phản hồi được sinh viên cung cấp; Phase 2 test/harness artifacts đã chạy; human teach-back và giờ sinh viên còn chờ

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

## Week 2 weekly criteria A1-A5 (7.5 điểm)

Trong rubric, A1/A4/A5 được chấm theo nhóm; A2/A3 được chấm riêng từng sinh viên. Bảng này theo dõi artifact hiện có, không tự suy ra điểm.

| Tiêu chí | Điểm | Bằng chứng Phase 2 | Trạng thái hiện tại |
|---|---:|---|---|
| A1 — Evidence of real progress | 2.0 | Commit tăng dần, test log có seed/count, generator và smoke CSV được lưu; lịch sử baseline giữ nguyên. | Có evidence do AI/tool tạo và xác định nguồn; sinh viên cần rà soát, hiểu và xác nhận phần việc của mình. |
| A2 — Own-words understanding / teach-back | 2.5 | Có tài liệu complexity và map theo function/invariant để ôn. | Chưa có lời giải thích Week 2 do sinh viên tự viết, hand trace mới hoặc probe trả lời không gợi ý; chưa xác minh teach-back. |
| A3 — Critical use of AI | 1.5 | AI log ghi các phát hiện review, kiểm tra thực tế, thay đổi sau phát hiện và một hạn chế AI đã điều chỉnh. | Log được cập nhật; reflection cá nhân của sinh viên về điều khó, AI giúp/chưa giúp và lần sau làm khác vẫn chờ. |
| A4 — Syllabus linkage | 1.0 | Project 17 được map tới String Algorithms; công việc Week 2 gồm prefix/failure links, rolling hash, collision verification và complexity. | Mapping hiện dựa vào rubric Appendix A; syllabus chính thức của môn chưa có để đối chiếu terminology. |
| A5 — Completeness & timeliness | 0.5 | Phase 2 checklist, test output, raw/summary/diagnostic smoke CSV và hướng dẫn build. | Deliverable Phase 2 có; báo cáo/template cuối Week 2 chưa làm theo phạm vi yêu cầu, deadline 18/12 theo brief sinh viên cung cấp. |

## Week 2 Phase 2 final-product cross-check B1-B4

| Tiêu chí rubric | Artifact hiện có | Trạng thái / việc còn lại |
|---|---|---|
| B1 — correctness/completeness | 18 fixed cases, 4 collision assertions, 10.000 original differential + 10.000 match-rich differential + 10.000 LPS property patterns; Week 1 LPS/search traces. | Các lệnh do AI/tool chạy và log có thể tái lập; sinh viên cần tự walkthrough/review. |
| B2 — implementation/complexity | `src/rabin_karp.cpp`; `tools/week2/benchmark_runner.cpp`; complexity draft theo implementation và loop invariants. | Bản nháp có AI hỗ trợ; Kha cần tự diễn đạt derivation, giới hạn `int` và invariants trong teach-back. |
| B3 — experiments/evidence | Generator kiểm tra 93 cells; smoke trên 5 cells; raw/summary CSV và diagnostics. | Chưa chạy 93-cell full experiment hay research reproduction; smoke không là kết luận performance. |
| B4 — code/docs/history | Incremental test/harness commits, PowerShell workflow; source/tests đặt ngoài baseline. | Code validation PASS; baseline/history được giữ; chưa tạo báo cáo cuối tuần. |
| A2/D — individual teach-back/defense | Chưa có bản teach-back riêng do sinh viên viết hoặc bằng chứng oral defense. | Chưa hoàn thành; AI không viết thay phần xác nhận cá nhân. |
| E — AI transparency/reflection | AI Usage Log ghi cả công cụ, kiểm tra, lệnh test sai ban đầu và cách xử lý. | Sinh viên cần thêm reflection của mình về điều khó, AI hỗ trợ/chưa tốt và điều sẽ làm khác. |
