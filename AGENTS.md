# Hướng dẫn làm việc trong repository

- Tài liệu giải thích viết bằng tiếng Việt tự nhiên; tên hàm, biến và commit message viết bằng tiếng Anh.
- Repository kế thừa đã xác minh: [tobyasteria/KMP-String-Matching](https://github.com/tobyasteria/KMP-String-Matching), `main` tại `faea3a8c09ba217b797a2b40d97567538329c371`, 39 commit reachable, C++17. Bản source được lưu trong `baseline/`; lịch sử và author gốc là parent thứ hai của merge commit `36299ed78615083eb04dc0d26c37bc7760e66ba0`. Phân biệt rõ source/commit của nhóm trước với tài liệu và công việc mới của Trần Tuấn Kha.
- Không push vào repo nguồn, không force-push, không rewrite lịch sử baseline hay lịch sử cá nhân. Không đổi visibility khi chưa hoàn tất kiểm tra dữ liệu và chưa có xác nhận phù hợp.
- API baseline ở `baseline/include/search.h`: `buildLPS`, `KMPSearch`, `NaiveSearch`; nhận `std::string`, trả `std::vector<int>`. Source dùng vị trí byte 0-based, kết quả tăng dần, có overlap; pattern rỗng và pattern dài hơn text trả vector rỗng. Giữ đúng quy ước này nếu không có chỉ đạo môn học mới.
- Tuần 1 chỉ hoàn tất audit và hồ sơ, chưa triển khai tính năng mới của Kha. Week 2 phải có phần core implementation và tests theo rubric, gồm Rabin-Karp nếu audit xác nhận thiếu, kiểm thử collision, random differential tests và prefix properties; không dời toàn bộ implementation sang Week 3.
- Không ghi số liệu test, benchmark, trace, đọc bài nghiên cứu hay xác minh của sinh viên khi chưa có bằng chứng thật. Phân biệt kết quả AI review với human verification.
- Khi báo cáo, ghi cách chạy, compiler/tool, dữ liệu, seed nếu có và giới hạn quan sát. Các test baseline đã chạy được ghi trong `docs/evidence/week-1/baseline-validation-2026-12-10.txt`; kết quả này không phải benchmark thời gian.
- Không commit credentials, thông tin liên lạc riêng tư không cần thiết hoặc tài liệu môn học hạn chế chia sẻ. Trước khi công khai repo, rà soát cả working tree và lịch sử Git; giữ attribution cần thiết của nhóm trước.
