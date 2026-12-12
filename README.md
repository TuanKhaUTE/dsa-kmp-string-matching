# DSA Final Project: KMP String Matching

**Sinh viên:** Trần Tuấn Kha (23110028)<br>
**Giảng viên:** Huỳnh Xuân Phụng<br>
**Ngày cập nhật:** 12/12/2026
**Tiến độ:** Week 1 được GVHD duyệt theo phản hồi sinh viên cung cấp; Week 2 Phase 1 core code/tests hoàn thành trong phiên, student time và teach-back còn chờ xác nhận.

Theo chỉ đạo của giảng viên được em cung cấp, project kế thừa bài của hai sinh viên vòng trước. Baseline đã xác minh là [tobyasteria/KMP-String-Matching](https://github.com/tobyasteria/KMP-String-Matching), `main` tại `faea3a8c09ba217b797a2b40d97567538329c371`, 39 commit reachable, C++17. Snapshot nằm trong [`baseline/`](baseline/). Merge commit tích hợp giữ baseline SHA làm parent thứ hai; source gốc không bị sửa hoặc push.

## Trạng thái Week 1

Phần cá nhân hiện gồm hồ sơ, audit source kế thừa và hai ảnh trace thật do em cung cấp. Ảnh ghi `P = abacab`, `pi = [0,0,1,0,1,2]`, `T = abacababcabacab`, matches `[0,9]`; ví dụ overlap `aaaaa` / `aaa` cho `[0,1,2]`. Em làm trace theo hướng dẫn ChatGPT; ChatGPT đã review. Đây chưa phải xác nhận độc lập, oral defense hay independent teach-back.

Baseline được build bằng G++ 16.2.0 (C++17): original tests **17/17 PASS**, benchmark-validation **5/5 PASS**, và một verifier tạm đối chiếu cả hai ví dụ trace với KMP/Naive trả đúng. Raw output ở [baseline validation evidence](docs/evidence/week-1/baseline-validation-2026-12-10.txt). Không chạy timing benchmark và không ghi đè CSV lịch sử.

Baseline có `buildLPS`, `KMPSearch`, `NaiveSearch`; dùng `std::string` và `std::vector<int>`, chỉ số byte 0-based, có overlap; pattern rỗng trả vector rỗng. Không có Rabin-Karp. Source/history 39 commit được giữ riêng trong `baseline/`, không gán thành code của Kha.

Repository cá nhân [TuanKhaUTE/dsa-kmp-string-matching](https://github.com/TuanKhaUTE/dsa-kmp-string-matching) hiện **public**. GitHub REST API read-only xác nhận visibility và default branch `main` ngày 12/12/2026; `git fetch origin main` xác nhận remote trước Phase 1 bằng local tại `0b077ae7d95e2980b997846d1aac091a3756fd85`. Phản hồi GVHD ngày 11/12 do sinh viên cung cấp xác nhận commit evidence hợp lệ. Privacy review ngày 10/12 ghi lại trạng thái cũ khi repo còn private và được giữ làm lịch sử, không phải trạng thái hiện tại. Không push vào source repo, không rewrite history.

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
- [Week 2 baseline pre-change output](docs/evidence/week-2/pre-change-validation-2026-12-12.txt)
- [Week 2 core validation output](docs/evidence/week-2/core-validation-2026-12-12.txt)
- [Week 2 work log](docs/reports/week-2/WORK_LOG.md)
- [Week 2 complexity analysis](docs/reports/week-2/COMPLEXITY_ANALYSIS.md)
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

`baseline/results/` chứa dữ liệu lịch sử của nhóm trước; Phase 1 không ghi đè các tệp đó. Core implementation và correctness tests Phase 1 đã chạy; timing benchmark/research reproduction chưa chạy.

## Week 2 Phase 1 development

Code mới nằm ngoài snapshot ở `include/`, `src/`, `tests/` và `tools/`. KMP/Naive tiếp tục được link trực tiếp từ `baseline/src/`.

Windows PowerShell, từ repository root:

```powershell
.\tools\week2\build.ps1
```

Nếu `g++` chưa nằm trong `PATH`, truyền compiler rõ ràng:

```powershell
.\tools\week2\build.ps1 -Compiler 'C:\path\to\g++.exe'
```

Script build riêng original baseline tests, benchmark-validation (không đo thời gian) và Week 2 core suite. Kết quả thực tế và giới hạn được lưu trong thư mục evidence Week 2. Timing benchmark 93 cells, research reproduction và DNA corpus chưa chạy trong Phase 1.
