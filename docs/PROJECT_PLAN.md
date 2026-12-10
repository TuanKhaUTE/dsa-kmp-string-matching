# Kế hoạch Final Project bốn tuần

**Sinh viên:** Trần Tuấn Kha (23110028)<br>
**Đề tài:** KMP String Matching<br>
**Ngày lập:** 10/12/2026<br>
**Giai đoạn hiện tại:** Tuần 1 - tìm hiểu và lập kế hoạch<br>
**Hạn Tuần 1 theo brief:** 11/12/2026

## Mục tiêu

Hoàn thành một chương trình C++17 nhỏ, dễ giải thích, tìm tất cả lần xuất hiện của mẫu bằng KMP; dùng Naive Search làm đối chiếu độc lập và Rabin-Karp làm thuật toán so sánh. Mọi kết luận cuối kỳ phải gắn với mã, dữ liệu, log và cách đo có thể lặp lại.

## Phạm vi và giới hạn

- Tuần 1 chỉ lập hồ sơ dự án, thiết kế, worksheet trace trống, kế hoạch kiểm thử và benchmark. Chưa viết thuật toán hay tạo số liệu.
- Không dùng lại mã, test, commit hoặc số liệu của nhóm khác khi chưa có xác nhận của giảng viên.
- Dự kiến C++17 và thư viện chuẩn; cần kiểm tra lại với hướng dẫn chính thức.
- Bản báo cáo được tạo với AI là tài liệu nháp. Sinh viên phải tự kiểm tra, sửa thành cách diễn đạt của mình và tự hoàn thành trace viết tay trước khi nộp.

## Tuần 1 - Tìm hiểu và lập kế hoạch

### Đã chuẩn bị trong workspace

- Xác định yêu cầu R1-R6 và tách từng yêu cầu thành bằng chứng cần nộp.
- AI đã đọc rubric PDF cục bộ và ghi lại yêu cầu trace bằng tay cùng các tiêu chí báo cáo cá nhân; sinh viên chưa xác nhận các ghi chú này.
- AI đề xuất API, quy ước chỉ số và chính sách cho mẫu rỗng; đây chưa phải quyết định đã được giảng viên/sinh viên duyệt.
- Chuẩn bị trace mẫu tham khảo và worksheet trống; chưa có ảnh/scan sinh viên tự làm.
- Lập kế hoạch correctness/property tests, benchmark, nguồn đọc và đối chiếu Project 17.
- Tạo nhật ký AI với công cụ, prompt, đầu ra, bước xác minh, thay đổi và giới hạn.

### Còn chờ

- Sinh viên viết trace bằng tay, chụp/scan và tự giải thích lại bằng lời của mình.
- Xác nhận Appendix A với syllabus chính thức; tìm WEEKLY_REPORT_TEMPLATE.md và chính sách liêm chính nếu có.
- Giảng viên xác nhận baseline vòng trước có áp dụng hay không và cách cấp quyền xem repo.
- Repository private đã tạo dưới owner `TuanKhaUTE`; `origin/main` đã push và remote HEAD được xác minh khớp local. Cần biết username GitHub của giảng viên để cấp quyền xem.
- C++ compiler chưa có trong PATH nên chưa thể bắt đầu build.

### Điều kiện kết thúc tuần

1. Sinh viên rà lại và viết lại báo cáo bằng lời của mình.
2. Trace viết tay có output khớp trace mẫu nhưng là công việc thật của sinh viên.
3. Rubric checklist và syllabus mapping đã được đối chiếu với tài liệu chính thức.
4. Repository link và commit permalink đã được điền sau khi xác minh repo/remote; kiểm tra lại sau mỗi lần push.
5. Báo cáo ghi rõ mọi việc chưa xong; không tự nhận đã nộp hay được giảng viên duyệt.

## Tuần 2 - Cài đặt phần lõi

- Cài compiler C++17 phù hợp với máy và ghi phiên bản.
- Tạo API prefix function, KMP search và Naive Search; xử lý overlap, mẫu rỗng và chỉ số byte theo quyết định đã ghi.
- Thêm kiểm thử ví dụ cố định và oracle độc lập; mục tiêu 10.000 cặp ngẫu nhiên có seed cố định, ghi số case thực chạy và số sai khác thực tế.
- Viết bản nháp chứng minh correctness và lập luận thế năng cho KMP.
- Chạy trace bằng tay qua chương trình để kiểm tra đối chiếu, đồng thời lưu một ví dụ AI tạo đầu ra yếu/sai chỉ khi phát hiện thật và ghi cách tìm ra.
- Nộp báo cáo Tuần 2 với commit tăng dần, đầu ra test và phần teach-back do sinh viên tự giải thích.

## Tuần 3 - Hoàn thiện tính năng và thực nghiệm

- Thêm Rabin-Karp hash cuộn 64-bit, xác minh nội dung khi fingerprint trùng và kiểm thử buộc va chạm.
- Thêm property test cho failure-link trên 10.000 mẫu ngẫu nhiên tối đa 200 byte; báo số chạy thực tế.
- Chạy benchmark random/adversarial, ít nhất 5 lần đo mỗi ô; lưu từng lần vào CSV và báo median.
- Sinh chuỗi DNA tái lập được 1 MiB (hoặc corpus được phép dùng), tìm 5 mẫu có độ dài khác nhau và ghi wall-clock time.
- Đọc hai nguồn đã chọn, xác minh trích dẫn, thử tái lập claim “Naive nhanh hơn KMP trong phần lớn các test exact matching, KMP nhanh hơn chỉ 3/600 test” với sai khác protocol được ghi rõ.
- Thử một tối ưu nhỏ có thể giải thích, ví dụ đổi thứ tự đo hoặc giảm cấp phát; giữ hay bỏ dựa trên số liệu thật.

## Tuần 4 - Báo cáo và bảo vệ

- Rà lại toàn bộ yêu cầu, liên kết commit, đường dẫn dữ liệu, hướng dẫn build/run và CSV.
- Hoàn thiện phân tích worst-case, expected-time và giới hạn hash; giải thích khoảng cách giữa lý thuyết và số đo.
- Viết báo cáo cuối kỳ, nhật ký AI, reflection và giới hạn.
- Chuẩn bị 10 câu hỏi bảo vệ cùng câu trả lời do sinh viên tự viết; tập walkthrough mã, test và live modification.
- Lặp lại các lệnh chạy từ trạng thái repository sạch và ghi kết quả cuối cùng; không thay số đo cũ bằng số liệu chưa lưu.

## Rủi ro và cách xử lý

| Rủi ro | Cách xử lý |
|---|---|
| Không tìm thấy hướng dẫn chính thức cho ngôn ngữ hoặc syllabus | Giữ giả định được đánh dấu; hỏi giảng viên trước khi chốt. |
| Compiler chưa được cài | Tuần 2 cài đúng công cụ, ghi phiên bản và command; không báo test trước đó. |
| Giảng viên chưa được cấp quyền vào repository private | Giữ trạng thái pending; xác nhận username GitHub của giảng viên trước khi mời. |
| Benchmark ngẫu nhiên không giống bài báo | Báo cả điều kiện khác nhau; chỉ gọi là tái lập gần đúng khi protocol không giống nguyên bản. |
| Hash collision hiếm trong test thường | Dùng test seam có fingerprint cố định để tạo va chạm có chủ ý; vẫn so sánh ký tự. |
| Báo cáo viết quá trau chuốt nhưng sinh viên chưa nắm | Sinh viên diễn đạt lại, trả lời probe không dùng AI và lưu lỗi/điểm yếu thật của AI. |
