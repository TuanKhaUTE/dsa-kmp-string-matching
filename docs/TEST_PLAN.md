# Kế hoạch kiểm thử

**Ngày cập nhật:** 13/12/2026<br>
**Trạng thái:** Phase 2 correctness, generator/schema tests và smoke benchmark đã chạy; toàn bộ 93 timing cells chưa chạy

## Week 2 Phase 2 — kết quả đã chạy

Toolchain MSYS2 UCRT64, GCC 16.2.0, target `x86_64-w64-mingw32`; flags `-std=c++17 -O2 -Wall -Wextra`. Chạy bằng `tools/week2/build.ps1` từ repository root; log Phase 2, seeds, command và giới hạn nằm ở [validation evidence](evidence/week-2/phase2-validation-2026-12-13.txt).

| Suite | Kết quả |
|---|---|
| Original baseline automated tests | 17/17 PASS. |
| Baseline benchmark-validation | 5/5 PASS; correctness validation, không phải timing. |
| Week 2 fixed inputs | 18/18 PASS trên KMP/Naive/Rabin-Karp; gồm byte 0..255, high-bit, embedded NUL, empty-pattern, overlaps, Week 1 trace và adversarial cases. |
| Week 1 prefix assertion | `buildLPS("abacab") == {0,0,1,0,1,2}` PASS độc lập với search position assertions. |
| Collision seam | 4/4 assertions PASS; có collision ban đầu, collision sau rolling slide, và true match + false collision trên cùng input. Mixed case: 2 candidates, 1 false collision, 3 verification comparisons, match `[3]`. |
| Original random differential | 10.000/10.000 inputs PASS; seed `0x4B4D505F32303236`; text 0..500, pattern 0..200, alphabet `{a,b,c,d}`; KMP/RK so với Naive. |
| Match-rich differential riêng | 10.000/10.000 inputs PASS; seed `0x4D41544348524943`; 8 kịch bản, mỗi kịch bản 1.250 inputs: pattern lấy từ text, multi-plant, repetitive, alphabet sizes, byte range, embedded NUL, overlap, guaranteed negative. |
| LPS properties | 10.000/10.000 patterns PASS; seed `0x50495F50524F5031`; length 0..200; brute-force border oracle, bounds và failure-link descent. |
| Core groups | 26/26 PASS (18 fixed, 1 LPS trace, 4 collision assertions, và 3 seeded suite groups). Summary in số input thực tế đã chạy, kể cả nếu suite dừng sớm. |
| Benchmark generator/tests | 2/2 groups PASS; counts 48/12/12/16/5, deterministic generation, exact median, CSV schema/escaping và output agreement. |
| Smoke CSV consistency | 5 cells, 135 raw rows, 15 summary rows, 5 diagnostic rows; median đối chiếu sample thứ 5 trong raw 9 runs. |

Smoke timing có 1 warm-up và 9 measured runs trên mỗi algorithm/cell; timer chỉ bọc search call. Kết quả không đủ rộng để kết luận performance; chưa chạy toàn bộ 93 cells hay 600-case research suite.

Sanitizer status được ghi riêng trong evidence. Thiếu compiler/runtime khác thì ASan/UBSan được đánh dấu unavailable, không tính là PASS.

## Kết quả baseline thực tế

Build bằng G++ 16.2.0, UCRT64, `-std=c++17 -O2 -Wall -Wextra -Iinclude` trong `baseline/`.

| Suite | Command | Kết quả |
|---|---|---|
| Original automated cases | `g++ -std=c++17 -O2 -Wall -Wextra -Iinclude tests/test_cases.cpp src/naive.cpp src/kmp.cpp -o tests.exe`; `./tests.exe` | 17/17 PASS. |
| Benchmark validation (không đo thời gian) | `g++ -std=c++17 -O2 -Wall -Wextra -Iinclude tests/benchmark_validation.cpp src/naive.cpp src/kmp.cpp -o validation.exe`; `./validation.exe` | 5/5 PASS. |
| Kha trace-input verifier (temporary, không thuộc baseline tests) | Cùng `src/naive.cpp`, `src/kmp.cpp`, `include/search.h`; input hai ví dụ hand trace | KMP và Naive trả `[0,9]` và `[0,1,2]`; PASS. |

Compiler banner, command và stdout nằm trong [baseline-validation-2026-12-10.txt](evidence/week-1/baseline-validation-2026-12-10.txt). Inputs deterministic, nên không có seed. Không chạy timing benchmark; không ghi đè tệp trong `baseline/results/`.

## Hợp đồng input/output theo baseline

`KMPSearch`/`NaiveSearch` nhận `std::string`, trả `std::vector<int>` chứa các byte offsets zero-based theo thứ tự tăng dần. Có match chồng lấn. Pattern rỗng trả `[]`; pattern dài hơn text cũng trả `[]`. Các test của Kha phải giữ contract này, trừ khi tài liệu môn/giảng viên yêu cầu khác.

## Kế hoạch test mở rộng ghi từ Week 1

Các tiêu chí dưới đây được đặt ra trước khi Week 2 mở. Tình trạng đã chạy của differential/LPS/collision/edge suites được ghi trong mục kết quả Phase 2 ở đầu tài liệu; benchmark toàn ma trận và research reproduction vẫn còn là kế hoạch.

### Differential oracle

- Dùng `NaiveSearch` làm oracle độc lập; không dùng prefix table trong oracle.
- Mục tiêu: 10.000 cặp T/P; `|T|` 0..500, `|P|` 0..200, alphabet `{a,b,c,d}`, seed `0x4B4D505F32303236`.
- So sánh nguyên vector của KMP, Naive và Rabin-Karp. Log số input thực chạy, mismatch đầu tiên, seed và input nếu có.

### Prefix function properties

- Mục tiêu 10.000 pattern độ dài 0..200, seed `0x50495F50524F5031`.
- Kiểm tra `pi.size()==m`, `0 <= pi[i] <= i`, prefix/suffix border dài nhất bằng brute-force oracle cho mẫu ngắn.
- Theo failure link `b=pi[i]`, bước tiếp là `pi[b-1] < b`; chuỗi phải dừng ở 0.

### Rabin-Karp collision tests

- Thêm test seam để ép hash candidate có cùng fingerprint nhưng symbol sequence khác; candidate này không được vào output.
- Xác nhận cả match thật lẫn false collision được xác minh bằng tối đa m symbol comparisons.
- Báo riêng `hash_candidate_count`, `false_collision_count`, `verification_symbol_comparisons`; xác nhận `candidate = true matches + false collisions`.
- Chi phí true matches `O(m*occ)` và false collisions `O(m*c)` phải được tính riêng. Không lấy timing ở lượt instrumented.

### Edge, adversarial và large inputs

- Giữ các baseline edge tests; bổ sung trace `abacab` và ví dụ overlap.
- Dùng `a^n` với pattern dài gần n kết thúc `b` để xem Naive worst case, và `a^n`/`a^m` để kiểm tra output dày.
- Full 93-cell timing matrix và 600-case research reproduction thuộc Phase 3, chưa chạy. Smoke hiện có một DNA-style input 1 MiB (pattern 8 bytes); không suy rộng smoke thành đủ 5 pattern lengths của kế hoạch corpus.

## Báo cáo kết quả

Mỗi lần chạy lưu command, compiler/version, commit SHA, stdout/stderr, seed (nếu có), dữ liệu và giới hạn. Chỉ ghi số mismatch/pass từ log thật. Test baseline và test của Kha phải được phân biệt trong report.
