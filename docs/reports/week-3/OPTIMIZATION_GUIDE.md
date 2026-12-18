# Week 3 Phase 3 — Chuẩn bị thí nghiệm tối ưu KMP

Ngày 18/12/2026 UTC. Kernel Before là `symbol_search::kmpSearch` tại HEAD Phase 2 `bcd5fbb581e84060238b92e9a5b6eff527919aae`. Em sẽ tự viết After. Chưa có kết quả timing After hoặc kết luận tốc độ.

## 1. Khảo sát source

Trong `src/symbol_search.cpp`, vòng tìm kiếm kiểm tra `text[index] != pattern[matched]` trong `while`, rồi kiểm tra `text[index] == pattern[matched]` ở `if`. Khi `matched > 0` và symbol khớp, hai biểu thức có thể kiểm tra cùng một cặp. Khi mismatch, mỗi failure link giảm `matched` và thử lại trên cùng symbol text. Sau match, LPS giữ overlap.

Compiler có thể loại một phần phép so sánh dư ở mã máy. Các bộ đếm trong harness phản ánh phép so sánh ở mức source của Before, không đếm instruction CPU. Branching, failure transitions, dựng LPS, cấp phát vector kết quả và cache đều có thể ảnh hưởng thời gian. Chưa có profiling phần cứng để xác định bottleneck. Số liệu Phase 2 mô tả thứ hạng trên một tập input, chưa xác định nguyên nhân.

| Hướng | Lợi ích dự kiến | Đánh đổi |
|---|---|---|
| Mỗi lần thử chỉ so một cặp symbol | Giảm kiểm tra lặp khi đang khớp prefix | Thay đổi nhánh điều khiển, compiler có thể đã tối ưu |
| Bảng chuyển trạng thái đầy đủ | Tra chuyển trạng thái trực tiếp | Bộ nhớ và tiền xử lý O(m·σ), alphabet lớn tăng chi phí |
| Đặt trước dung lượng output | Có thể giảm cấp phát khi match dày | Không biết trước số match, reserve theo n có thể tốn RAM |

Chọn hướng đầu vì giữ LPS và hợp đồng hiện tại, dễ kiểm tra từng bước. Kết quả thực tế có thể nhanh hơn, chậm hơn hoặc gần như bằng nhau.

## 2. Hướng dẫn em tự chỉnh

1. Giữ nguyên `src/symbol_search.cpp` và `symbol_search::kmpSearch` làm Before.
2. Tạo `src/student_kmp.cpp`, include `student_kmp.h` và tự viết `student_kmp::search` theo khai báo. Dùng lại `symbol_search::buildLPS`.
3. Trong vòng quét, xem xét phần `while (matched > 0 ...)` và `if (text[index] == pattern[matched])`. Em thiết kế lại để mỗi lần thử chỉ đánh giá một cặp, giữ nguyên bước ghi match và fallback sau match.
4. Giữ kiểm tra pattern rỗng, pattern dài hơn text, chỉ số symbol 0-based và kiểu `uint16_t` cho dữ liệu.

Invariant trước mỗi symbol text là `pattern[0..matched)` bằng suffix của phần text đã đọc. Khi mismatch và `matched > 0`, chuyển qua `lps[matched-1]` giữ một suffix hợp lệ. Khi gặp match đầy đủ, ghi vị trí rồi dùng LPS để tiếp tục tìm overlap.

Pseudocode để em tự chuyển thành C++

```text
if pattern is empty or longer than text: return []
build LPS
matched = 0
for each text index:
    repeat:
        compare current text symbol with pattern[matched] once
        if equal:
            increase matched
            break
        if matched == 0: break
        matched = LPS[matched - 1]
    if matched == pattern length:
        append current index + 1 - matched
        matched = LPS[matched - 1]
```

Mỗi fallback giảm `matched`, mỗi lần tăng gắn với một symbol text đã đọc. Tổng thời gian O(n+m+occ), bộ nhớ phụ O(m), output O(occ). Cận tiệm cận giữ nguyên. Số so sánh thực tế và thời gian After cần được đo sau khi em viết code.

## 3. Thiết kế benchmark

- 600 input research lấy đúng generator Phase 2, thêm 4 case cho mỗi nhóm random, adversarial, repeated-prefix và dense, cùng 6 edge cases. Tổng 622 cặp.
- Before/After chạy cùng executable, input và flags. Oracle `std::search` kiểm tra kết quả trước đo và sau mỗi lượt. Các case research được đối chiếu checksum với manifest Phase 2.
- Một warm-up và 9 lượt đo mỗi phiên bản, thứ tự luân phiên theo case và lượt. Timer gồm dựng LPS và cấp phát output. Input, oracle và ghi CSV nằm ngoài timer. Case dưới 32 symbol chạy batch 1.000 để tránh thời gian bằng 0, báo cáo ns/call.
- Median từng phiên bản, speedup = Before / After, improvement = 100 × (Before − After) / Before. Ngưỡng ±2% chỉ dùng phân nhóm mô tả, chưa phải kiểm định thống kê. Giữ cả case chậm hơn.
- Diagnostics đếm riêng số so sánh và failure transitions của Before ở mức source. Nếu muốn đếm After, em có thể thêm một bản chẩn đoán riêng sau khi hoàn thành kernel, kiểm tra output với oracle và không đưa bộ đếm vào timing.

## 4. Chạy sau khi tự viết

```powershell
.\tools\week3\prepare_optimization.ps1 -Compiler 'C:\path\to\g++.exe' -StudentSource src/student_kmp.cpp -Regression
.\tools\week3\prepare_optimization.ps1 -Compiler 'C:\path\to\g++.exe' -StudentSource src/student_kmp.cpp -Run -OutputDirectory build/week3/optimization-new
```

Lệnh đầu kiểm tra correctness, gồm 20.000 differential cases. Lệnh sau chỉ chạy khi có source After và dùng thư mục chưa tồn tại. Output gồm raw, manifest, diagnostics, summary và metadata. Validator kiểm tra kết quả, số lượt, median và checksum research. Lưu riêng kết quả mới sau khi xem xét môi trường và diff.

## 5. Câu hỏi tự luyện

1. Trên một cặp symbol khớp khi `matched > 0`, source Before xét điều kiện nào?
2. Vì sao fallback giữ đúng suffix đã khớp?
3. Với pattern lặp, vì sao phải giữ LPS sau khi ghi match?
4. Một speedup 0,95 có nghĩa gì? Vì sao không bỏ case đó?
5. Vì sao giảm phép so sánh ở source chưa bảo đảm giảm thời gian trên CPU?

Em tự trả lời và ghi reflection sau khi thực hiện. Giờ làm thực tế chờ em xác nhận.

## 6. Giải thích Git diff

| File | Lý do | Kiểm tra | Commit UTC 18/12/2026 |
|---|---|---|---|
| `include/student_kmp.h` | Khai báo điểm nối cho code sinh viên | Compile-only nhánh After | [cb634a8](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/cb634a883748841a52f56bb31ea98777c1ba19bb) 07:13:48Z |
| `tools/week3/optimization_cases.h` | Tái dùng 600 case và thêm 22 case theo họ dữ liệu | Self-test đối chiếu oracle | [cb634a8](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/cb634a883748841a52f56bb31ea98777c1ba19bb) 07:13:48Z |
| `tools/week3/optimization_runner.cpp` | Đo cặp, xoay thứ tự, chẩn đoán Before riêng | Baseline self-test PASS, After compile-only | [cb634a8](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/cb634a883748841a52f56bb31ea98777c1ba19bb) 07:13:48Z |
| `tests/week3_optimization_tests.cpp` | Kiểm tra overlap, biên, prefix và differential | 20.000 ca baseline PASS | [10e376c](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/10e376c37aca8df3fd847d63bc0de5ee32c6c96c) 07:13:57Z |
| `tools/week3/validate_optimization.py` | Kiểm tra cặp, median, speedup và checksum | Test dữ liệu sai PASS | [10e376c](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/10e376c37aca8df3fd847d63bc0de5ee32c6c96c) 07:13:57Z |
| `tools/week3/test_optimization_validator.py` | Test schema bằng fixture trong bộ nhớ | 2/2 test PASS, không tạo evidence timing | [10e376c](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/10e376c37aca8df3fd847d63bc0de5ee32c6c96c) 07:13:57Z |
| `tools/week3/prepare_optimization.ps1` | Build, regression và tùy chọn chạy sau khi có source | Regression PASS | [10e376c](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/10e376c37aca8df3fd847d63bc0de5ee32c6c96c) 07:13:57Z |
| `docs/evidence/week-3/phase3-preparation-2026-12-18.txt` | Transcript kiểm thử thực tế | Sanitizer thiếu runtime | Commit tài liệu Phase 3 |
| `docs/reports/week-3/OPTIMIZATION_GUIDE.md` | Phân tích, invariant và hướng dẫn | Đối chiếu source và rubric | Commit tài liệu Phase 3 |
