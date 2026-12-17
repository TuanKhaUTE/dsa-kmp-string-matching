# Week 3 — Phase 2 Research Reproduction

Ngày thực hiện 17/12/2026 UTC. Phần này ghi kết quả kỹ thuật của công cụ. Em chưa xác nhận teach-back, reflection hoặc số giờ làm thực tế.

## Kết quả

- [Protocol](RESEARCH_PROTOCOL.md) đối chiếu Amir et al. (2024), source công khai và cách sinh input.
- [Phân tích](RESEARCH_ANALYSIS.md) và [biểu đồ](../../evidence/week-3/research-full/ratios.svg) dùng số đo thật. KMP nhanh hơn Naive ở 97/600 case theo median, 103/600 theo mean của 9 lượt. Mean của 10 input mỗi tổ hợp cho 5/60 tổ hợp. Kết quả khác claim 3/600 của bài báo.
- 600 case, 16.200 raw rows, 1.800 summary rows, 600 diagnostics. [Evidence](../../evidence/week-3/research-full/) gồm manifest, metadata, log và dữ liệu.
- Validator tái sinh toàn bộ manifest, kiểm tra ma trận, checksum kết quả, 9 lượt, median, mean và diagnostics. 10 kiểm tra âm đều phát hiện dữ liệu sai. Một false collision ở case 7 được loại bằng xác minh symbol.
- [Regression log](../../evidence/week-3/regression-2026-12-17.txt) ghi baseline 17/17, validation 5/5, Week 2 core 26/26 và benchmark unit 2/2. Week 3 Phase 1 có 20.000 differential và 10.000 LPS properties PASS. ASan/UBSan không build được do thiếu `-lasan` và `-lubsan`.

## Chạy lại

Cần C++17, Python 3 và PowerShell trên Windows. Dùng thư mục mới để giữ nguyên dữ liệu đã đo.

```powershell
.\tools\week3\run_research.ps1 -Compiler 'C:\path\to\g++.exe' -OutputDirectory 'build/week3/research-rerun'
python tools/week3/validate_research.py docs/evidence/week-3/research-full
Copy-Item -Recurse docs/evidence/week-3/research-full build/week3/research-copy
python tools/week3/analyze_research.py build/week3/research-copy --report build/week3/analysis-rerun.md
```

Lệnh cuối tạo lại báo cáo và `ratios.svg` trong thư mục dữ liệu được truyền vào. Để giữ nguyên evidence lịch sử, trước khi chạy phân tích lại hãy sao chép thư mục dữ liệu sang `build/week3/` và dùng bản sao. Script chạy benchmark từ chối ghi vào thư mục đã tồn tại. Validator dùng `--runner <path-to-research-runner.exe>` để tái sinh manifest nếu đã build runner và có runtime DLL trong PATH.

## Đối chiếu từng thay đổi

SHA dưới đây dẫn tới diff và timestamp UTC thực tế. Commit tài liệu tổng kết được liệt kê riêng trong Git history.

| File | Thay đổi và lý do | Kiến thức / kiểm tra | Commit và UTC |
|---|---|---|---|
| `docs/reports/week-3/RESEARCH_PROTOCOL.md` | Ghi protocol, claim và sai khác | Thiết kế thực nghiệm, đối chiếu nguồn | [ecdb112](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/ecdb112709a2cbabfdcace1270ab4b0ec4a28da9) 03:20:06Z |
| `include/research_data.h` | Khai báo input và diagnostics | Symbol 16 bit, hợp đồng generator | [43931d2](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/43931d29fdfe892efe886570c13cd13fd42689fe) 03:21:11Z |
| `src/research_data.cpp` | Sinh dữ liệu, chèn không overlap, oracle và RK diagnostics | PRNG, FNV, rolling hash | [43931d2](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/43931d29fdfe892efe886570c13cd13fd42689fe) 03:21:11Z |
| `tools/week3/research_runner.cpp` | Đo cùng input, xoay thứ tự và kiểm tra output | Search, timing, smoke PASS | [70a3e4e](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/70a3e4e70cd72d4312c46967dfff0fd40cfb3124) 03:24:39Z |
| `tests/week3_research_tests.cpp` | Kiểm tra biên, seed, vị trí chèn, collision | Kiểm thử generator và hash PASS | [2d57462](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/2d57462b77dfcf1018fafcae6cd4f78ff89b5c79) 03:24:56Z |
| `tools/week3/validate_research.py` | Kiểm tra schema, matrix và thống kê | 10 negative checks PASS | [2d57462](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/2d57462b77dfcf1018fafcae6cd4f78ff89b5c79) 03:24:56Z |
| `tools/week3/run_research.ps1` | Build, chạy và ghi metadata | C++17, tái lập, full PASS | [2d57462](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/2d57462b77dfcf1018fafcae6cd4f78ff89b5c79) 03:24:56Z và [7c6c5c2](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/7c6c5c233af7be30c42338e1c5c2bc6bf2c0c551) 03:29:12Z |
| `docs/evidence/week-3/research-full/raw.csv` | 16.200 timing thật | Đối chiếu output và run index | [7c6c5c2](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/7c6c5c233af7be30c42338e1c5c2bc6bf2c0c551) 03:29:12Z |
| `summary.csv` | Median, mean, min, max | Tổng hợp từ raw | [7c6c5c2](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/7c6c5c233af7be30c42338e1c5c2bc6bf2c0c551) 03:29:12Z |
| `manifest.csv` | Seed, checksum, vị trí chèn | Tái sinh 600 input PASS | [7c6c5c2](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/7c6c5c233af7be30c42338e1c5c2bc6bf2c0c551) 03:29:12Z |
| `diagnostics.csv` | Candidate, collision, verification | Rolling hash và kiểm tra chính xác | [7c6c5c2](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/7c6c5c233af7be30c42338e1c5c2bc6bf2c0c551) 03:29:12Z |
| `metadata.json`, `validation.txt`, `regression-2026-12-17.txt` | Môi trường và kết quả chạy | G++ 16.2.0, regression PASS, sanitizer unavailable | [7c6c5c2](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/7c6c5c233af7be30c42338e1c5c2bc6bf2c0c551) 03:29:12Z |
| `tools/week3/analyze_research.py` | Tổng hợp tỷ số từ summary | Empirical analysis | [23ba58c](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/23ba58ca36acfd7992d3809eec8fe7a04dea688d) 03:29:49Z |
| `RESEARCH_ANALYSIS.md`, `ratios.svg` | Bảng, biểu đồ và giới hạn | So sánh lý thuyết với đo đạc | [23ba58c](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/23ba58ca36acfd7992d3809eec8fe7a04dea688d) 03:29:49Z |

## Câu hỏi để em tự luyện

1. Vì sao chèn 100 đoạn không bảo đảm chỉ có đúng 100 match?
2. Vì sao text 320 symbol cần kiểu 16 bit?
3. Khi nào tỷ số Naive/KMP lớn hơn 1?
4. Vì sao median 9 lượt và mean 10 input có thể cho kết luận khác nhau?
5. LPS giúp bỏ qua so sánh nào? RK cần làm gì khi hash trùng?
6. Vì sao kết quả 97/600 chưa đủ để kết luận bài báo sai?

Em tự trả lời bằng lời của mình và ghi giờ thực tế khi có. Phase 3 optimization và báo cáo nộp Week 3 chưa thực hiện.
