# Chỉ mục evidence Week 3

## Hồ sơ nộp Week 3

- [Báo cáo chính thức](REPORT.md) và [Word](DSA_Week3_ProgressReport_KMP.docx)
- [Portal](../../../WEEK3_PORTAL_SUBMISSION.txt) và [khai báo AI](../../../WEEK3_AI_DECLARATION.txt)
- [Reflection](REFLECTION.md), [teach-back](TEACHBACK_GUIDE.md), [work log](WEEK3_WORK_LOG.md)
- [Kiểm tra hồ sơ và bố cục Word](../../evidence/week-3/final-submission-validation-2026-12-21.txt)
- [ASan/UBSan Linux và leak probe](../../evidence/week-3/linux-sanitizers-2026-12-22.txt) · [GitHub Actions](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/actions/runs/50955220486)
- Sinh viên xác nhận hoàn thành tự học, reflection và teach-back. Giờ thực tế còn chờ điền.

## Cập nhật 21/12

[Work log và 27 SHA đến 20/12](WEEK3_WORK_LOG.md) ghi timestamp UTC, thay đổi và giờ cá nhân còn chờ. [Giải thích diff](GIT_DIFF_EXPLANATION.md), [report draft](REPORT_DRAFT.md), [reflection](REFLECTION_DRAFT.md), [AI declaration](AI_DECLARATION_DRAFT.md), [teach-back](TEACHBACK_GUIDE.md). Các commit finalization mới được kiểm tra qua Git history; không sửa benchmark lịch sử.

## Bổ sung 20/12 — chuẩn bị hồ sơ

Checkpoint trước finalization: [99905e2](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/99905e268d5121ca925769b4eaf40caa17c0741e), 110 commit. Bảng bên dưới là timeline 19 commit trước Phase 4; Phase 4 thêm 6 commit.

- [Finalization](FINALIZATION.md): nguồn feedback và các điểm sửa.
- [Report draft](REPORT_DRAFT.md), [reflection draft](REFLECTION_DRAFT.md), [AI declaration draft](AI_DECLARATION_DRAFT.md): chờ em đọc và xác nhận.
- [Rubric](../../RUBRIC_CHECKLIST.md): mapping theo PDF gốc; R1–R6 là red flags.
- [Teach-back](TEACHBACK_GUIDE.md) và [script](../../../tools/week3/check_worked_examples.py): ví dụ tham khảo đã kiểm tra, chưa xác nhận em tự làm.

Checkpoint trước Phase 4 là 2fa9f9f5006c79b57135b342a86c9f5719ec94da. Bảng liệt kê 19 commit Week 3 đến checkpoint này, theo thứ tự Git. Timestamp lấy từ author và committer của Git, chuẩn UTC. Thời gian commit không phải giờ làm của sinh viên.

| # | Phase | Full SHA | Author UTC | Committer UTC | Lý do |
|---:|---|---|---|---|---|
| 1 | 1 | [8364094586e9e97ce546d307595f7147038b05db](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/8364094586e9e97ce546d307595f7147038b05db) | 2026-12-17T02:38:07Z | trùng author | Thêm API và kernel symbol 16 bit |
| 2 | 1 | [86b3e6500bf7770c797b6a35bec7e7ee1581ee79](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/86b3e6500bf7770c797b6a35bec7e7ee1581ee79) | 2026-12-17T02:39:28Z | trùng author | Kiểm tra alphabet rộng, overlap và collision |
| 3 | 1 | [133b5bcdc7db269c87447c61029433b4d7abd17d](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/133b5bcdc7db269c87447c61029433b4d7abd17d) | 2026-12-17T02:41:22Z | trùng author | Lưu kết quả Phase 1 |
| 4 | 2 | [ecdb112709a2cbabfdcace1270ab4b0ec4a28da9](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/ecdb112709a2cbabfdcace1270ab4b0ec4a28da9) | 2026-12-17T03:20:06Z | trùng author | Chốt protocol nghiên cứu |
| 5 | 2 | [43931d29fdfe892efe886570c13cd13fd42689fe](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/43931d29fdfe892efe886570c13cd13fd42689fe) | 2026-12-17T03:21:11Z | trùng author | Sinh dữ liệu xác định theo seed |
| 6 | 2 | [70a3e4e70cd72d4312c46967dfff0fd40cfb3124](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/70a3e4e70cd72d4312c46967dfff0fd40cfb3124) | 2026-12-17T03:24:39Z | trùng author | Đo luân phiên ba thuật toán |
| 7 | 2 | [2d57462b77dfcf1018fafcae6cd4f78ff89b5c79](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/2d57462b77dfcf1018fafcae6cd4f78ff89b5c79) | 2026-12-17T03:24:56Z | trùng author | Kiểm tra ma trận và CSV |
| 8 | 2 | [7c6c5c233af7be30c42338e1c5c2bc6bf2c0c551](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/7c6c5c233af7be30c42338e1c5c2bc6bf2c0c551) | 2026-12-17T03:29:12Z | trùng author | Lưu 600 ca và validation |
| 9 | 2 | [23ba58ca36acfd7992d3809eec8fe7a04dea688d](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/23ba58ca36acfd7992d3809eec8fe7a04dea688d) | 2026-12-17T03:29:49Z | trùng author | Tổng hợp tỷ số và biểu đồ |
| 10 | 2 | [bcd5fbb581e84060238b92e9a5b6eff527919aae](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/bcd5fbb581e84060238b92e9a5b6eff527919aae) | 2026-12-17T03:32:41Z | trùng author | Đồng bộ rubric và evidence |
| 11 | 3 | [cb634a883748841a52f56bb31ea98777c1ba19bb](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/cb634a883748841a52f56bb31ea98777c1ba19bb) | 2026-12-18T07:13:48Z | trùng author | Chuẩn bị runner Before/After |
| 12 | 3 | [10e376c37aca8df3fd847d63bc0de5ee32c6c96c](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/10e376c37aca8df3fd847d63bc0de5ee32c6c96c) | 2026-12-18T07:13:57Z | trùng author | Thêm test và validator |
| 13 | 3 | [23ed99bccd359c47ebfbb906b833bac34eeab9c2](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/23ed99bccd359c47ebfbb906b833bac34eeab9c2) | 2026-12-18T07:16:18Z | trùng author | Giải thích thiết kế và invariant |
| 14 | 3 | [b20103948dde4173168881ec6cc9f192be5f2689](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/b20103948dde4173168881ec6cc9f192be5f2689) | 2026-12-18T07:17:17Z | trùng author | Lưu regression chuẩn bị |
| 15 | 3 | [49ecd083f35bd6e2b533ee4a9551b513435d4695](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/49ecd083f35bd6e2b533ee4a9551b513435d4695) | 2026-12-18T07:27:50Z | trùng author | Triển khai After giảm so sánh |
| 16 | 3 | [1b7f88d3669383fbe77a13d6d6044244889d9fe9](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/1b7f88d3669383fbe77a13d6d6044244889d9fe9) | 2026-12-18T07:27:50Z | trùng author | Kiểm tra bộ đếm hai phiên bản |
| 17 | 3 | [c67edccb7bfb04d087bb7dc070dd699ec0c0c655](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/c67edccb7bfb04d087bb7dc070dd699ec0c0c655) | 2026-12-18T07:31:30Z | trùng author | Lưu 622 cặp timing |
| 18 | 3 | [3e2fcc119323d342bc11bf1776659aebb0694398](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/3e2fcc119323d342bc11bf1776659aebb0694398) | 2026-12-18T07:34:35Z | trùng author | Phân tích kết quả và biểu đồ |
| 19 | 3 | [2fa9f9f5006c79b57135b342a86c9f5719ec94da](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/2fa9f9f5006c79b57135b342a86c9f5719ec94da) | 2026-12-18T07:34:47Z | trùng author | Đồng bộ kế hoạch và AI log |

## Bằng chứng

- [Phase 1](PHASE1.md) và [test log](../../evidence/week-3/phase1-validation-2026-12-17.txt).
- [Phase 2](PHASE2.md), [protocol](RESEARCH_PROTOCOL.md), [phân tích](RESEARCH_ANALYSIS.md), [raw và metadata](../../evidence/week-3/research-full/).
- [Phase 3](PHASE3.md), [raw và metadata](../../evidence/week-3/optimization-full/), [biểu đồ](../../evidence/week-3/optimization-analysis/speedup.svg).
- [Audit Phase 4](PHASE4_AUDIT.md), [kết quả độc lập](../../evidence/week-3/phase4-benchmark-audit-groups.json), [kiểm thử](../../evidence/week-3/phase4-audit-final-2026-12-19.txt).
- [Hướng dẫn ôn tập](TEACHBACK_GUIDE.md), [AI log](../../../AI_USAGE_LOG.md), [rubric](../../RUBRIC_CHECKLIST.md).

Các commit Phase 4 được ghi riêng trong Git history sau checkpoint. 39 commit nguồn của nhóm trước còn reachable qua merge baseline; xem [audit baseline](../../BASELINE_AUDIT.md).
