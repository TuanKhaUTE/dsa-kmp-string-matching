# Week 3 — Phase 3: Tối ưu vòng tìm kiếm KMP

Ngày đo 18/12/2026 UTC. Đây là báo cáo kỹ thuật của Phase 3. Hồ sơ nộp cuối tuần chưa được tạo. Codex triển khai và chạy kiểm tra theo yêu cầu của sinh viên. Giờ làm, reflection và teach-back cá nhân chưa được xác nhận.

## 1. Thay đổi và tính đúng

Kernel Before ở `src/symbol_search.cpp` kiểm tra cặp symbol trong điều kiện `while` rồi có thể kiểm tra lại ở `if`. Kernel After ở `src/student_kmp.cpp` thử một cặp mỗi vòng. Khi khớp, tăng `matched` và chuyển sang symbol text tiếp theo. Khi lệch, dùng LPS để thử suffix ngắn hơn hoặc dừng nếu `matched == 0`. Sau một match, ghi vị trí 0-based và đặt `matched = lps[matched - 1]` để giữ overlap.

Trước mỗi symbol text, `pattern[0..matched)` bằng suffix của phần text đã đọc. Khi mismatch, LPS giữ border dài nhất còn có thể khớp, và mỗi fallback giảm `matched`. Khi match đầy đủ, suffix theo LPS vẫn hợp lệ cho lần tìm tiếp theo. Pattern rỗng hoặc dài hơn text trả danh sách rỗng. API symbol dùng `uint16_t` và vị trí `size_t`, hỗ trợ alphabet 320 và các giá trị đến 65535.

Mỗi bước tăng `matched` gắn với một symbol text. Tổng số fallback bị chặn bởi số lần tăng, nên vòng quét có O(n) phép thử. LPS tốn O(m), ghi kết quả tốn O(occ) theo chi phí cấp phát dàn trải của vector. Tổng O(n+m+occ), bộ nhớ phụ O(m), output O(occ). Bộ đếm chỉ tính phép so sánh symbol của vòng tìm kiếm, bỏ qua dựng LPS. Bản đo không bật bộ đếm.

## 2. Thiết kế và kiểm thử

- 600 input research dùng generator Phase 2, thêm 4 random, 4 adversarial, 4 repeated-prefix, 4 dense và 6 edge. Các checksum của 600 input được đối chiếu manifest Phase 2.
- Cùng executable C++17, G++ 16.2.0, `-O2`. Mỗi phiên bản có một warm-up và 9 lượt đo, xoay thứ tự theo ca và lượt. Timer `steady_clock` tính dựng LPS và tạo output. Sinh input, oracle và ghi CSV nằm ngoài timer. Text dưới 32 symbol dùng batch 1.000 lần, thời gian báo cáo chia cho batch.
- Runner so sánh Before, After và bản chẩn đoán với oracle `std::search` trước đo. Sau mỗi lượt, kết quả cuối của batch được đối chiếu oracle. Hai bản chẩn đoán kiểm tra cùng kết quả, cùng số fallback. CSV lưu checksum và số match. Validator kiểm tra key, số lượt, median, tốc độ và manifest research.
- [Regression](../../evidence/week-3/phase3-regression-2026-12-18.txt) PASS baseline 17/17 và 5/5, Week 2 core 26/26 và benchmark unit 2/2, Week 3 20.000 differential và 10.000 LPS properties. Bộ test After có thêm 20.000 differential, seed `0x4f50545f54455354`, các ca biên, overlap, repeated-prefix và symbol cao. Hai nhóm validator tests PASS.
- ASan/UBSan chưa chạy được vì linker thiếu `-lasan` và `-lubsan`. CPU trong metadata lúc chạy là unavailable. Truy vấn registry sau đo ghi Intel Core i5-12450H trong regression log.

## 3. Kết quả đo

[CSV và metadata](../../evidence/week-3/optimization-full/) gồm 11.196 raw timing rows, 622 medians theo cặp, 622 diagnostics và manifest. [Log chạy](../../evidence/week-3/phase3-validation-2026-12-18.txt) ghi validator PASS. Speedup bằng median Before chia median After. Nhóm nhanh/chậm dùng mức thay đổi thời gian lớn hơn 2%, còn lại là gần nhau. Ngưỡng này dùng để mô tả, chưa phải kiểm định thống kê.

| Nhóm | Ca | Nhanh hơn | Gần nhau | Chậm hơn | Median speedup |
|---|---:|---:|---:|---:|---:|
| Research | 600 | 470 | 75 | 55 | 1,063 |
| Random | 4 | 2 | 2 | 0 | 1,012 |
| Adversarial | 4 | 1 | 2 | 1 | 1,000 |
| Repeated-prefix | 4 | 4 | 0 | 0 | 1,143 |
| Dense | 4 | 0 | 2 | 2 | 0,972 |
| Edge | 6 | 4 | 1 | 1 | 1,172 |
| Tổng | 622 | 481 | 82 | 59 | 1,062 |

[Biểu đồ theo alphabet](../../evidence/week-3/optimization-analysis/speedup.svg) và [bảng tổng hợp](../../evidence/week-3/optimization-analysis/analysis.json) được sinh từ CSV. Mỗi alphabet research có 60 ca. Alphabet 2 có median 0,972 và 34/60 ca chậm, trong khi alphabet 20 có median 1,110 và 60/60 ca nhanh. Kết quả dense có hai ca chậm và hai ca gần nhau.

Ca 399 có speedup 1,401, median 1.396.500 ns xuống 996.900 ns. Ca 561 có speedup 0,731, từ 1.308.600 ns lên 1.789.400 ns. Cả hai là quan sát trên máy và lượt chạy này. Các ca edge rất ngắn nhạy với timer và batch nên không dùng để suy rộng.

Tổng phép so sánh nguồn giảm từ 723.690.478 xuống 669.037.259, tương đương 7,552%. Có 618 ca giảm và 4 ca bằng nhau. Tổng fallback của hai bản cùng là 67.689.247. Việc giảm kiểm tra lặp phù hợp với thiết kế, song compiler có thể đã loại một số kiểm tra ở Before. Cấp phát output, nhánh điều khiển và cache cũng ảnh hưởng thời gian. Chưa có profiling phần cứng để xác định nguyên nhân từng ca chậm.

Giữ After làm phương án thử nghiệm vì đa số ca nhanh hơn và hợp đồng giữ nguyên. Cần đo thêm trên máy khác trước khi khẳng định lợi ích ổn định. Chưa thay Before hoặc triển khai Phase 4.

Speedup là tỷ số thời gian. Với tỷ số s, mức giảm runtime tương ứng là 100 × (1 − 1/s)%. Median tỷ số không phải tỷ lệ giảm tổng thời gian. Bộ đếm so sánh symbol ở mức source, không đo lệnh CPU.

## 4. Tái lập

```powershell
.\tools\week3\prepare_optimization.ps1 -Compiler 'C:\path\to\g++.exe' -StudentSource src/student_kmp.cpp -Regression
.\tools\week3\prepare_optimization.ps1 -Compiler 'C:\path\to\g++.exe' -StudentSource src/student_kmp.cpp -Run -OutputDirectory build/week3/optimization-rerun
python tools/week3/validate_optimization.py docs/evidence/week-3/optimization-full --research-manifest docs/evidence/week-3/research-full/manifest.csv
python tools/week3/analyze_optimization.py docs/evidence/week-3/optimization-full --output build/week3/optimization-analysis-rerun
```

Lượt đo lưu source commit `1b7f88d3669383fbe77a13d6d6044244889d9fe9` và Git blob của After trong metadata. Dùng thư mục mới khi chạy lại. Giữ nguyên evidence Week 1–3 và không ghi đè kết quả cũ.

## 5. Giải thích thay đổi theo Git diff

| File hoặc nhóm | Lý do và cách kiểm tra | Commit |
|---|---|---|
| `src/student_kmp.cpp` | Thêm vòng thử một lần, giữ LPS và overlap. Differential với oracle. | [49ecd08](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/49ecd083f35bd6e2b533ee4a9551b513435d4695) |
| `include/student_kmp_diagnostics.h` | Khai báo bộ đếm riêng, khởi tạo lại cho mỗi lần gọi. | [49ecd08](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/49ecd083f35bd6e2b533ee4a9551b513435d4695) |
| `tests/week3_optimization_tests.cpp` | Thêm kiểm tra After và cận bộ đếm, chạy differential. | [1b7f88d](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/1b7f88d3669383fbe77a13d6d6044244889d9fe9) |
| `tools/week3/optimization_runner.cpp` | Đo không bật bộ đếm, chạy chẩn đoán ngoài timer và so output. | [1b7f88d](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/1b7f88d3669383fbe77a13d6d6044244889d9fe9) |
| `tools/week3/validate_optimization.py` và `test_optimization_validator.py` | Kiểm tra bộ đếm hai phiên bản và dữ liệu lỗi. | [1b7f88d](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/1b7f88d3669383fbe77a13d6d6044244889d9fe9) |
| `optimization-full/` | Raw, summary, manifest, diagnostics và metadata của lượt đo. | [c67edcc](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/c67edccb7bfb04d087bb7dc070dd699ec0c0c655) |
| Hai log Phase 3 | Ghi regression, sanitizer probe và kết quả chạy cặp. | [c67edcc](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/c67edccb7bfb04d087bb7dc070dd699ec0c0c655) |
| `tools/week3/analyze_optimization.py` | Tính nhóm, tỷ số và số phép so sánh từ CSV, sinh biểu đồ vào thư mục mới. | Commit phân tích Phase 3 |
| `optimization-analysis/` | Bảng JSON và biểu đồ theo alphabet từ dữ liệu đã đo. | Commit phân tích Phase 3 |
| `tools/week3/validate_phase3_docs.py` và log validation | Kiểm tra link nội bộ, SHA, SVG và blob source đã đo. | Commit phân tích Phase 3 |
| `README.md`, `docs/PROJECT_PLAN.md`, `docs/RUBRIC_CHECKLIST.md` | Cập nhật trạng thái và bằng chứng A1–A5. | Commit đồng bộ tài liệu |
| `AGENTS.md` và `AI_USAGE_LOG.md` | Ghi phạm vi triển khai của Codex và phần cá nhân còn chờ. | Commit đồng bộ tài liệu |

## 6. Đối chiếu rubric

| Mục | Bằng chứng và phần còn lại |
|---|---|
| A1 | Diff, log và dữ liệu đo có thể kiểm tra theo commit. Giờ làm của em chưa xác nhận. |
| A2 | Có giải thích invariant và kết quả; em cần tự trace, trình bày và viết phần teach-back cá nhân. |
| A3 | [AI Usage Log](../../../AI_USAGE_LOG.md) ghi phạm vi hỗ trợ, điểm cần điều chỉnh và cách kiểm tra. Reflection cá nhân còn chờ. |
| A4 | Project 17 dùng prefix function, failure links và phân tích độ phức tạp chuỗi. Syllabus chính thức chưa được cung cấp. |
| A5 | Phase 3 có code và evidence; báo cáo nộp cuối tuần và xác nhận đúng hạn còn chờ. |
