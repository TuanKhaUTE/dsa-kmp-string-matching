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

## 2026-12-10 - Review ChatGPT, sửa phân tích và chuẩn bị báo cáo

- **Tương tác review trước đó:** Sinh viên cho biết ChatGPT đã review trực tiếp 14 tệp Markdown, 8 commit và 16 internal links tại HEAD `d58be7adfa9aed03c0ee79843417f5d8925f16d8`. Đây là số liệu do sinh viên cung cấp; phiên này không tuyên bố đã tự lặp lại phép đếm đó trước khi sửa.
- **Model/version:** Review ChatGPT trước đó không được ghi tên model/version. Phiên sửa hiện tại dùng Codex trên GPT-6; runtime không cho biết build cụ thể hơn.
- **Prompt hiện tại:** Sinh viên yêu cầu sửa ba phát hiện review, cập nhật tài liệu liên quan, tạo báo cáo Word theo mẫu OOP nếu có, soạn nội dung portal và trường AI declaration, kiểm tra link/tài liệu/diff, rồi commit/push nếu PASS; không bắt đầu Week 2, không tạo trace viết tay giả, không đổi visibility repo.
- **Ba phát hiện và sửa đổi:** (1) Rabin-Karp được ghi lại thành O(n + m + m(occ + c)), với xác minh match thật O(m * occ), false hash collisions O(m * c), cùng giới hạn fixed-base hash modulo 2^64. (2) Pseudocode KMP được đổi để dùng cờ `matched`, chỉ thực hiện một so sánh cuối/so sánh thành công cho mỗi byte; chứng minh tính tối đa n mismatch-fallback + n so sánh còn lại = 2n. (3) Research suite dùng `std::vector<std::uint16_t>` với mã symbol 0..319; core `string_view` vẫn chỉ có tối đa 256 giá trị byte. Nếu chưa triển khai kernel symbol-level, kết quả phải được ghi là tái lập một phần, không ghi là đủ 600 tests.
- **Kiểm chứng AI:** Đọc lại pseudocode, đối chiếu số đếm với từng nhánh, cập nhật các tài liệu phân tích/benchmark/test/report/syllabus/checklist/quyết định. Tra Springer và SIAM; nguồn publisher xác nhận alphabet sizes đến 320/600 tests và paper KMP ghi giới hạn 2n comparisons. Kiểm tra trực tiếp mẫu Word OOP trong Microsoft Word; mẫu có 6 trang. Trích riêng vùng emblem và nhãn HCM-UTE từ ảnh bìa trong tài liệu mẫu, không sao chép nội dung OOP. Bộ kiểm tra hiện tại quét 19 internal Markdown links, không thấy path hoặc heading anchor hỏng. Các chi tiết về lượt ChatGPT cũ ngoài review 14 file/8 commit/16 link không được cung cấp nên không suy đoán thêm.
- **Human verification:** Chưa có xác minh độc lập của sinh viên hoặc giảng viên đối với công thức độ phức tạp, benchmark plan, nguồn, báo cáo hay AI log. Lượt ChatGPT review và lượt Codex sửa đều là AI review, không phải human verification.
- **Báo cáo Word:** Tạo `DSA_Week1_ProgressReport_KMP.docx` với bìa HCM-UTE, logo crop từ mẫu, 9 bảng và nội dung portal liên kết riêng. Kiểm tra XML xác nhận cả 199 run văn bản đều đặt Times New Roman, màu `000000`; tài liệu có 2 section, một trang bìa A4 và 6 trang nội dung Letter. `style_lint.py` chạy xong với exit code 0; heuristic báo heading-like cover/table labels được lưu theo Normal kèm định dạng trực tiếp. `render_docx.py` không xuất được PDF/PNG vì máy không có `soffice.exe`/LibreOffice; thay vào đó đã xem trực tiếp toàn bộ 7 trang trong Microsoft Word Print Layout ở 60%, không thấy nội dung bị cắt hoặc bảng vỡ. Không tạo ảnh trace giả.
- **Trạng thái thực nghiệm:** Không triển khai thuật toán, không chạy unit/property tests, không chạy benchmark và không bắt đầu Week 2 trong phiên này.

## Mẫu ghi cho các phiên sau

Thêm một mục mới cho từng tương tác đáng kể: ngày thực tế; công cụ/model nếu runtime cho biết; prompt thật hoặc đường dẫn nguồn prompt; tóm tắt đầu ra; cách/ai xác minh và kết quả; các sửa đổi thực tế; lỗi hoặc giới hạn thật. Không chép prompt vào trường tóm tắt đầu ra và không gán việc xác minh của AI cho sinh viên.
