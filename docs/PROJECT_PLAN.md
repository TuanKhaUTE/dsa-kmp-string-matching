# Kế hoạch Final Project bốn tuần

**Sinh viên:** Trần Tuấn Kha (23110028)<br>
**Đề tài:** KMP String Matching<br>
**Ngày lập:** 10/12/2026<br>
**Giai đoạn hiện tại:** Tuần 1 - tìm hiểu và lập kế hoạch<br>
**Hạn Tuần 1 theo brief:** 11/12/2026

## Mục tiêu

Tiếp nhận source code của nhóm vòng trước theo chỉ đạo của giảng viên, kiểm tra baseline trước rồi chỉ bổ sung phần còn thiếu so với yêu cầu R1-R6. Ngôn ngữ, compiler, API và cấu trúc sẽ theo source đã xác minh; C++17 trong tài liệu hiện là giả định chưa được đối chiếu.

## Phạm vi và giới hạn

- Tuần 1 lập hồ sơ, tìm đúng repo, lưu bằng chứng tìm kiếm và lập audit. Chưa viết thuật toán hay tạo số liệu.
- Giảng viên đã chỉ đạo kế thừa; tuy vậy chưa tìm được repo đúng, nên chưa nhập mã, test, commit hay kết quả của nhóm trước.
- Chỉ bắt đầu phát triển sau khi xác minh topic/thành viên, clone riêng, đọc README/source/tests/history/build và chạy lại test gốc.
- Bản báo cáo được tạo với AI là tài liệu nháp. Sinh viên phải tự kiểm tra, sửa thành cách diễn đạt của mình và tự hoàn thành trace viết tay trước khi nộp.

## Tuần 1 - Tìm hiểu và lập kế hoạch

### Đã chuẩn bị trong workspace

- Xác định yêu cầu R1-R6 và tách từng yêu cầu thành bằng chứng cần nộp.
- AI đã đọc rubric PDF cục bộ và ghi lại yêu cầu trace bằng tay cùng các tiêu chí báo cáo cá nhân; sinh viên chưa xác nhận các ghi chú này.
- AI đề xuất API, quy ước chỉ số và chính sách cho mẫu rỗng; đây chưa phải quyết định đã được giảng viên/sinh viên duyệt.
- Chuẩn bị trace mẫu tham khảo và worksheet trống; chưa có ảnh/scan sinh viên tự làm.
- Lập kế hoạch correctness/property tests, benchmark, nguồn đọc và đối chiếu Project 17.
- Tạo nhật ký AI với công cụ, prompt, đầu ra, bước xác minh, thay đổi và giới hạn.
- Ghi nhận email chỉ đạo và tìm kiếm repository nguồn trong [baseline audit](BASELINE_AUDIT.md); nguồn chưa xác định nên chưa clone hoặc chạy test.

### Còn chờ

- Sinh viên viết trace bằng tay, chụp/scan và tự giải thích lại bằng lời của mình.
- Xác nhận Appendix A với syllabus chính thức; tìm WEEKLY_REPORT_TEMPLATE.md và chính sách liêm chính nếu có.
- Nhận URL hoặc quyền truy cập repo nguồn chính xác; audit và chạy test gốc trước khi nhập source/history.
- Repository private đã tạo dưới owner `TuanKhaUTE`; `origin/main` đã push và remote HEAD được xác minh khớp local. Cần biết username GitHub của giảng viên để cấp quyền xem.
- Chưa thể xác định compiler/build command của baseline vì chưa có source. Chưa chạy test của nhóm trước.

### Điều kiện kết thúc tuần

1. Sinh viên rà lại và viết lại báo cáo bằng lời của mình.
2. Trace viết tay có output khớp trace mẫu nhưng là công việc thật của sinh viên.
3. Rubric checklist và syllabus mapping đã được đối chiếu với tài liệu chính thức.
4. Repository link và commit permalink đã được điền sau khi xác minh repo/remote; kiểm tra lại sau mỗi lần push.
5. Báo cáo ghi rõ mọi việc chưa xong; không tự nhận đã nộp hay được giảng viên duyệt.

## Tuần 2 - Cài đặt phần lõi

- Cổng bắt đầu: chỉ mở khi tìm và xác minh repo đúng. Clone baseline vào thư mục riêng; đọc README, source, tests, lịch sử và build instructions; lưu SHA gốc.
- Chọn/cài compiler đúng với ngôn ngữ baseline và ghi phiên bản.
- Chạy toàn bộ test gốc, lưu lệnh/stdout/stderr và số pass/fail; lập ma trận chức năng R1-R6.
- Chỉ sau audit mới quyết định phần cần bổ sung; không viết lại tính năng baseline đã có.
- Thêm kiểm thử ví dụ cố định và oracle độc lập; mục tiêu 10.000 cặp ngẫu nhiên có seed cố định, ghi số case thực chạy và số sai khác thực tế.
- Viết bản nháp chứng minh correctness và lập luận thế năng cho KMP.
- Chạy trace bằng tay qua chương trình để kiểm tra đối chiếu, đồng thời lưu một ví dụ AI tạo đầu ra yếu/sai chỉ khi phát hiện thật và ghi cách tìm ra.
- Nộp báo cáo Tuần 2 với commit tăng dần, đầu ra test và phần teach-back do sinh viên tự giải thích.

## Tuần 3 - Hoàn thiện tính năng và thực nghiệm

- Chỉ bổ sung Rabin-Karp hash cuộn 64-bit và test va chạm nếu audit xác nhận baseline chưa có; nếu đã có, kiểm tra và mở rộng thay vì viết lại.
- Chỉ bổ sung property tests cho failure-link sau khi xác định hệ test hiện tại; ghi đúng số mẫu thực chạy.
- Sau khi giữ ổn định baseline tests, chạy benchmark random/adversarial, ít nhất 5 lần đo mỗi ô; lưu từng lần vào CSV và báo median.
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
| Chưa tìm thấy repository nguồn | Xin URL/quyền truy cập; không dùng repo khác; chặn việc import và test cho tới khi được xác minh. |
| Chưa tìm thấy hướng dẫn chính thức cho ngôn ngữ hoặc syllabus | Giữ giả định được đánh dấu; hỏi giảng viên trước khi chốt. |
| Compiler chưa được cài | Tuần 2 cài đúng công cụ, ghi phiên bản và command; không báo test trước đó. |
| Giảng viên chưa được cấp quyền vào repository private | Giữ trạng thái pending; xác nhận username GitHub của giảng viên trước khi mời. |
| Benchmark ngẫu nhiên không giống bài báo | Báo cả điều kiện khác nhau; chỉ gọi là tái lập gần đúng khi protocol không giống nguyên bản. |
| Hash collision hiếm trong test thường | Dùng test seam có fingerprint cố định để tạo va chạm có chủ ý; vẫn so sánh ký tự. |
| Báo cáo viết quá trau chuốt nhưng sinh viên chưa nắm | Sinh viên diễn đạt lại, trả lời probe không dùng AI và lưu lỗi/điểm yếu thật của AI. |
