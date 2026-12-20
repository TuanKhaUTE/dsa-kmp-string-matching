# Week 3 Phase 4 — Kiểm toán kỹ thuật

Ngày 19/12/2026 UTC. Phạm vi là kiểm tra tích lũy Week 1–3 và chuẩn bị bằng chứng. Đây là hồ sơ kiểm toán kỹ thuật. Báo cáo nộp cuối Week 3, Word và nội dung portal chưa được tạo.

## 1. Phạm vi và nguồn

- Đọc mục 3.1, 3.2 và Appendix A của rubric 12 trang, cùng AGENTS, yêu cầu R1–R6, kế hoạch, checklist, báo cáo và AI log. Đối chiếu source, test, lịch sử Git và CSV.
- Baseline do GVHD gửi theo thông tin sinh viên cung cấp ngày 10/12. Week 1 được duyệt ngày 11/12 theo phản hồi sinh viên báo lại. Repository cá nhân được ghi nhận Public theo chỉ đạo đã cung cấp. Chưa có email hoặc portal gốc xác nhận Week 2 hay Week 3 được duyệt trong hồ sơ đã đọc.
- Baseline nguồn [tobyasteria/KMP-String-Matching](https://github.com/tobyasteria/KMP-String-Matching) tại `faea3a8c09ba217b797a2b40d97567538329c371` có 39 commit reachable. Merge `36299ed78615083eb04dc0d26c37bc7760e66ba0` giữ lịch sử và attribution nhóm trước. Source kế thừa nằm trong `baseline/`.
- GitHub REST API công khai trả `visibility=public`, `default_branch=main`. `git ls-remote` trước audit khớp local `2fa9f9f5006c79b57135b342a86c9f5719ec94da`, 104 commit. Có 19 commit Week 3 trước Phase 4. [Timeline đủ SHA và UTC](WEEK3_EVIDENCE_INDEX.md).

## 2. Kiểm tra source và sửa lỗi

| Thành phần | Kết quả kiểm tra |
|---|---|
| KMP và Naive byte | Source `baseline/src/` dùng `int` cho chiều dài và vị trí. Hợp đồng đã xác nhận với độ dài đến `INT_MAX`. Đầu vào lớn hơn giới hạn chưa được hỗ trợ an toàn. LPS giảm theo failure link và reset sau match để giữ overlap. |
| Rabin–Karp byte | Base 257, số học unsigned modulo 2^64. Xác minh byte unsigned sau hash trùng. Chỗ ép offset sang `int` có thể mất giá trị nếu vượt giới hạn. Thêm `checkedByteOffset` và ném `overflow_error` khi một match không biểu diễn được. Test trực tiếp tại INT_MAX và INT_MAX+1. Baseline giữ nguyên. |
| Kernel symbol | `uint16_t` biểu diễn 0–319 và toàn miền 0–65535. API dùng `size_t` cho vị trí. Pattern rỗng hoặc dài hơn text trả rỗng. LPS và KMP giữ suffix hợp lệ; Naive thử mỗi vị trí. Hash trùng được xác minh từng symbol. |
| KMP Before/After | After dùng chung LPS và một phép so sánh mỗi lần thử. Khi lệch, fallback giảm matched. Sau match reset theo LPS. Vòng quét O(n), dựng LPS O(m), ghi output O(occ). Bộ nhớ phụ O(m), output O(occ). Before giữ nguyên. |
| Oracle nghiên cứu | `research::oracle` trước đây trả vị trí khi pattern rỗng. Thêm kiểm tra rỗng/dài hơn text và test overlap. 600 input lịch sử có pattern không rỗng nên kết quả đã lưu không bị ảnh hưởng. |

Chỉ số cửa sổ được kiểm tra trước khi truy cập. Hash wraparound unsigned là chủ ý. Chi phí Rabin–Karp là O(n+m+m·occ+m·c), với c là số false candidates. Xác minh match thật cũng có chi phí. Không có bảo đảm thời gian kỳ vọng tuyến tính nếu chưa nêu mô hình và kỳ vọng cho cả occ và c.

Không có lỗi memory safety được chứng minh bằng sanitizer. Test có biên và assertions hỗ trợ kiểm tra các đường đã chạy. Phân tích tĩnh không chứng minh mọi input an toàn.

## 3. Audit độc lập dữ liệu

[Công cụ Python](../../../tools/week3/audit_benchmarks_independent.py) đọc raw và tự tính median, mean, min/max khi có, tỷ số, phần trăm và phân nhóm. [Công cụ C++](../../../tools/week3/audit_fingerprints.cpp) tái sinh input bằng generator dự án, tự tính FNV, kết quả tham chiếu bằng `std::search`, đếm so sánh và chẩn đoán rolling hash. Công cụ dùng chung generator nên chưa phải tái tạo độc lập thuật toán sinh dữ liệu.

| Bộ dữ liệu | Kết quả tính lại |
|---|---|
| Week 2 | 93 cells, 2.511 raw, 279 medians. KMP thắng Naive 39, Naive thắng 54. Nhanh nhất trong ba thuật toán là KMP 15, Naive 37, RK 41. KMP thắng 24/24 ca adversarial và 0/48 random. Năm DNA dùng cùng corpus 1 MiB. |
| Week 3 Phase 2 | 600 case, 16.200 raw, 1.800 medians. KMP nhanh hơn Naive 97/600 theo median, 103/600 theo mean 9 lượt, và 5/60 tổ hợp theo mean của 10 input. Nhanh nhất là KMP 63, Naive 174, RK 363. |
| Week 3 Phase 3 | 622 cặp, 11.196 raw, 622 summary. 481 nhanh, 82 gần, 59 chậm theo ngưỡng ±2% thời gian. Median speedup 1,062331674×. Comparisons 723.690.478 → 669.037.259, giảm 7,552015767%. Fallbacks 67.689.247 mỗi bản. |

[Kết quả đầy đủ theo nhóm](../../evidence/week-3/phase4-benchmark-audit-groups.json) có 715 fingerprints, không phát hiện sai lệch sau sửa công cụ. Kiểm tra khóa trùng, số lượt, thời gian dương, checksum, số match, chẩn đoán, median, tốc độ và tính nhất quán manifest. FNV dùng nhận diện input, không dùng để chứng minh tính xác thực chống giả mạo.

[Lần audit đầu](../../evidence/week-3/phase4-benchmark-audit.json) báo FAIL do helper xuất hash thập phân trong khi bên đọc cần hex. Sửa định dạng xuất rồi chạy lại. [Kết quả sau sửa](../../evidence/week-3/phase4-benchmark-audit-final.json) PASS. Không thay đổi CSV lịch sử.

Chạy lại từ root, chọn đường dẫn output mới chưa tồn tại. Cần G++ C++17 và Python.

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -Iinclude -Itools/week3 src/research_data.cpp src/week2_benchmark.cpp tools/week3/audit_fingerprints.cpp -o build/week3/audit-fingerprints.exe
& build/week3/audit-fingerprints.exe | Set-Content -Encoding utf8 build/week3/audit-inputs.csv
python -B tools/week3/audit_benchmarks_independent.py --fingerprints build/week3/audit-inputs.csv --output build/week3/audit-results.json
```

## 4. Regression và sanitizer

[Transcript cuối](../../evidence/week-3/phase4-audit-final-2026-12-19.txt) ghi baseline 17/17 và validation 5/5, Week 2 core 26/26 và benchmark unit 2/2, Week 3 20.000 differential và 10.000 LPS properties. After có 20.000 differential riêng. Research unit và test offset/oracle với `_GLIBCXX_ASSERTIONS` PASS. Validator Phase 2 kiểm tra 600 case và 10 test âm, không tái sinh input trong bước regression. Các lượt timing cũ không chạy lại.

ASan/UBSan **BLOCKED**. G++ 16.2.0 báo thiếu `-lasan` và `-lubsan` khi link. Không thấy clang++ hoặc clang-cl trong PATH. `wsl.exe --list --quiet` trả `Wsl/E_ACCESSDENIED`, exit -1. Chưa chạy được sanitizer; assertions không thay thế sanitizer. [Transcript đầu](../../evidence/week-3/phase4-audit-2026-12-19.txt) được giữ cùng transcript cuối.

## 5. Audit nghiên cứu

- [Knuth, Morris và Pratt, 1977](https://doi.org/10.1137/0206024) mô tả tìm mọi occurrence với thời gian tỷ lệ tổng độ dài. Dự án dùng LPS và lưu output nên trình bày O(n+m+occ).
- [Amir và cộng sự, 2024](https://doi.org/10.1007/s42979-024-02679-7) báo 3/600 lần KMP nhanh hơn Naive trong exact matching. Table 3 trình bày trung bình 10 test mỗi tổ hợp, Table 4 là phân bố khác. Paper dùng n=1.000.000, 6 độ dài và 10 alphabet, chèn 100 pattern.
- [Source công khai tại SHA đã đọc](https://github.com/Ora70/Automaton-algorithm-for-pattern-matching/blob/5d825f4b71ad05354d45e6831a344e6e533db785/main.cpp) đo Naive trước KMP, reserve output trước timer, dùng high_resolution_clock và chuyển sang microseconds. Source này đọc dữ liệu từ file.
- Dự án dùng uint16_t, SplitMix64, 9 lượt xoay thứ tự và median, tính cả dựng LPS và cấp phát output trong timer. Mean 10 input theo tổ hợp cho 5/60 tổ hợp KMP nhanh hơn. Hai đơn vị đếm khác nhau. Không tái lập đúng 3/600. Phần cứng, biểu diễn, code, nguồn ngẫu nhiên và cách đo khác nhau. Chưa xác định nguyên nhân riêng cho chênh lệch.
- [Phân tích Phase 3](PHASE3.md) ghi giảm comparisons ở source nhưng 59 ca chậm hơn. Compiler, nhánh, cấp phát và tải máy là các khả năng cần đo bằng profiler.

## 6. Đối chiếu rubric và yêu cầu

**Đính chính 20/12:** R1–R6 dưới đây là nhãn yêu cầu nội bộ của baseline audit, không phải R1–R6 ở mục 3.3 của PDF. Rubric gốc dùng R1–R6 cho dấu hiệu cần hỏi thêm. Xem [mapping đã sửa](../../RUBRIC_CHECKLIST.md) và [finalization](FINALIZATION.md). Các trạng thái lịch sử dưới đây không phải điểm rubric.

| Mục | Trạng thái | Bằng chứng và phần còn lại |
|---|---|---|
| A1 | COMPLETE | Lịch sử có ngày UTC, hand trace Week 1, test và dữ liệu Week 2–3, [timeline](WEEK3_EVIDENCE_INDEX.md). Giờ cá nhân chưa xác nhận. |
| A2 | PERSONAL CONFIRMATION REQUIRED | Có trace và [hướng dẫn ôn](TEACHBACK_GUIDE.md). Sinh viên cần tự làm ví dụ, giải thích và trả lời check-in. |
| A3 | PARTIAL | AI log ghi prompt, output, điều chỉnh và kiểm tra. Reflection cá nhân còn chờ. |
| A4 | PARTIAL | Project 17 gắn String algorithms, prefix function, O(n+m), Naive worst case. Chờ syllabus chính thức để đối chiếu wording. |
| A5 | BLOCKED | Evidence kỹ thuật đã chuẩn bị. Báo cáo nộp cuối Week 3, xác nhận cá nhân và thời điểm nộp chưa có. |
| R1 | COMPLETE | KMP byte/symbol, overlap, oracle và complexity; regression PASS. Byte API có giới hạn INT_MAX. |
| R2 | COMPLETE | 93 cells Week 2 và 600 case Week 3; số thắng được tính lại từ raw. |
| R3 | COMPLETE | RK rolling 64 bit, verifier, collision tests và benchmark ba thuật toán. |
| R4 | COMPLETE | LPS properties 10.000 pattern mỗi suite đã ghi, kiểm tra border và failure links. |
| R5 | PARTIAL | Có đối chiếu paper và claim định lượng có sai khác. Việc sinh viên tự đọc và giải thích cần xác nhận. |
| R6 | COMPLETE | DNA-style 1 MiB, 5 độ dài, cùng checksum corpus và timing thật. |

### Yêu cầu riêng Week 3 (mục 3.1)

| Yêu cầu | Trạng thái |
|---|---|
| Tính năng, harness và input đa dạng/adversarial | COMPLETE — Phase 1–3 và regression |
| So sánh thực nghiệm với lý thuyết | COMPLETE — phân tích KMP/RK và giới hạn đo |
| Một tối ưu có dữ liệu giữ hoặc loại | COMPLETE — giữ After để tiếp tục đánh giá, 481/82/59 |
| Bảng, biểu đồ, điều bất ngờ và ca biên | COMPLETE — CSV, biểu đồ và test |
| Báo cáo nộp và teach-back cá nhân | PERSONAL CONFIRMATION REQUIRED — chưa có xác nhận sinh viên và thời điểm nộp |
| Sanitizer bổ sung | BLOCKED — thiếu runtime và WSL bị từ chối |

Các trạng thái theo bằng chứng hiện có, không phải điểm của giảng viên. Rubric mục 3.2 chấm A2 và A3 theo cá nhân. Giờ sinh viên, reflection và oral defense chưa được xác nhận.

## 7. Việc tiếp theo

Em tự làm trace và trả lời câu hỏi trong guide, ghi giờ thực tế và reflection khi đã thực hiện. Xác nhận syllabus, template và thời hạn nộp với GVHD khi có nguồn chính thức. Chuẩn bị báo cáo cuối Week 3 sau khi có phần cá nhân. Có thể chạy sanitizer trong toolchain được phép hỗ trợ nếu môi trường sẵn có. Week 4 chưa bắt đầu.
