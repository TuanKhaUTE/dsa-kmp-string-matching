# Chuẩn bị hồ sơ Week 3 — 20/12/2026

**Cập nhật 21/12** Sinh viên xác nhận hoàn thành tự học, reflection và teach-back, có thể tự triển khai lại thuật toán. [Báo cáo](REPORT.md), [Word](DSA_Week3_ProgressReport_KMP.docx), [portal](../../../WEEK3_PORTAL_SUBMISSION.txt), [reflection](REFLECTION.md) và [khai báo AI](../../../WEEK3_AI_DECLARATION.txt) đã được chuẩn bị. Giờ làm và kết quả oral defense còn chờ. Các trạng thái ở phần lịch sử bên dưới phản ánh ngày 20/12.

## Nguồn và phạm vi

Đối chiếu trực tiếp PDF rubric 12 trang, mục 3.1–3.3 và Appendix A/B. PDF nằm ngoài repository và không được đưa lên GitHub. [Checklist](../../RUBRIC_CHECKLIST.md) ghi nguyên văn tên tiêu chí A, mô tả mức Excellent và các red flags R. Nhãn R trong baseline audit là nhãn yêu cầu nội bộ, không phải red flags của PDF. Báo cáo Phase 4 dùng nhãn nội bộ; dùng checklist mới khi đối chiếu rubric.

## Phản hồi giảng viên

| Giai đoạn | Nguồn và mức xác minh | Đối chiếu |
|---|---|---|
| Week 1 | Sinh viên báo Week 1 được duyệt 11/12 và được gửi baseline ngày 10/12. Chưa có email/portal gốc trong workspace. | Giữ 39 commit, attribution và source baseline; có ảnh trace và test tái hiện. |
| Week 2 | Các yêu cầu được ghi trong AI log và kế hoạch: core, collision, benchmark ba thuật toán, 93 cells, ghi giờ thực tế, commit theo tuần. Chưa xác minh được thư gốc. | Có core, 20.000 differential, 10.000 LPS, 93 cells; giờ và xác nhận cá nhân còn chờ. |
| Week 3 | Chỉ đạo do sinh viên cung cấp: alphabet 320, 600 case research, tối ưu có Before/After, diff và kiểm tra. Chưa có phản hồi gốc xác nhận duyệt Week 3. | Có kernel 16 bit, dữ liệu 600 case, 622 cặp tối ưu, diff và audit. Codex triển khai After theo yêu cầu được ghi trong AI log. |
| Quy định cá nhân | Theo bản ghi yêu cầu đã cung cấp: ghi giờ thực tế, tự teach-back và khai báo AI. | Giờ, reflection, trình bày độc lập và xác nhận tự làm còn chờ. Không dùng runtime làm giờ sinh viên. |

Tìm kiếm Gmail theo KMP và tên giảng viên không trả kết quả; không thể xác nhận toàn bộ lời nhận xét gốc. Khi có bản gốc, em cần đối chiếu thêm. Không suy ra duyệt hoặc nộp đúng hạn từ thời gian commit.

## Lịch công việc và evidence

| Ngày UTC | Công việc có bằng chứng |
|---|---|
| 17/12 | Kernel symbol, test; protocol, generator, runner và 600 case. [Phase 1](PHASE1.md), [Phase 2](PHASE2.md). |
| 18/12 | Chuẩn bị harness, triển khai After, đo 622 cặp và phân tích. [Phase 3](PHASE3.md). |
| 19/12 | Audit CSV, sửa oracle và offset, chạy regression, chuẩn bị guide. [Phase 4](PHASE4_AUDIT.md). |
| 20/12 | Đọc rubric gốc, sửa mapping và thuật ngữ, kiểm tra worked examples, soạn bản nháp. Giờ sinh viên chưa được cung cấp. |

[Timeline](WEEK3_EVIDENCE_INDEX.md) ghi SHA và UTC của các commit trước lần chốt. Commit timestamp là thời điểm Git ghi nhận, không đo giờ làm.

## Sửa cách diễn đạt

- Generator chèn 100 bản pattern vào **mỗi** input của 600 case. Match tự nhiên và overlap được oracle đếm riêng; dữ liệu đã lưu cho 100 match/case. Không có nghĩa chỉ 100 case chứa match.
- Speedup = median Before / median After. Median speedup 1,0623 không có nghĩa runtime giảm 6,23%. Với một tỷ số s, mức giảm tương ứng là 100 × (1 − 1/s)%; median tỷ số không phải tỷ lệ giảm tổng runtime.
- Bộ đếm đo biểu thức so sánh symbol ở mức source, không đo lệnh CPU. Chưa có hardware profiler.
- Claim của paper là 3/600; dự án đo 97/600 theo median. Đây là reproduction có điều chỉnh protocol, không phải exact replication.
- ASan/UBSan chưa chạy được do thiếu runtime. Không thay đổi CSV lịch sử.
- Sửa link rubric về `docs/RUBRIC_CHECKLIST.md`; evidence index phân biệt timeline trước Phase 4 và phần bổ sung.

## Phần cần em xác nhận

Ghi giờ theo ngày thực tế, tự trace và giải thích code, viết reflection bằng lời mình, kiểm tra khai báo AI và đối chiếu template/deadline chính thức. Bản nháp không xác nhận các việc này đã xảy ra. Chưa tạo Word chính thức, portal hoặc triển khai Week 4.
