# Kế hoạch Final Project bốn tuần

**Sinh viên:** Trần Tuấn Kha (23110028)<br>
**Đề tài:** KMP String Matching<br>
**Ngày cập nhật:** 19/12/2026<br>
**Trạng thái:** Week 1 được duyệt theo phản hồi sinh viên cung cấp. Week 2 đã closeout kỹ thuật. Week 3 Phase 1–4 đã có kiểm toán kỹ thuật.

## Mục tiêu

Tiếp tục đúng baseline do giảng viên gửi, phân biệt source/history nhóm trước với phần mới của em, và hoàn thành yêu cầu rubric theo từng tuần. Baseline là `tobyasteria/KMP-String-Matching`, `main` tại `faea3a8c09ba217b797a2b40d97567538329c371`, 39 commit reachable, C++17. Snapshot nguyên trạng ở `baseline/`; audit chi tiết tại [BASELINE_AUDIT.md](BASELINE_AUDIT.md).

Theo phản hồi GVHD ngày 11/12/2026 do em cung cấp, Week 1 đã được duyệt. Nội dung và trạng thái repo trong hồ sơ Week 1 là bản ghi lịch sử tại thời điểm nộp; independent teach-back vẫn chưa được ghi nhận hoàn tất.

## Week 1 — tiếp nhận baseline và hồ sơ (đã nộp)

- Tiếp nhận source đúng, giữ 39 commit baseline qua merge ancestry và phân biệt attribution.
- Build/test baseline đã chạy 17/17 original tests, 5/5 benchmark-validation; hai input hand trace được so với KMP/Naive.
- Hand trace thật do em cung cấp, có ChatGPT hướng dẫn/review; không gán là independent teach-back.
- Hồ sơ Week 1 và ảnh gốc được giữ nguyên; xem [báo cáo đã nộp](reports/week-1/REPORT.md).

## Week 2 — Phase 1: core implementation và correctness (đã hoàn tất)

Rubric 12 trang yêu cầu core algorithm chạy được, unit tests tái hiện Week 1 trace, complexity derivation draft, test output, AI reflection về một điểm AI output sai/thiếu có thật và phần teach-back cá nhân. Phase 1 đã triển khai core Rabin-Karp và test nền.

Phạm vi đã thực hiện trong phiên:

1. Fetch/đối chiếu `main`; build và chạy lại bộ tests baseline trước thay đổi, lưu output.
2. Giữ `baseline/` bất biến; tái sử dụng trực tiếp source KMP/Naive, thêm `RabinKarpSearch` theo C++17/API `std::string`/`std::vector<int>`.
3. Kiểm tra empty pattern/overlap/byte offsets theo baseline; xác minh hash candidate thật bằng unsigned bytes. Có test seam collision đi qua cùng verifier production.
4. Chạy edge/adversarial/Week 1 trace, 10.000 differential cases và 10.000 LPS property cases độ dài tối đa 200; lưu seed và output.
5. Rerun original tests và benchmark-validation; thử ASan/UBSan nếu toolchain hỗ trợ.
6. Viết complexity draft theo source thật, build script PowerShell, AI log và work log. Không tự điền student time hoặc teach-back.
7. Chỉ chạy timing benchmark smoke nhỏ sau khi correctness pass nếu cần; không chạy 93-cell suite hoặc research reproduction trong Phase 1.

Core source/tests/build script/evidence và complexity draft hiện có. Các lệnh do AI/tool chạy; sinh viên chưa xác nhận actual time, code review, complexity explanation hoặc teach-back.

## Week 2 — Phase 2: test expansion và benchmark harness (đã hoàn tất kỹ thuật)

- Thêm LPS hand-trace assertion, match-rich differential suite, rolling-collision assertions/counters và actual-case count.
- Thêm generator 93 cells (48/12/12/16/5), runner KMP/Naive/Rabin-Karp, median/CSV tests, output validator và build workflow.
- Smoke 5 cells đã chạy; lưu raw/summary/diagnostic CSV. Smoke không thay cho 93-cell experiment và không dùng rút kết luận performance.
- Full 93-cell timing suite để dành cho Phase 3 trong Week 2; research reproduction 600 cases và alphabet 320 kernel chưa thực hiện. Sinh viên vẫn cần tự rà soát code, ghi giờ thật và làm phần teach-back/reflection cá nhân.

## Week 2 — Phase 3: full timing run và phân tích (đã hoàn tất kỹ thuật)

- Chạy 93 cells với 9 runs/cell, có một warm-up/algorithm/cell; KMP/Naive/Rabin-Karp output đối chiếu oracle, lưu 2.511 raw rows, 279 median rows và 93 diagnostic rows. Evidence/metadata ở `docs/evidence/week-2/benchmark-full/`; regression transcript ở `docs/evidence/week-2/phase3-validation-2026-12-14.txt`.
- DNA 5 pattern lengths dùng cùng một corpus 1 MiB; manifest lưu seed, pattern hex, offsets và FNV-1a checksums. Smoke artifacts Phase 2 vẫn nguyên vẹn.
- Analysis và chart được tạo từ raw/summary CSV; KMP thắng Naive ở adversarial 24/24 cells, Naive thắng ở random 48/48. Không khái quát thành thuật toán luôn nhanh hơn.
- Research reproduction 600 cases giữ riêng; alphabet size 320 cần symbol kernel `std::vector<std::uint16_t>` (codes 0..319), không mã hóa thành UTF-8 bytes. Hai nội dung này chưa làm.
- Không thay đổi historical `baseline/results/`. Cả ba phase của Week 2 đã có technical artifact; student time, review/reflection và teach-back cá nhân vẫn chờ.

## Week 3 — phân tích thực nghiệm và nghiên cứu

- Phase 1 thêm kernel `uint16_t`. Phase 2 đã chạy 600 case, xem [protocol](reports/week-3/RESEARCH_PROTOCOL.md) và [phân tích](reports/week-3/RESEARCH_ANALYSIS.md).
- Đối chiếu claim 3/600 với kết quả 97/600 theo median và ghi sai khác phương pháp trong [Phase 2](reports/week-3/PHASE2.md).
- Chạy một optimization experiment có before/after trên cùng inputs/build environment.
- So empirical results với lý thuyết, giữ riêng `O(m*occ)` và `O(m*c)`.
- Báo cáo nộp cuối tuần còn chờ. Giờ sinh viên và teach-back cá nhân chưa xác nhận.
- Phase 3 đã triển khai kernel giảm so sánh lặp, chạy 622 cặp và kiểm tra dữ liệu. Xem [báo cáo kỹ thuật](reports/week-3/PHASE3.md). Giờ làm, reflection và teach-back cá nhân chờ em xác nhận.
- Phase 4 đã kiểm toán source, Git và ba bộ benchmark, sửa hai lỗi biên, chuẩn bị [teach-back](reports/week-3/TEACHBACK_GUIDE.md) và [evidence index](reports/week-3/WEEK3_EVIDENCE_INDEX.md). ASan/UBSan bị chặn bởi runtime, WSL bị từ chối truy cập. Báo cáo nộp Week 3 chưa tạo.

## Week 4 — corpus, tổng hợp và bảo vệ (chưa bắt đầu)

- Rerun correctness suite từ trạng thái sạch; chạy corpus/DNA theo protocol được duyệt, lưu dữ liệu và kết quả thật.
- Hoàn thiện báo cáo cuối, rubric, AI log và tự chuẩn bị defense/live modification.

## Quy tắc thời gian và bằng chứng

- Week 2 deadline theo brief sinh viên cung cấp: 18/12/2026; mốc tối thiểu 8 giờ/tuần do sinh viên tự ghi và xác nhận.
- `docs/reports/week-2/WORK_LOG.md` phân biệt thời gian sinh viên với thời gian công cụ. Hiện chưa có xác nhận thời gian sinh viên; không tính thời gian agent chạy là giờ sinh viên.
- Không commit compiler, executable, output tạm hoặc dữ liệu baseline bị sửa. Mọi output mới phải có command, version, seed (nếu có), commit SHA và giới hạn.
- Repository cá nhân hiện Public theo phản hồi giảng viên được cung cấp và metadata GitHub REST API ngày 12/12/2026; không thay đổi visibility trong các phase hiện tại.


## Cập nhật Week 4 ngày 27/12/2026

Theo xác nhận của sinh viên, GVHD đã duyệt Week 3. [Báo cáo cuối](reports/week-4/REPORT.md) tổng hợp thuật toán, thực nghiệm, rubric và hướng dẫn bảo vệ. [Audit sạch](evidence/week-4/correctness-clean-20261227T073128Z.txt) và [kết quả đối chiếu CSV](evidence/week-4/benchmark-audit-20261227T073128Z.json) PASS. [Work log](reports/week-4/WORK_LOG.md) chờ giờ thực tế. Portal chờ sinh viên nộp.