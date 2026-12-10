# Hướng dẫn làm việc trong repository

- Tài liệu giải thích viết bằng tiếng Việt tự nhiên; tên hàm, biến và commit message viết bằng tiếng Anh.
- Giữ phạm vi phù hợp với sinh viên DSA và kế thừa ngôn ngữ, cấu trúc, công cụ của baseline sau khi đã xác minh; C++17 hiện chỉ là đề xuất tài liệu, chưa phải sự thật về source.
- Giảng viên đã chỉ đạo tiếp tục từ bài của hai sinh viên vòng trước theo email ngày 10/12/2026 do sinh viên cung cấp. Chỉ dùng đúng repo có thể xác minh bằng topic và thành viên; giữ attribution, author, timestamp và lịch sử gốc. Không push vào repo nguồn, không force-push, không đổi visibility.
- Nếu không tìm được repo đúng hoặc không có quyền truy cập, dừng nhập baseline, ghi blocker ở `docs/BASELINE_AUDIT.md` và không thay bằng repo tương tự.
- Chưa triển khai tính năng mới trong Tuần 1. Chỉ bắt đầu sau khi hoàn thành audit source/tests/build của baseline và sang đúng phạm vi tuần kế tiếp.
- Không ghi số liệu kiểm thử, benchmark, trace viết tay, kết quả đọc bài báo hoặc xác minh của sinh viên nếu chưa có bằng chứng thật.
- Sau khi biết quy ước và API baseline, thuật toán tìm kiếm phải trả mọi vị trí theo thứ tự tăng dần và bao gồm match chồng lấn; không mặc định đó là byte offset trước khi kiểm tra source/đề bài.
- Khi báo cáo kết quả, ghi lại cách chạy, seed, công cụ, dữ liệu và giới hạn quan sát được.
- Không commit thông tin đăng nhập, token hay tài liệu môn học riêng tư.
