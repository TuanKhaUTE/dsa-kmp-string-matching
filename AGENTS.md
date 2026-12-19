# Hướng dẫn làm việc trong repository

## Cập nhật Week 3 Phase 4 — 19/12/2026

- [Audit](docs/reports/week-3/PHASE4_AUDIT.md) kiểm tra raw CSV và source; [timeline](docs/reports/week-3/WEEK3_EVIDENCE_INDEX.md) ghi 19 commit Week 3 trước Phase 4.
- Đã sửa kiểm tra offset byte vượt INT_MAX và oracle nghiên cứu với pattern rỗng. Không sửa baseline hoặc CSV lịch sử.
- ASan/UBSan thiếu runtime, WSL trả E_ACCESSDENIED. Giờ làm, reflection và teach-back cá nhân chờ sinh viên xác nhận. Chưa tạo Word, portal chính thức hay triển khai Week 4.

## Cập nhật Week 3 Phase 3 — 18/12/2026

- Kernel After ở `src/student_kmp.cpp` giảm phép so sánh lặp. Before và baseline giữ nguyên. [Báo cáo kỹ thuật](docs/reports/week-3/PHASE3.md) ghi thiết kế, phép đo và giới hạn.
- [Evidence](docs/evidence/week-3/optimization-full/) lưu 622 cặp, 11.196 raw timing rows. Không ghi đè lượt chạy này. Bộ đếm chạy ngoài timer.
- Codex triển khai và chạy kiểm tra theo yêu cầu sinh viên. Giờ làm, reflection và teach-back cá nhân vẫn chờ sinh viên xác nhận. Chưa tạo báo cáo nộp cuối Week 3.

## Cập nhật Week 3 Phase 3 — 18/12/2026

- Đã chuẩn bị harness, validator và [hướng dẫn tối ưu](docs/reports/week-3/OPTIMIZATION_GUIDE.md). Kernel Before ở `src/symbol_search.cpp` giữ nguyên.
- Bản chuẩn bị yêu cầu sinh viên viết After. Theo yêu cầu mới, Codex đã triển khai và ghi nhận nguồn gốc ở AI Usage Log.
- [Regression log](docs/evidence/week-3/phase3-preparation-2026-12-18.txt) ghi kiểm tra baseline và giới hạn sanitizer. Giữ nguyên evidence các tuần và Phase 2. Giờ làm, reflection và teach-back vẫn chờ sinh viên xác nhận.

## Cập nhật Week 3 Phase 2 — 17/12/2026

- Research reproduction đã chạy 600 case, lưu riêng ở `docs/evidence/week-3/research-full/`. Không ghi đè dữ liệu này khi chạy lại.
- Xem `docs/reports/week-3/RESEARCH_PROTOCOL.md`, `RESEARCH_ANALYSIS.md` và `PHASE2.md` về protocol, sai khác và hướng dẫn tái lập.
- KMP nhanh hơn Naive ở 97/600 case theo median. Phase 3 optimization và báo cáo nộp cuối Week 3 chưa thực hiện.
- Baseline và evidence Week 1–2 giữ nguyên. Test do công cụ chạy, giờ làm, reflection và teach-back cá nhân vẫn chờ em xác nhận.

## Cập nhật Week 3 Phase 1 — 17/12/2026

- Kernel symbol riêng dùng `uint16_t` tại `include/symbol_search.h` và `src/symbol_search.cpp`. Giữ API byte và toàn bộ baseline, evidence Week 1–2 nguyên trạng.
- Kiểm thử và UTC thực tế ở `docs/evidence/week-3/phase1-validation-2026-12-17.txt`. Research reproduction và optimization chưa chạy. Xem `docs/reports/week-3/PHASE1.md`.
- Test do AI/tool chạy. Em còn cần tự hand-trace, giải thích và viết reflection. Không ghi giờ sinh viên khi chưa xác nhận.

- Tài liệu giải thích viết bằng tiếng Việt tự nhiên; tên hàm, biến và commit message viết bằng tiếng Anh.
- Repository kế thừa đã xác minh: [tobyasteria/KMP-String-Matching](https://github.com/tobyasteria/KMP-String-Matching), `main` tại `faea3a8c09ba217b797a2b40d97567538329c371`, 39 commit reachable, C++17. Bản source được lưu trong `baseline/`; lịch sử và author gốc là parent thứ hai của merge commit `36299ed78615083eb04dc0d26c37bc7760e66ba0`. Phân biệt rõ source/commit của nhóm trước với tài liệu và công việc mới của Trần Tuấn Kha.
- Không push vào repo nguồn, không force-push, không rewrite lịch sử baseline hay lịch sử cá nhân. Không đổi visibility khi chưa hoàn tất kiểm tra dữ liệu và chưa có xác nhận phù hợp.
- API baseline ở `baseline/include/search.h`: `buildLPS`, `KMPSearch`, `NaiveSearch`; nhận `std::string`, trả `std::vector<int>`. Source dùng vị trí byte 0-based, kết quả tăng dần, có overlap; pattern rỗng và pattern dài hơn text trả vector rỗng. Giữ đúng quy ước này nếu không có chỉ đạo môn học mới.
- Tuần 1 chỉ hoàn tất audit và hồ sơ, chưa triển khai tính năng mới của Kha. Week 2 phải có phần core implementation và tests theo rubric, gồm Rabin-Karp nếu audit xác nhận thiếu, kiểm thử collision, random differential tests và prefix properties; không dời toàn bộ implementation sang Week 3.
- Không ghi số liệu test, benchmark, trace, đọc bài nghiên cứu hay xác minh của sinh viên khi chưa có bằng chứng thật. Phân biệt kết quả AI review với human verification.
- Khi báo cáo, ghi cách chạy, compiler/tool, dữ liệu, seed nếu có và giới hạn quan sát. Các test baseline đã chạy được ghi trong `docs/evidence/week-1/baseline-validation-2026-12-10.txt`; kết quả này không phải benchmark thời gian.
- Không commit credentials, thông tin liên lạc riêng tư không cần thiết hoặc tài liệu môn học hạn chế chia sẻ. Trước khi công khai repo, rà soát cả working tree và lịch sử Git; giữ attribution cần thiết của nhóm trước.

## Trạng thái và phạm vi đến ngày 14/12/2026

- Theo phản hồi GVHD do sinh viên cung cấp, Week 1 được duyệt ngày 11/12/2026. Đây là thông tin do sinh viên báo lại; không thay thế email/portal gốc nếu cần kiểm tra độc lập.
- Phase 1–2 Week 2 đã hoàn tất trước đó. Ngày 14/12, sinh viên mở và hoàn tất Phase 3: full 93-cell core benchmark, full regression, input manifest, CSV validation, phân tích và evidence. Lưu raw/summary/diagnostic CSV ở `docs/evidence/week-2/benchmark-full/`; giữ nguyên smoke artifacts lịch sử và `baseline/results/`.
- Week 2 Phase 1–3 và báo cáo closeout kỹ thuật đã hoàn tất/chuẩn bị. Research reproduction 600 cases, `uint16_t` alphabet-320 kernel, quantitative claim verification và optimization experiments là kế hoạch Week 3; không thực hiện trong closeout.
- Giữ nguyên `baseline/` và mọi commit/history. Code mới của Kha đặt ngoài `baseline/`; tiếp tục dùng KMP/Naive từ baseline thay vì sao chép hoặc viết lại.
- Rabin-Karp trả byte offsets `int` theo API gốc, 0-based, tăng dần, overlap; empty pattern và pattern dài hơn text trả vector rỗng. Mọi hash candidate phải được xác minh byte-by-byte; dùng unsigned byte để xử lý byte >= 0x80.
- Ghi riêng output tool thật với seed, command, compiler, commit và giới hạn. Không gán test AI/tool chạy thành human verification hoặc student time. `WORK_LOG.md` để student time “chưa được cung cấp” cho tới khi sinh viên xác nhận.
- API kế thừa lưu offsets/LPS values bằng `int`; không thay contract trong Phase 2, nhưng ghi rõ giới hạn nếu độ dài/vị trí vượt `INT_MAX`. Bộ benchmark hiện tối đa 1 MiB.
- Theo phản hồi GVHD do sinh viên cung cấp, repo cá nhân đã Public; GitHub API read-only xác nhận `visibility=public`, default branch `main` ngày 12/12/2026. Không đổi visibility trong các phase tiếp theo nếu chưa có chỉ đạo mới.
- Full core matrix đã chạy: 93 cells, 2.511 timing rows, 279 medians, 93 Rabin–Karp diagnostic rows; source SHA, CPU, OS, nguồn điện, seed và input checksums nằm trong metadata/manifest. Không chạy lại để ghi đè. Chỉ áp dụng kết luận cho input/máy đã đo; không suy rộng sang 600-case research hoặc alphabet 320. Giữ nguyên `baseline/results/` và smoke evidence lịch sử.
- Có `D:\School\DSA\rubric.pdf` (12 trang). Mục 3.1–3.2 và Appendix A Project 17 được đối chiếu; yêu cầu gồm core routine, tests tái hiện Week 1 trace, complexity draft, ghi nhận AI output sai/thiếu và cách phát hiện, cùng teach-back cá nhân. AI/tool không được ghi thay teach-back hoặc reflection cá nhân.
- Báo cáo portal, Word, AI declaration và Week 3 plan chỉ ghi dữ kiện đã có. Actual student hours, personal reflection, independent review/teach-back vẫn chờ sinh viên; thời gian script không tính là giờ sinh viên. ASan/UBSan unavailable trong toolchain hiện có, không ghi là PASS.
