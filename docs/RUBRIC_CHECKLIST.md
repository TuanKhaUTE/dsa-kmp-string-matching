# Đối chiếu rubric Week 1–3

## Cập nhật hồ sơ Week 3 ngày 21/12

**Bổ sung 22/12 UTC** [ASan/UBSan Linux](evidence/week-3/linux-sanitizers-2026-12-22.txt) PASS cho symbol và KMP After. Leak probe phát hiện rò cố ý. Evidence hỗ trợ A1 và đối chiếu R3/R5.

| Mục | Trạng thái và evidence |
|---|---|
| A1 | Có timeline, diff, trace và log kiểm thử. [Work log](reports/week-3/WEEK3_WORK_LOG.md) còn chờ giờ thực tế. |
| A2 | Sinh viên xác nhận hoàn thành tự học và teach-back, có thể tự triển khai lại thuật toán. [Giải thích](reports/week-3/REPORT.md), [guide](reports/week-3/TEACHBACK_GUIDE.md). Kết quả oral defense chưa được cung cấp. |
| A3 | Sinh viên xác nhận hoàn thành reflection. [Reflection](reports/week-3/REFLECTION.md), [AI log](../AI_USAGE_LOG.md) và [khai báo](../WEEK3_AI_DECLARATION.txt) ghi phạm vi hỗ trợ. |
| A4 | [Report](reports/week-3/REPORT.md) liên hệ Project 17 với prefix function, O(n+m) và naive worst case. Syllabus chính thức còn chờ đối chiếu. |
| A5 | [Word](reports/week-3/DSA_Week3_ProgressReport_KMP.docx) và [portal](../WEEK3_PORTAL_SUBMISSION.txt) đã chuẩn bị. Giờ làm đã xác nhận 11 giờ. Thời điểm nộp chờ portal ghi nhận. |

R1–R6 mục 3.3 là dấu hiệu để hỏi thêm. Lịch sử có diff trung gian và attribution, source được đối chiếu với báo cáo và test, sinh viên đã xác nhận teach-back. Chưa có dữ liệu các nhóm khác để đánh giá R4. Việc chấm và kiểm tra cá nhân thuộc GVHD.

## Mapping theo rubric gốc (đối chiếu trước xác nhận cuối)

Nguồn gốc: `rubric.pdf` do giảng viên cung cấp, mục 3.1–3.3 và Appendix A. PDF không được đưa lên repo. Các nhãn A và R dưới đây theo PDF. R là **red flags để hỏi thêm**, không phải yêu cầu chức năng hoặc điểm. Các nhãn R1–R6 từng dùng trong BASELINE_AUDIT là nhãn yêu cầu nội bộ; xem phần cuối.

### Mục 3.2 — tiêu chí báo cáo tuần

| Nguyên văn tên tiêu chí và yêu cầu mức Excellent | Công việc và kết quả | Evidence | Trạng thái / còn thiếu |
|---|---|---|---|
| A1. Evidence of real progress (2.0): “Dated, verifiable artifacts (commits/diffs, hand traces, test output) match the week's expectations; work visibly builds on previous weeks; false starts and fixes are shown.” | Có lịch sử, trace Week 1, core Week 2, kernel và thí nghiệm Week 3. | [Timeline](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/99905e268d5121ca925769b4eaf40caa17c0741e/docs/reports/week-3/WEEK3_EVIDENCE_INDEX.md), [audit](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/7e71d77f782aa83a3f25609c26595479e29bf757) | Có evidence kỹ thuật; giờ thực tế đã xác nhận 11 giờ. |
| A2. Own-words understanding / teach-back (2.5): “Explanations are specific to THIS project (own names, own trace table or sketch), correct, include a worked example done by hand; weekly probe answered correctly without prompting.” | Có trace Week 1 và hướng dẫn ôn Week 3. | [Guide](reports/week-3/TEACHBACK_GUIDE.md) | Em cần tự làm trace, giải thích và trả lời check-in; ví dụ công cụ không thay thế phần cá nhân. |
| A3. Critical use of AI (1.5): “Log complete; each major AI output has a stated verification method (tests, hand trace, docs) and what was changed; at least one AI error/weakness identified and explained.” | Có log nguồn gốc, lỗi oracle và định dạng hash, cách kiểm tra. | [AI log](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/99905e268d5121ca925769b4eaf40caa17c0741e/AI_USAGE_LOG.md) | Có log công cụ; em cần đọc, bổ sung phần cá nhân thực tế. |
| A4. Syllabus linkage (1.0): “Maps the week's work to named syllabus topics (Appendix A) and uses course terminology and techniques correctly.” | Project 17: String algorithms; prefix function, O(n+m), naive worst case. | [Appendix mapping](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/99905e268d5121ca925769b4eaf40caa17c0741e/docs/reports/week-3/PHASE4_AUDIT.md) | Có mapping theo Appendix A; syllabus chính thức chưa có để đối chiếu. |
| A5. Completeness & timeliness (0.5): “On time; every template section completed.” | Có bản nháp và evidence; chưa nộp. | [Audit](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/99905e268d5121ca925769b4eaf40caa17c0741e/docs/reports/week-3/PHASE4_AUDIT.md) | Chưa xác nhận template, deadline, nộp và phần cá nhân. Không dự đoán điểm. |

A1/A4/A5 chấm theo nhóm; A2/A3 chấm cá nhân. Mục 3.1 yêu cầu mỗi tuần có phần chung và teach-back riêng, link repository tại trạng thái tuần đó.

### Mục 3.3 — red flags và câu hỏi tiếp theo

| Nguyên văn | Đối chiếu evidence | Còn cần |
|---|---|---|
| R1: “Sudden jump in code sophistication between weeks with no intermediate commits” | Có các diff Phase 1–4 trong [timeline](reports/week-3/WEEK3_EVIDENCE_INDEX.md). | Giải thích nguồn gốc và quá trình; không suy ra vi phạm từ độ phức tạp. |
| R2: “Report prose is polished, but the student cannot restate it in conversation” | Có guide [teach-back](reports/week-3/TEACHBACK_GUIDE.md). | Chưa có check-in cá nhân. |
| R3: “Report describes behavior or functions that do not exist in the code (or vice versa)” | [Audit source](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/99905e268d5121ca925769b4eaf40caa17c0741e/docs/reports/week-3/PHASE4_AUDIT.md) ghi sửa oracle và offset. | Em cần chỉ đúng code khi giải thích. |
| R4: “Near-identical structure/phrasing/bugs across different groups” | Có attribution baseline [nguồn](https://github.com/tobyasteria/KMP-String-Matching); chưa có dữ liệu các nhóm khác. | Không thể kết luận so sánh giữa các nhóm. |
| R5: “Invented APIs, citations, formulas or results that cannot be reproduced” | [Audit CSV](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/99905e268d5121ca925769b4eaf40caa17c0741e/docs/evidence/week-3/phase4-benchmark-audit-groups.json) tính lại thống kê. | Sẵn sàng giải thích cách kiểm tra; chưa có xác nhận cá nhân. |
| R6: “Inconsistent coding style, naming, or language idioms across commits” | [AI log](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/99905e268d5121ca925769b4eaf40caa17c0741e/AI_USAGE_LOG.md) ghi nguồn gốc code. | Giải thích phần kế thừa và phần AI viết. |

R7 hỏi tính nhất quán thời gian AI log với commit; R8 hỏi lỗi hoặc thử nghiệm thất bại. [Audit](reports/week-3/PHASE4_AUDIT.md) ghi lỗi định dạng hash và sửa source. Các dấu hiệu chỉ dẫn tới câu hỏi thêm, không tự động trừ điểm.

### Mục 3.1 — yêu cầu theo tuần

| Tuần | Yêu cầu | Evidence / phần còn thiếu |
|---|---|---|
| 1 | Problem, approach và cấu trúc, hand trace 5–8 phần tử, test plan, syllabus, AI brainstorming | [Week 1](../README.md), [baseline audit](BASELINE_AUDIT.md); trace có hướng dẫn AI, cần tự giải thích. Week 1 được duyệt theo thông tin sinh viên cung cấp. |
| 2 | Core chạy được, test tái hiện trace, complexity draft, lỗi AI và cách phát hiện; teach-back dòng code, invariant, test output | [Week 2](reports/week-2/REPORT.md), 26/26 core, benchmark 93 cells; phần giải thích cá nhân chờ xác nhận. |
| 3 | Features, harness, varied/adversarial inputs, empirical vs theoretical, optimization có dữ liệu; bảng/plot, surprises, edge cases | [Phase 3](reports/week-3/PHASE3.md), [audit](reports/week-3/PHASE4_AUDIT.md); 600 research, 622 cặp tối ưu. Bản nháp và teach-back cá nhân còn chờ. |
| 4 | Final report, clean repo, final complexity, limitations, AI log, 10 Q&A tự chuẩn bị, reflection, self-quiz, điều sẽ đổi nếu thêm 2 tuần, mapping mọi yêu cầu tới code | Chỉ lập kế hoạch; chưa thực hiện Week 4. |

### Appendix A — Project 17

Nguyên văn: “KMP matching | String algorithms | prefix function, O(n+m), naive worst case | STRING”. [LPS và Naive](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/99905e268d5121ca925769b4eaf40caa17c0741e/src/symbol_search.cpp) thể hiện prefix và chi phí thử cửa sổ; [After](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/99905e268d5121ca925769b4eaf40caa17c0741e/src/student_kmp.cpp) quét theo failure links. Syllabus chính thức chưa được cung cấp.

### Nhãn yêu cầu nội bộ trước đây

R1 KMP/overlap; R2 so sánh KMP/Naive; R3 Rabin–Karp/collision; R4 LPS properties; R5 nghiên cứu; R6 DNA. Đây là nhãn theo [baseline audit](BASELINE_AUDIT.md), không phải R1–R6 của rubric gốc. [Phase 4 audit](reports/week-3/PHASE4_AUDIT.md) là bản lịch sử có nhãn cũ.


## Đối chiếu Week 4 ngày 27/12/2026

| Mục | Evidence và phần còn thiếu |
|---|---|
| A1 | [Audit sạch](evidence/week-4/correctness-clean-20261227T073128Z.txt), [báo cáo](reports/week-4/REPORT.md), lịch sử diff và trace. Giờ Week 4 chờ xác nhận. |
| A2 | [Ví dụ và câu hỏi](reports/week-4/REPORT.md) sát source. Sinh viên đã xác nhận teach-back Week 3. Tự kiểm tra và bảo vệ Week 4 chờ xác nhận. |
| A3 | [AI log](../AI_USAGE_LOG.md) và [khai báo](../WEEK4_AI_DECLARATION.txt) ghi nguồn gốc, lỗi và cách kiểm tra. |
| A4 | [Mapping Project 17](reports/week-4/REPORT.md) nối prefix function, O(n+m) và naive worst case với source, test và commit. |
| A5 | [Word](reports/week-4/DSA_Final_Report_Week4_KMP.docx) và [portal](../WEEK4_PORTAL_SUBMISSION.txt) đã chuẩn bị. Thời điểm nộp chờ portal ghi nhận. |

R1 có diff trung gian, R2 có bài ôn và phần teach-back Week 3 đã được xác nhận, R3 đối chiếu source và test, R4 giữ attribution và thiếu dữ liệu nhóm khác, R5 có audit CSV và sanitizer, R6 ghi nguồn gốc thay đổi trong AI log. Các dấu hiệu dùng để chuẩn bị câu hỏi kiểm tra. Điểm và kết quả bảo vệ do GVHD đánh giá.

## Week 4 — rà soát 30/12/2026

- A1: Work log Week 4 ghi 8 giờ học cá nhân theo xác nhận của sinh viên, cùng evidence và lịch sử commit.
- A2: Sinh viên xác nhận đã ôn tập Week 4. Câu hỏi và bài sửa trong mục 7 dùng để chuẩn bị. Bảo vệ trực tiếp chờ GVHD đánh giá.
- A3: Khai báo AI trong mục 9 đồng bộ với WEEK4_AI_DECLARATION.txt; có output, phần cá nhân và cách kiểm chứng.
- A4: Bảng Project 17 trong báo cáo liên hệ prefix function, O(n+m) và trường hợp xấu của Naive.
- A5: REPORT.md, Word, portal và work log đã đồng bộ. Thời điểm nộp do portal ghi nhận.
- B1–B4, C1–C3, D1–D4, E1–E2: xem bảng mapping trong báo cáo Week 4. Điểm bảo vệ và reflection được GVHD đánh giá theo thực tế.
