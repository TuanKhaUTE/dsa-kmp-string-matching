# DSA Final Project: KMP String Matching

**Sinh viên:** Trần Tuấn Kha (23110028)<br>
**Giảng viên:** Huỳnh Xuân Phụng<br>
**Ngày cập nhật:** 11/12/2026

Theo chỉ đạo của giảng viên được em cung cấp, project kế thừa bài của hai sinh viên vòng trước. Baseline đã xác minh là [tobyasteria/KMP-String-Matching](https://github.com/tobyasteria/KMP-String-Matching), `main` tại `faea3a8c09ba217b797a2b40d97567538329c371`, 39 commit reachable, C++17. Snapshot nằm trong [`baseline/`](baseline/). Merge commit tích hợp giữ baseline SHA làm parent thứ hai; source gốc không bị sửa hoặc push.

## Trạng thái Week 1

Phần cá nhân hiện gồm hồ sơ, audit source kế thừa và hai ảnh trace thật do em cung cấp. Ảnh ghi `P = abacab`, `pi = [0,0,1,0,1,2]`, `T = abacababcabacab`, matches `[0,9]`; ví dụ overlap `aaaaa` / `aaa` cho `[0,1,2]`. Em làm trace theo hướng dẫn ChatGPT; ChatGPT đã review. Đây chưa phải xác nhận độc lập, oral defense hay independent teach-back.

Baseline được build bằng G++ 16.2.0 (C++17): original tests **17/17 PASS**, benchmark-validation **5/5 PASS**, và một verifier tạm đối chiếu cả hai ví dụ trace với KMP/Naive trả đúng. Raw output ở [baseline validation evidence](docs/evidence/week-1/baseline-validation-2026-12-10.txt). Không chạy timing benchmark và không ghi đè CSV lịch sử.

Baseline có `buildLPS`, `KMPSearch`, `NaiveSearch`; dùng `std::string` và `std::vector<int>`, chỉ số byte 0-based, có overlap; pattern rỗng trả vector rỗng. Không có Rabin-Karp. Source/history 39 commit được giữ riêng trong `baseline/`, không gán thành code của Kha.

Repository cá nhân [TuanKhaUTE/dsa-kmp-string-matching](https://github.com/TuanKhaUTE/dsa-kmp-string-matching) hiện **private**. Rà soát đã phát hiện email cá nhân trong author metadata lịch sử và baseline nguồn không có tệp LICENSE; giữ nguyên history nên chưa thể loại metadata khỏi các commit. Chưa chuyển Public. Chi tiết phạm vi/kết quả: [privacy review](docs/evidence/week-1/privacy-review-2026-12-10.txt). Không push vào source repo và không rewrite history.

## Tài liệu Week 1

- [Kiểm toán baseline kế thừa](docs/BASELINE_AUDIT.md)
- [Yêu cầu dự án](docs/PROJECT_REQUIREMENTS.md)
- [Kế hoạch bốn tuần](docs/PROJECT_PLAN.md)
- [Thiết kế thuật toán](docs/ALGORITHM_DESIGN.md)
- [Kế hoạch kiểm thử](docs/TEST_PLAN.md)
- [Kế hoạch benchmark](docs/BENCHMARK_PLAN.md)
- [Đối chiếu syllabus](docs/SYLLABUS_MAPPING.md)
- [Checklist rubric](docs/RUBRIC_CHECKLIST.md)
- [Quyết định thiết kế](docs/DECISIONS.md)
- [Báo cáo đầy đủ để nhập portal](docs/reports/week-1/REPORT.md)
- [Bản TXT để copy vào portal](WEEK1_PORTAL_SUBMISSION.txt)
- [AI declaration theo từng trường portal](WEEK1_AI_DECLARATION.txt)
- [Báo cáo Word](DSA_Week1_ProgressReport_KMP.docx)
- [Validation output gốc](docs/evidence/week-1/baseline-validation-2026-12-10.txt)
- [Hand trace trang 1](docs/evidence/week-1/hand_trace_page_1.webp)
- [Hand trace trang 2](docs/evidence/week-1/hand_trace_page_2.webp)

## Build baseline

Các lệnh gốc chạy trong thư mục `baseline/`:

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -Iinclude tests/test_cases.cpp src/naive.cpp src/kmp.cpp -o tests.exe
.\tests.exe
g++ -std=c++17 -O2 -Wall -Wextra -Iinclude tests/benchmark_validation.cpp src/naive.cpp src/kmp.cpp -o validation.exe
.\validation.exe
```

`baseline/results/` chứa dữ liệu lịch sử của nhóm trước; lần audit này không ghi đè các tệp đó. Week 2 chưa bắt đầu. Theo kế hoạch, Week 2 sẽ có phần core implementation và tests, đặc biệt Rabin-Karp/collision validation nếu baseline chưa có, random differential tests và prefix properties.
