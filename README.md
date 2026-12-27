# DSA Final Project: KMP String Matching

**Sinh viên:** Trần Tuấn Kha (23110028)<br>
**Giảng viên:** Huỳnh Xuân Phụng<br>
**Ngày cập nhật:** 19/12/2026
**Tiến độ:** Week 3 Phase 1–4 đã có kiểm toán kỹ thuật. Báo cáo nộp cuối tuần và xác nhận cá nhân còn chờ.

## Week 3 Phase 4

- [Kiểm toán kỹ thuật](docs/reports/week-3/PHASE4_AUDIT.md)
- [Timeline và chỉ mục evidence](docs/reports/week-3/WEEK3_EVIDENCE_INDEX.md)
- [Hướng dẫn teach-back](docs/reports/week-3/TEACHBACK_GUIDE.md)
- [Kết quả audit độc lập](docs/evidence/week-3/phase4-benchmark-audit-groups.json)

## Week 3 Phase 3

- [Báo cáo kỹ thuật Phase 3](docs/reports/week-3/PHASE3.md)
- [Dữ liệu Before/After](docs/evidence/week-3/optimization-full/)
- [Biểu đồ](docs/evidence/week-3/optimization-analysis/speedup.svg)
- [Regression log](docs/evidence/week-3/phase3-regression-2026-12-18.txt)
- [Hướng dẫn thiết kế ban đầu](docs/reports/week-3/OPTIMIZATION_GUIDE.md)

Chạy kiểm tra bằng `.\tools\week3\prepare_optimization.ps1 -StudentSource src/student_kmp.cpp -Regression` với G++ C++17 trong PATH. Thêm `-Run -OutputDirectory build/week3/optimization-rerun` để đo vào thư mục mới.

## Week 3 Phase 2

- [Protocol nghiên cứu](docs/reports/week-3/RESEARCH_PROTOCOL.md)
- [Kết quả và hướng dẫn tái lập](docs/reports/week-3/PHASE2.md)
- [Phân tích](docs/reports/week-3/RESEARCH_ANALYSIS.md)
- [Raw, summary, manifest, diagnostics và biểu đồ](docs/evidence/week-3/research-full/)
- [Regression log](docs/evidence/week-3/regression-2026-12-17.txt)

Đã chạy 600 case, 16.200 timing rows và 1.800 summary rows. KMP nhanh hơn Naive ở 97/600 case theo median. Kết quả khác claim 3/600 của bài báo trong điều kiện đo có điều chỉnh.

## Week 3 Phase 1

API riêng ở [symbol_search.h](include/symbol_search.h) tìm theo symbol `uint16_t`, hỗ trợ trực tiếp alphabet 0–319. KMP, Naive và Rabin–Karp trả vị trí symbol 0-based, giữ overlap. Pattern rỗng hoặc dài hơn text trả danh sách rỗng. API byte và baseline giữ nguyên.

```powershell
.\tools\week3\validate_phase1.ps1 -Compiler 'C:\path\to\g++.exe'
```

Xem [thiết kế và đối chiếu rubric](docs/reports/week-3/PHASE1.md) và [transcript kiểm thử](docs/evidence/week-3/phase1-validation-2026-12-17.txt). Kết quả nghiên cứu và tối ưu được lưu riêng ở Phase 2–3.

## Week 2 closeout

- [Portal submission text](WEEK2_PORTAL_SUBMISSION.txt)
- [AI declaration fields](WEEK2_AI_DECLARATION.txt)
- [Progress report](docs/reports/week-2/REPORT.md)
- [Word progress report](docs/reports/week-2/DSA_Week2_ProgressReport_KMP.docx)
- [Week 3 plan tại thời điểm closeout Week 2](docs/reports/week-2/WEEK3_PLAN.md)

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
- [Week 2 core tests](tests/week2_core_tests.cpp)
- [Benchmark generator](src/week2_benchmark.cpp)
- [Three-algorithm benchmark runner](tools/week2/benchmark_runner.cpp)
- [Benchmark generator tests](tests/week2_benchmark_tests.cpp)
- [Benchmark CSV output tests](tests/week2_benchmark_output_tests.cpp)
- [Phase 2 validation evidence](docs/evidence/week-2/phase2-validation-2026-12-13.txt)
- [Smoke raw timings](docs/evidence/week-2/benchmark-smoke/raw.csv)
- [Smoke summary medians](docs/evidence/week-2/benchmark-smoke/summary.csv)
- [Rabin-Karp smoke diagnostics](docs/evidence/week-2/benchmark-smoke/rabin_karp_diagnostics.csv)
- [Smoke run metadata](docs/evidence/week-2/benchmark-smoke/metadata.txt)
- [Full benchmark raw timings](docs/evidence/week-2/benchmark-full/raw.csv)
- [Full benchmark summary medians](docs/evidence/week-2/benchmark-full/summary.csv)
- [Full Rabin-Karp diagnostics](docs/evidence/week-2/benchmark-full/rabin_karp_diagnostics.csv)
- [Full input manifest and checksums](docs/evidence/week-2/benchmark-full/input_manifest.csv)
- [Full benchmark metadata](docs/evidence/week-2/benchmark-full/metadata.txt)
- [Phase 3 full regression output](docs/evidence/week-2/phase3-validation-2026-12-14.txt)
- [Benchmark analysis](docs/reports/week-2/BENCHMARK_ANALYSIS.md)
- [Benchmark analysis chart](docs/evidence/week-2/benchmark-full/benchmark_analysis.png)
- [Analysis generator](tools/week2/analyze_benchmark.py)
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

`baseline/results/` chứa dữ liệu lịch sử của nhóm trước; Phase 1–3 không ghi đè các tệp đó. Phase 2 smoke artifacts cũng được giữ nguyên; kết quả full run nằm riêng trong `docs/evidence/week-2/benchmark-full/`.

## Week 2 Phase 2 tests và benchmark harness

Code mới nằm ngoài snapshot ở `include/`, `src/`, `tests/` và `tools/`. KMP/Naive tiếp tục được link trực tiếp từ `baseline/src/`. Test suite báo số input thực tế đã chạy: 10.000 original differential cases, 10.000 match-rich differential cases và 10.000 LPS property patterns (seed được ghi trong output/evidence). Week 1 trace có assertion riêng cho prefix array và positions.

Windows PowerShell, từ repository root:

```powershell
.\tools\week2\build.ps1
```

Nếu `g++` chưa nằm trong `PATH`, truyền compiler rõ ràng:

```powershell
.\tools\week2\build.ps1 -Compiler 'C:\path\to\g++.exe'
```

Script build original baseline tests, baseline benchmark-validation, Week 2 core tests, benchmark generator/schema tests, benchmark runner, rồi smoke 5 cells và kiểm tra CSV. Để chạy lại smoke mà không ghi đè evidence lịch sử, dùng thư mục build tạm:

```powershell
.\tools\week2\build.ps1 -Compiler 'C:\path\to\g++.exe' -BenchmarkMode smoke -BenchmarkOutputDirectory 'build/week2/smoke-rerun'
```

Để chỉ chạy regression mà không benchmark timing, dùng `-BenchmarkMode none`. Harness hỗ trợ `-BenchmarkMode all`; Phase 3 đã chạy đủ 93 cells và lưu 2.511 raw timings, 279 summary medians, 93 Rabin–Karp diagnostics cùng input manifest. Tám negative CSV checks đều xác nhận validator từ chối dữ liệu sai. Research reproduction 600 cases chưa chạy; alphabet size 320 cần symbol-level `uint16_t` kernel riêng. Rubric mapping, log và số giờ em tự ghi được theo dõi riêng; thời gian tool không được tính là giờ sinh viên.


## Week 4 – Báo cáo cuối

[Báo cáo Markdown](docs/reports/week-4/REPORT.md) · [Word](docs/reports/week-4/DSA_Final_Report_Week4_KMP.docx) · [Portal](WEEK4_PORTAL_SUBMISSION.txt) · [Khai báo AI](WEEK4_AI_DECLARATION.txt) · [Work log](docs/reports/week-4/WORK_LOG.md)

[Build sạch và kiểm tra benchmark](docs/evidence/week-4/correctness-clean-20261227T073128Z.txt) đã PASS. Các lượt timing lịch sử được giữ nguyên. Giờ học và reflection cá nhân Week 4 chờ sinh viên xác nhận.