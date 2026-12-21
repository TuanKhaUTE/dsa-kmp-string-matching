# Week 3 — KMP String Matching

**Bản nháp lịch sử.** Báo cáo chính thức nằm tại [REPORT.md](REPORT.md) và [Word](DSA_Week3_ProgressReport_KMP.docx). Sinh viên đã xác nhận hoàn thành tự học, reflection và teach-back.

## 1. Mục tiêu

Tuần này em mở rộng tìm kiếm từ byte sang symbol để thử alphabet 320, đối chiếu một kết quả thực nghiệm của Amir và cộng sự, rồi đánh giá một cách giảm so sánh lặp trong KMP. Em giữ baseline của nhóm trước và dữ liệu Week 1–2 để có thể xem lại từng thay đổi. Phần triển khai và chạy kiểm tra có Codex hỗ trợ; nguồn gốc và cách kiểm tra được ghi ở AI Usage Log.

## 2. Tiến độ

Timeline đầy đủ 27 commit đến 20/12 và giờ chưa xác nhận: [work log](WEEK3_WORK_LOG.md). Các diff quan trọng và cách kiểm tra: [giải thích Git diff](GIT_DIFF_EXPLANATION.md). Công việc ngày 21/12 là hoàn thiện bản nháp, chưa có giờ cá nhân xác nhận.

| Ngày UTC | Công việc và kết quả | Evidence |
|---|---|---|
| 17/12 | Bổ sung API symbol `uint16_t`, test biên và differential; chạy 600 input research. | [Phase 1](PHASE1.md), [Phase 2](PHASE2.md) |
| 18/12 | Chuẩn bị harness, triển khai After và đo 622 cặp. | [Phase 3](PHASE3.md) |
| 19/12 | Tính lại thống kê, sửa oracle và kiểm tra offset; chạy regression. | [Audit](PHASE4_AUDIT.md) |
| 20/12 | Đọc lại rubric, sửa mapping, làm rõ cách đếm và kiểm tra ví dụ. | [Finalization](FINALIZATION.md) |

Giờ làm thực tế theo ngày: **em sẽ điền sau khi xác nhận**. Timestamp commit không phải giờ làm.

## 3. Thiết kế và tính đúng

API byte của baseline giữ nguyên. API mới lưu mỗi symbol bằng `uint16_t`, biểu diễn trực tiếp 0–319 và trả vị trí symbol kiểu `size_t`. Pattern rỗng hoặc dài hơn text trả danh sách rỗng; các vị trí tăng dần và có thể chồng lấn. [Source](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/99905e268d5121ca925769b4eaf40caa17c0741e/src/symbol_search.cpp).

LPS lưu độ dài prefix proper dài nhất cũng là suffix của từng prefix. Khi quét, `matched` là độ dài prefix đang bằng suffix của text đã đọc. Nếu lệch, dùng `lps[matched-1]` để thử prefix ngắn hơn với cùng symbol. Chỉ ghi kết quả khi đủ pattern; sau đó giữ border theo LPS để tìm overlap.

Before có thể so sánh cùng cặp ở điều kiện while và if. After thử một cặp một lần, rồi tăng matched hoặc lùi theo LPS. Mỗi lần lùi làm matched giảm, mỗi lần tăng gắn với một symbol text. Vì vậy số lần lùi không vượt n, số phép so sánh search của After không quá 2n. Dựng LPS O(m), quét O(n), ghi output O(occ): tổng O(n+m+occ), bộ nhớ phụ O(m), output O(occ). [Diff After](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/49ecd083f35bd6e2b533ee4a9551b513435d4695).

Naive thử từng cửa sổ, tệ nhất O((n-m+1)m) khi 0 < m ≤ n. Rabin–Karp cập nhật hash cửa sổ và kiểm tra symbol khi hash trùng. Với c false collisions, cận gồm O(n+m+m·occ+m·c). Collision không tạo match sai vì có bước xác minh.

## 4. Research reproduction

Em đối chiếu bài [Amir et al. (2024)](https://doi.org/10.1007/s42979-024-02679-7). Text dài 1.000.000 symbol, pattern dài 32, 64, 128, 256, 512, 1024; alphabet 2, 4, 6, 8, 10, 20, 40, 80, 160, 320. Mỗi tổ hợp có 10 input, tổng 600. Mỗi input được chèn 100 bản pattern. Oracle đếm đúng 100 match trên từng input đã lưu; dữ liệu khác có thể có match tự nhiên.

KMP, Naive và Rabin–Karp chạy trên cùng input, 9 lượt đo mỗi thuật toán. Có 16.200 dòng raw và 1.800 dòng median. Theo median, KMP nhanh hơn Naive 97/600; bài báo nêu 3/600. Theo mean 9 lượt là 103/600; theo mean của 10 input là 5/60 tổ hợp, khác đơn vị với 600 input. Đây là tái lập có điều chỉnh: generator, biểu diễn, máy và cách đo khác nhau. Chưa thể quy chênh lệch cho một nguyên nhân. [Protocol](RESEARCH_PROTOCOL.md) · [Phân tích](RESEARCH_ANALYSIS.md).

## 5. Thí nghiệm Before/After

Ngoài 600 input research có 22 ca random, adversarial, repeated, dense và edge. Hai bản dùng cùng input, 9 lượt mỗi bản, xoay thứ tự; timer gồm dựng LPS và tạo output. Bộ đếm chạy ngoài timer. Tổng cộng có 11.196 dòng raw. Speedup bằng median Before chia median After.

| Nhóm | Nhanh | Gần bằng | Chậm | Median speedup |
|---|---:|---:|---:|---:|
| Research | 470 | 75 | 55 | 1,063 |
| Random | 2 | 2 | 0 | 1,012 |
| Adversarial | 1 | 2 | 1 | 1,000 |
| Repeated | 4 | 0 | 0 | 1,143 |
| Dense | 0 | 2 | 2 | 0,972 |
| Edge | 4 | 1 | 1 | 1,172 |
| Tổng | 481 | 82 | 59 | 1,062 |

Ngưỡng nhanh/chậm là thay đổi thời gian trên 2%. Speedup 1,062 là tỷ số, không phải giảm runtime 6,2%. So sánh symbol ở mức source giảm từ 723.690.478 xuống 669.037.259, khoảng 7,552%; fallback của cả hai là 67.689.247. Đây không phải số lệnh CPU. Ca 399 nhanh hơn khoảng 1,401 lần; ca 561 có tỷ số 0,731. Compiler, nhánh và cache có thể ảnh hưởng nhưng chưa có profiler để xác định nguyên nhân từng ca. [Bảng và biểu đồ](PHASE3.md).

![Speedup theo alphabet](../../evidence/week-3/optimization-analysis/speedup.svg)

Biểu đồ cho thấy alphabet 2 có median 0,972, trong khi alphabet 20 đạt 1,110. Hai nhóm có cùng 60 case. Em cần xem đây là kết quả của lượt đo này; ngưỡng 2% dùng để mô tả, chưa phải kiểm định thống kê.

## 6. Kiểm thử và lỗi phát hiện

Baseline 17/17 và validation 5/5 PASS; Week 2 core 26/26, gồm 20.000 differential và 10.000 LPS properties. Week 3 có 20.000 differential symbol, 10.000 LPS properties và 20.000 differential After. Có test overlap, alphabet cao, collision và input rỗng. Audit kiểm tra lại 715 fingerprints và thống kê CSV. [Log](../../evidence/week-3/phase4-audit-final-2026-12-19.txt).

Trong audit, oracle research xử lý sai pattern rỗng nên được thêm guard và test. API byte dùng int nên offset vượt INT_MAX cần kiểm tra trước khi ép kiểu; helper ném overflow_error và được test tại biên. Chưa thử text nhiều GiB. ASan/UBSan chưa chạy được vì thiếu runtime. [Diff sửa lỗi](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/7e71d77f782aa83a3f25609c26595479e29bf757).

## 7. Liên hệ DSA và giới hạn

### Ví dụ kiểm tra

Với pattern `ababaca`, LPS là `[0,0,1,2,3,0,1]`. Trong text `abababxababaca`, tại index 5, matched lùi 5 → 3 rồi khớp b; tại index 6 lùi 4 → 2 → 0. Kết quả là `[7]`. Mô phỏng source đếm Before 28 và After 17 phép so sánh search, chưa tính LPS. Với `aaaaa/aaa`, reset theo LPS giữ các match `[0,1,2]`. [Ví dụ và cách kiểm tra](TEACHBACK_GUIDE.md).

Project 17 trong Appendix A yêu cầu String algorithms: prefix function, O(n+m), naive worst case. LPS lưu thông tin để tránh quay lại text; Naive cho thấy chi phí khi prefix dài lặp lại. Rolling hash dùng cập nhật cửa sổ và xác minh collision. Kết quả đo cho thấy cận tốt không bảo đảm nhanh hơn trên mọi input. Kết quả phụ thuộc máy, compiler và phân phối dữ liệu; chưa có hardware profiling.

## 8. Reflection — bản nháp chờ em xác nhận

Em thấy bất ngờ khi Naive nhanh hơn KMP ở 503/600 input. Với nhiều symbol khác nhau, Naive có thể gặp mismatch sớm. KMP vẫn có lợi thế ở trường hợp prefix lặp, nhưng thời gian còn gồm dựng LPS và điều khiển nhánh. Em cần giải thích sự khác nhau giữa 97/600 của dự án và 3/600 của bài báo theo đúng cách đo.

Em thấy việc giảm 7,552% so sánh nguồn vẫn có thể đi cùng 59 ca chậm hơn. Compiler có thể đã bỏ so sánh lặp trong Before; chưa có profiler để xác định nguyên nhân. Hai lỗi oracle rỗng và offset nhắc em kiểm tra contract và giới hạn kiểu dữ liệu. Em cần đọc và chỉnh đoạn này theo trải nghiệm thật trước khi xác nhận.

## 9. Kế hoạch Week 4

Em sẽ rà lại mapping, hoàn thiện báo cáo và giới hạn, kiểm tra AI log, tự làm teach-back và chuẩn bị câu hỏi defense. Em sẽ ghi reflection và giờ thực tế sau khi xác nhận. Nếu có thêm thời gian, em muốn đo trên môi trường khác và chạy sanitizer khi runtime phù hợp.

## 10. Teach-back cá nhân

**Chờ em tự thực hiện và xác nhận.** [Guide](TEACHBACK_GUIDE.md) có ví dụ tham khảo do công cụ kiểm tra. Em cần tự vẽ trace, giải thích fallback và trả lời câu hỏi bằng lời của mình. Reflection và khai báo AI ở các bản nháp riêng.

Reflection cần em đọc và chỉnh theo trải nghiệm thật: [bản nháp](REFLECTION_DRAFT.md). Khai báo riêng: [AI declaration](AI_DECLARATION_DRAFT.md). Evidence tổng hợp: [index](WEEK3_EVIDENCE_INDEX.md).

## 11. Evidence cố định

- [Kernel Before](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/99905e268d5121ca925769b4eaf40caa17c0741e/src/symbol_search.cpp) và [After](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/99905e268d5121ca925769b4eaf40caa17c0741e/src/student_kmp.cpp).
- [Research raw và metadata](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/tree/99905e268d5121ca925769b4eaf40caa17c0741e/docs/evidence/week-3/research-full).
- [Optimization raw và metadata](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/tree/99905e268d5121ca925769b4eaf40caa17c0741e/docs/evidence/week-3/optimization-full) và [biểu đồ](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/99905e268d5121ca925769b4eaf40caa17c0741e/docs/evidence/week-3/optimization-analysis/speedup.svg).
- [Audit](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/99905e268d5121ca925769b4eaf40caa17c0741e/docs/reports/week-3/PHASE4_AUDIT.md) và [rubric mapping](../../RUBRIC_CHECKLIST.md).
