# Kế hoạch kiểm thử

**Ngày cập nhật:** 12/12/2026<br>
**Trạng thái:** Baseline và Week 2 Phase 1 correctness suites đã chạy; timing benchmark chưa chạy

## Week 2 Phase 1 — kết quả đã chạy

Toolchain MSYS2 UCRT64, GCC 16.2.0, target `x86_64-w64-mingw32`; flags `-std=c++17 -O2 -Wall -Wextra`. Chạy bằng `tools/week2/build.ps1` từ repository root; stdout đầy đủ tại [core validation evidence](evidence/week-2/core-validation-2026-12-12.txt).

| Suite | Kết quả |
|---|---|
| Original baseline automated tests | 17/17 PASS. |
| Baseline benchmark-validation | 5/5 PASS; đây là I/O validation, không phải timing. |
| Week 2 fixed inputs | 17 cases PASS trên KMP/Naive/Rabin-Karp, gồm high-bit bytes, embedded NUL, empty-pattern, overlaps, Week 1 trace và hai adversarial inputs. |
| Collision seam | True candidate được trả; forced false collision giữa `ab`/`ba` (base 1) được xác minh rồi loại. Stats: 1 candidate, 1 false collision, 1 byte comparison cho false candidate. |
| Random differential | 10.000 cases PASS; seed `0x4B4D505F32303236`; text length 0..500, pattern 0..200, alphabet `{a,b,c,d}`; KMP và Rabin-Karp vectors đối chiếu với Naive. |
| LPS properties | 10.000 patterns PASS; seed `0x50495F50524F5031`; length 0..200; so với brute-force border oracle, bounds và failure-link descent. |

Tổng test program mới in `21/21 groups` (17 fixed, 2 collision assertions, 1 differential group, 1 LPS group). Inputs sinh ngẫu nhiên chỉ dùng trong các seeded suites. Không chạy timing cells.

ASan/UBSan được thử bằng cùng GCC nhưng linker không tìm thấy `-lasan` và `-lubsan`; sanitizer binary không được tạo/chạy. Đây là giới hạn toolchain hiện tại, không phải PASS sanitizer.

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

Các tiêu chí dưới đây được đặt ra trước khi Week 2 mở. Tình trạng đã thực hiện của differential/LPS/collision/edge suites được ghi trong mục kết quả Phase 1 ở đầu tài liệu; phần benchmark lớn/corpus vẫn còn là kế hoạch.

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
- Kích thước lớn và corpus thuộc kế hoạch Week 3/4, không được gán kết quả trước khi chạy thật.

## Báo cáo kết quả

Mỗi lần chạy lưu command, compiler/version, commit SHA, stdout/stderr, seed (nếu có), dữ liệu và giới hạn. Chỉ ghi số mismatch/pass từ log thật. Test baseline và test của Kha phải được phân biệt trong report.
