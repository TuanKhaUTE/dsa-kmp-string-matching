# Checklist rubric Week 1 và Week 2

## Week 3 Phase 4 — kiểm toán tích lũy

Xem [bảng đối chiếu A1–A5, R1–R6](reports/week-3/PHASE4_AUDIT.md) và [timeline](reports/week-3/WEEK3_EVIDENCE_INDEX.md). Kiểm toán đọc source và tính lại từ raw CSV.

| Mục | Trạng thái |
|---|---|
| A1 | COMPLETE về evidence kỹ thuật, giờ sinh viên chờ xác nhận |
| A2 | PERSONAL CONFIRMATION REQUIRED |
| A3 | PARTIAL, reflection cá nhân còn chờ |
| A4 | PARTIAL, syllabus chính thức còn chờ |
| A5 | BLOCKED, hồ sơ nộp cuối tuần và thời điểm nộp chưa có |
| R1–R4 | COMPLETE về chức năng và kiểm thử, giới hạn API byte được ghi rõ |
| R5 | PARTIAL, có tái lập kỹ thuật, sinh viên cần xác nhận việc đọc và giải thích |
| R6 | COMPLETE, năm độ dài trên cùng corpus DNA-style |

**Nguồn:** `D:\School\DSA\rubric.pdf`, 12 trang; mục 3.1-3.2 và Week 2 requirements được đọc trực quan ngày 12/12/2026.<br>
**Ngày rà soát:** 14/12/2026<br>
**Tình trạng:** Week 1 đã được duyệt; hồ sơ kỹ thuật Week 2 và hướng dẫn teach-back đã chuẩn bị; giờ thực tế, reflection và phần trình bày của sinh viên còn chờ.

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

| Tiêu chí | Điểm | Bằng chứng Phase 1–3 | Trạng thái hiện tại |
|---|---:|---|---|
| A1 — Evidence of real progress | 2.0 | Incremental commits; full regression; 93-cell run có 2.511 raw timings, 279 medians, 93 diagnostics, manifest/checksums và analysis. Tại HEAD ccd8fdd có 83 commits, gồm 39 kế thừa và 15 Week 2. | Technical evidence có; giờ thực tế của em chờ xác nhận. |
| A2 — Own-words understanding / teach-back | 2.5 | Report/Word có guide gồm Rabin–Karp walkthrough, invariant, rolling hash bằng tay, collision verification, complexity và câu hỏi tự trả lời. | Guide đã chuẩn bị; em cần tự làm teach-back và live modification. |
| A3 — Critical use of AI | 1.5 | WEEK2_AI_DECLARATION.txt ghi prompt, output, lỗi DNA/CSV, các điều chỉnh và cách kiểm chứng. | Reflection riêng của em còn chờ tự viết. |
| A4 — Syllabus linkage | 1.0 | Project 17/String Algorithms, prefix/failure links, rolling hash, collision verification, complexity và benchmark mapping được nêu trong tài liệu. | Mapping dựa trên rubric Appendix A; syllabus chính thức chưa có để xác nhận wording. |
| A5 — Completeness & timeliness | 0.5 | Phase 1–3 evidence, portal/Word report, AI declaration, work log, teach-back guide và 15 commit links tại HEAD ccd8fdd. | Hồ sơ đã chuẩn bị; em cần rà soát trước khi nộp. Deadline 18/12 theo brief; giờ thực tế chờ xác nhận. |

## Week 2 Phase 1–3 final-product cross-check B1-B4

| Tiêu chí rubric | Artifact hiện có | Trạng thái / việc còn lại |
|---|---|---|
| B1 — correctness/completeness | 18 fixed cases, 4 collision assertions, 10.000 original differential + 10.000 match-rich differential + 10.000 LPS property patterns; Week 1 LPS/search traces. | Các lệnh do AI/tool chạy và log có thể tái lập; sinh viên cần tự walkthrough/review. |
| B2 — implementation/complexity | `src/rabin_karp.cpp`; `tools/week2/benchmark_runner.cpp`; complexity draft theo implementation và loop invariants. | Bản nháp có AI hỗ trợ; Kha cần tự diễn đạt derivation, giới hạn `int` và invariants trong teach-back. |
| B3 — experiments/evidence | Generator 93 cells; full raw/summary and diagnostics; five DNA pattern lengths on one corpus; analysis/chart; validator PASS. | 93-cell experiment hoàn tất; research reproduction 600 cases/320 alphabet chưa chạy; không khẳng định kết quả tổng quát ngoài input/máy này. |
| B4 — code/docs/history | Incremental code/docs/evidence commits, PowerShell workflow; source/tests ngoài baseline. | Full tests/evidence PASS; closeout report/portal/Word prepared; baseline/history và `baseline/results/` giữ nguyên. |
| A2/D — individual teach-back/defense | Guide câu hỏi và ví dụ có trong report; chưa có kết quả sinh viên tự trình bày. | Em tự hoàn thành phần trình bày/live modification. |
| E — AI transparency/reflection | AI Usage Log và khai báo Week 2 ghi công cụ, output, điều chỉnh và kiểm tra. | Em tự viết reflection cá nhân. |

## Week 3 Phase 1 — A1–A5

| Tiêu chí | Bằng chứng | Việc còn lại |
|---|---|---|
| A1 | Kernel `uint16_t`, test source và [transcript UTC](evidence/week-3/phase1-validation-2026-12-17.txt) | Research và thí nghiệm tối ưu chưa chạy |
| A2 | [Invariant và thiết kế](reports/week-3/PHASE1.md) | Em tự hand-trace và giải thích khi check-in |
| A3 | [AI log](../AI_USAGE_LOG.md) ghi thay đổi và phương pháp kiểm tra | Em tự viết reflection và xác nhận phần đã kiểm tra |
| A4 | Project 17, prefix function, string algorithms, complexity | Đối chiếu syllabus chính thức khi có |
| A5 | Hướng dẫn chạy và evidence Phase 1 | Báo cáo hoàn chỉnh Week 3 và các phase tiếp theo còn chờ |

## Week 3 Phase 3 — A1–A5

| Mục | Evidence | Còn thiếu |
|---|---|---|
| A1 | [Kernel và kết quả](reports/week-3/PHASE3.md), [regression](evidence/week-3/phase3-regression-2026-12-18.txt), 622 cặp | Giờ làm chờ em xác nhận |
| A2 | Invariant, giải thích và câu hỏi trong hướng dẫn | Em tự giải thích thay đổi và thực hiện teach-back |
| A3 | AI log ghi phạm vi hỗ trợ và kiểm tra | Reflection và xác minh cá nhân |
| A4 | Project 17, prefix function, failure links, phân tích complexity | Đối chiếu syllabus chính thức khi có |
| A5 | Có phân tích Before/After, biểu đồ và validator | Báo cáo nộp cuối tuần và xác nhận cá nhân còn chờ |

## Week 3 Phase 2 — cập nhật A1–A5

| Mục | Evidence | Còn thiếu |
|---|---|---|
| A1 | [Phase 2](reports/week-3/PHASE2.md), 600 case, raw/summary/manifest/diagnostics, regression và commit timestamps | Giờ làm thực tế chờ em xác nhận |
| A2 | Câu hỏi teach-back và giải thích methodology trong Phase 2 | Em tự trình bày, làm ví dụ và trả lời check-in |
| A3 | AI Usage Log ghi công cụ, output và phương pháp kiểm tra | Reflection cá nhân chờ em |
| A4 | Project 17, prefix function, failure links, rolling hash và complexity | Đối chiếu syllabus chính thức khi có |
| A5 | Protocol, phân tích, biểu đồ và hướng dẫn tái lập có sẵn | Optimization Phase 3, báo cáo cuối tuần và xác nhận cá nhân còn chờ |
