# AI Usage Log

Log này bắt đầu từ phiên làm việc ngày 10/12/2026 (Asia/Jakarta). Các việc được AI kiểm tra không được tính là sinh viên đã đọc, hiểu hay xác minh.

## 2026-12-10 - Lập hồ sơ Tuần 1

- **Công cụ:** Codex desktop với terminal workspace; GitHub connected tools để xác nhận tài khoản/metadata repo; web search để kiểm chứng trích dẫn.
- **Model/version:** Codex chạy trên GPT-6; runtime không hiển thị phiên bản triển khai chi tiết hơn.
- **Prompt thực tế:** Sinh viên gửi toàn bộ brief Final Project qua tệp đính kèm “Pasted text.txt”, trong đó yêu cầu: “Start executing now. Do not merely provide a plan. Complete all authorized Week 1 work, validate it, commit and push when possible.” Brief yêu cầu làm độc lập, không dùng baseline của nhóm khác, soạn báo cáo tiếng Việt và ghi chính xác phần nào chưa hoàn tất.
- **Tóm tắt đầu ra AI:** Kiểm tra workspace và tài liệu rubric; lập yêu cầu, thiết kế KMP/Naive/Rabin-Karp, test plan, benchmark protocol, syllabus mapping, roadmap, worksheet trống, trace tham khảo, checklist rubric, báo cáo portal dạng nháp và bản ghi AI.
- **Cách xác minh và kết quả:** AI đọc trực quan đủ 12 trang D:\School\DSA\rubric.pdf; xác nhận bằng GitHub connected tools rằng tài khoản kết nối là TuanKhaUTE; kiểm tra metadata repo mục tiêu trả 404; tra trang nhà xuất bản SIAM và Springer cho hai nguồn dự kiến. Chưa có sinh viên xác minh, compiler, test, benchmark, corpus hay trace viết tay.
- **Thay đổi thực tế:** Tạo README.md, AGENTS.md, .gitignore, AI_USAGE_LOG.md và các tài liệu PROJECT_REQUIREMENTS, PROJECT_PLAN, ALGORITHM_DESIGN, TEST_PLAN, BENCHMARK_PLAN, SYLLABUS_MAPPING, RUBRIC_CHECKLIST, DECISIONS, REPORT, TRACE_WORKSHEET và TRACE_REFERENCE. Khởi tạo Git nhánh main. Lần stage đầu bị sandbox chặn ở .git/index; sau đó thao tác Git được chạy với quyền nâng cao và các nhóm tài liệu được commit cục bộ. Tại thời điểm ghi mục này, remote chưa được tạo/push; xem phần cập nhật sau.
- **Lỗi/yếu điểm AI thật:** Lần đầu gọi update_running_summary dùng khóa summary sai schema; công cụ từ chối. AI gọi lại với labels đúng và nhận thành công. Không có file nào bị thay đổi bởi lần gọi thất bại.
- **Người xác minh:** AI đã kiểm tra nguồn/rubric, 16 liên kết Markdown nội bộ, dấu cách cuối dòng và các diff trước commit. Sinh viên chưa kiểm tra, sửa hoặc xác nhận nội dung.
- **Giới hạn:** Văn phong, API, quy ước mẫu rỗng và protocol benchmark hiện là bản đề xuất AI; cần sinh viên tự diễn đạt lại và giảng viên xác nhận các giả định liên quan. Tóm tắt này không thay cho việc đọc hai bài nghiên cứu của sinh viên.

## 2026-12-10 - Tạo repository private và push

- **Ủy quyền:** Sau khi phần local hoàn tất, sinh viên xác nhận tạo repo private `TuanKhaUTE/dsa-kmp-string-matching`, để repository trống, giữ nguyên commit local, cấu hình remote, push `main` và xác minh remote HEAD.
- **Đăng nhập:** GitHub connected tool đã xác nhận owner là `TuanKhaUTE`. Trình duyệt Chrome ban đầu chưa đăng nhập GitHub; sinh viên tự hoàn tất đăng nhập trong tab được chuyển quyền điều khiển. AI không nhập hoặc xem mật khẩu/mã xác thực.
- **Thay đổi từ xa:** Tạo repo private rỗng, không thêm README, `.gitignore` hay license. Thêm `origin` là `https://github.com/TuanKhaUTE/dsa-kmp-string-matching.git` và push cả 7 commit local hiện có, không force-push.
- **Xác minh:** Trang GitHub ban đầu hiển thị Quick setup của repo rỗng và sau khi push có biểu tượng khóa; metadata GitHub báo `visibility=private`, `default_branch=main`. `git ls-remote --symref origin HEAD refs/heads/main` xác nhận HEAD trỏ `refs/heads/main`, và SHA `0a1e750b00983c6d0a0d27958d8b3a1641536d7f` khớp local HEAD ngay trước lần đồng bộ tài liệu. Local và tracking branch đều có 7 commit lúc đó; working tree sạch ngay sau lần push đầu.
- **Cập nhật hồ sơ sau push:** README, PROJECT_PLAN, PROJECT_REQUIREMENTS, RUBRIC_CHECKLIST, DECISIONS, report và AI log được đồng bộ để ghi repository/remote đã tồn tại. Bản sync được push thành commit kế tiếp trên `main`, rồi remote HEAD được kiểm tra lại.
- **Giới hạn còn lại:** Chưa mời giảng viên vì chưa có GitHub username; không có mã nguồn, test, benchmark, corpus hay trace viết tay.

## Mẫu ghi cho các phiên sau

Thêm một mục mới cho từng tương tác đáng kể: ngày thực tế; công cụ/model nếu runtime cho biết; prompt thật hoặc đường dẫn nguồn prompt; tóm tắt đầu ra; cách/ai xác minh và kết quả; các sửa đổi thực tế; lỗi hoặc giới hạn thật. Không chép prompt vào trường tóm tắt đầu ra và không gán việc xác minh của AI cho sinh viên.
