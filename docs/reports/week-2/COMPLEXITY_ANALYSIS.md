# Complexity analysis — Week 2 Phase 2 draft and Phase 3 observations

**Ngày:** 14/12/2026<br>
**Phạm vi:** KMP/Naive kế thừa, Rabin-Karp và benchmark harness Week 2<br>
**Trạng thái:** Phân tích lý thuyết và benchmark observations có AI hỗ trợ; sinh viên chưa xác nhận là lời giải thích/teach-back của mình.

Ký hiệu: `n` là số byte của text, `m` là số byte của pattern, `occ` là số lần khớp thật trả về, và `c` là số cửa sổ có hash trùng nhưng byte sequence không bằng pattern. Mẫu rỗng hoặc dài hơn text trả sớm theo hợp đồng baseline.

## Prefix function và KMP

`buildLPS` lưu `lps[i]`, độ dài border proper dài nhất của prefix kết thúc ở `i`. Khi ký tự kế tiếp bằng `pattern[len]`, thuật toán tăng `i` và `len`. Khi khác và `len>0`, nó thay `len` bằng `lps[len-1]`; failure link này nhỏ hơn `len`, nên không lặp vô hạn. Nếu `len==0`, ghi 0 rồi tăng `i`.

Trong `baseline/src/kmp.cpp`, chỉ số `i` tăng nhiều nhất `m-1` lần và mỗi lần không tăng `i` thì `len` giảm nghiêm ngặt. Tổng lượng giảm bị chặn bởi tổng lượng tăng của `len`, tối đa `m-1`. Vì thế số vòng lặp là O(m); vector LPS cần O(m) auxiliary space.

Ở `KMPSearch`, `i` chỉ tiến về trước qua text. Nếu ký tự không khớp và `j>0`, `j` lùi theo `lps[j-1]` mà không lùi `i`; nếu `j==0`, `i` tăng. Sau match, source thêm vị trí `i-j`, rồi đặt `j=lps[m-1]` để giữ suffix có thể mở đầu overlap tiếp theo. Mỗi vòng giảm trạng thái hữu hạn; tổng scan O(n), thêm preprocessing O(m), và ghi kết quả O(occ): tổng O(n+m+occ), auxiliary O(m), output O(occ).

Chi tiết đếm phép so sánh của source hiện tại: trong một vòng while có thể chạy `==` và sau đó chạy thêm `!=` cho cùng hoặc cặp kế tiếp. Cận dùng trong Week 1 là số vòng không quá `2n` và tối đa hai phép so sánh ký tự mỗi vòng, tức upper bound bảo thủ `4n` operator evaluations. Đây không phải số đo và không thay đổi độ phức tạp O(n).

## Naive Search

`baseline/src/naive.cpp` thử mỗi start position từ 0 đến `n-m`, rồi so khớp từ đầu pattern. Một start tốn tối đa m phép so sánh, nên thời gian O((n-m+1)m), thường viết O(nm) khi `n>=m`. Auxiliary space O(1), không tính vector output O(occ). Cùng thuật toán độc lập với LPS được dùng làm oracle trong randomized differential suite.

## Giới hạn `int` của API kế thừa

Các API baseline trả `std::vector<int>` cho LPS length và byte offsets; source KMP/Naive cũng dùng `int` trong chỉ số và trạng thái. Vì vậy, không thể biểu diễn an toàn mọi vị trí/độ dài vượt `INT_MAX`. Để giữ đúng contract hiện tại, không đổi kiểu trả về trong Phase 2; cho tới khi API và vòng lặp được chuyển đồng bộ sang `std::size_t` (hoặc kiểu rộng hơn), coi input có độ dài `n` hoặc `m` vượt `INT_MAX` là ngoài phạm vi hỗ trợ được xác nhận. Bộ benchmark hiện chỉ dùng tối đa 1 MiB nên không chạm giới hạn này.

## Rabin-Karp

Trong `src/rabin_karp.cpp`, mỗi byte `x` được map sang `code(x)=unsigned_byte(x)+1`, thuộc [1,256]. Với base B=257, hash độ dài m là:

~~~text
h(s) = sum(code(s[i]) * B^(m-1-i)) modulo 2^64
~~~

`uint64_t` wraparound thực hiện phép modulo `2^64` theo semantics unsigned C++. `highestPower=B^(m-1) mod 2^64`. Khi cửa sổ trượt:

~~~text
h_next = (h_current - code(outgoing) * highestPower) * B + code(incoming)  (mod 2^64)
~~~

Hash khởi tạo cho pattern/window tốn O(m); mỗi lần trượt O(1), tổng hash scan O(n). Hash bằng nhau chỉ tạo candidate. Candidate được xác minh byte-by-byte bằng unsigned values; chỉ bằng đủ m byte mới được trả. Nếu một true match, xác minh tốn tối đa m comparisons; với `occ` true matches, tổng O(m*occ). Với `c` false collision candidates, các xác minh tốn tối đa O(m*c). Tổng:

~~~text
O(n + m + m*occ + m*c) = O(n + m + m*(occ+c))
~~~

Khi c lớn, worst case O(nm); output dày cũng phát sinh O(m*occ), dù không có false collision. Auxiliary state ngoài vector kết quả O(1); output space O(occ). Với một mô hình có E[c] false candidates kỳ vọng, expected work là O(n + m + m*occ + m*E[c]). Chỉ có thể rút gọn thành expected O(n+m+occ) nếu mô hình hash/input chứng minh được m*E[c]=O(n); base 257 cố định trong code không tự tạo bảo đảm expected-linear.

Tính đúng: mọi cửa sổ khớp thật có cùng dãy byte nên tạo cùng polynomial hash, được xét làm candidate và qua verifier (completeness). Không candidate sai nào được trả vì kết quả chỉ được append sau khi đủ m byte bằng nhau (soundness). Vòng scan đi qua mọi start position tăng dần từng byte nên giữ thứ tự và overlap.

Test seam `rabin_karp_internal::searchWithBase` cho phép test base 1 để ép collision `ab`/`ba` trên cùng verifier dùng bởi production wrapper. Base test này chỉ phục vụ collision fixture; production dùng base 257.

## Hướng dẫn walkthrough theo source và loop invariant

1. `baseline/src/kmp.cpp` → `buildLPS`: trước khi xử lý `i`, `len` là border dài nhất đã biết cho tiền tố kết thúc ở `i-1`; khi mismatch, `lps[len-1]` giảm strict nên giữ prefix/suffix tương thích mà không quay lại `i` trước.
2. `baseline/src/kmp.cpp` → `KMPSearch`: tại đầu vòng, `text[i-j..i)` bằng `pattern[0..j)`. Fallback đổi `j` theo LPS nhưng giữ `i`; khi `j==m`, ghi `i-j`, rồi đặt `j=lps[m-1]` để không bỏ match overlap.
3. `baseline/src/naive.cpp` → `NaiveSearch`: với mỗi `start`, bộ so sánh kiểm tra lần lượt từ `pattern[0]`; nếu dừng vì mismatch, start tiếp theo được xét độc lập. Input `a^n` với pattern `a^(m-1)b` cho gần m phép so sánh ở nhiều start, nên tạo O(nm) work.
4. `src/rabin_karp.cpp` → `searchWithBase`: trước khi xử lý `start`, `windowHash` đại diện đúng cửa sổ `text[start..start+m)`. Mỗi cửa sổ được kiểm tra một lần; chỉ hash candidate mới vào byte verifier; cửa sổ kế tiếp được cập nhật theo rolling formula.
5. `tools/week2/benchmark_runner.cpp` → `timeOneSearch`/`execute`: một cell giữ nguyên cặp text/pattern cho ba thuật toán. Search call nằm giữa hai mốc `steady_clock`; kiểm tra oracle, checksum, CSV và in kết quả nằm ngoài thời gian search.

## Quan sát benchmark Phase 3 (93 cells)

Full-run raw/summary/diagnostic CSV, input manifest và metadata nằm trong [benchmark-full evidence](../../evidence/week-2/benchmark-full/); các lần chạy và regression output nằm trong [Phase 3 validation log](../../evidence/week-2/phase3-validation-2026-12-14.txt). Analysis chi tiết và chart ở [BENCHMARK_ANALYSIS.md](BENCHMARK_ANALYSIS.md).

- KMP có median thấp hơn Naive ở 39/93 cells, Naive thấp hơn ở 54/93; không có tie. Lowest median duy nhất: KMP 15, Naive 37, Rabin–Karp 41 cells.
- Trên near-worst-case, KMP thắng Naive 12/12; median tỷ số `Naive/KMP` qua cells là 16.74×. Trên repeated-prefix/no-match, KMP thắng 12/12; median tỷ số 22.86×.
- Trong random family, Naive thắng KMP 48/48. Mismatch sớm và ít preprocessing giúp Naive có constant factor thấp trong input đó; không mâu thuẫn với worst-case `O(nm)`.
- DNA 1 MiB corpus dùng chung cho pattern lengths 8/16/32/64/128. Trong năm samples, Naive thấp hơn KMP cả năm; Rabin–Karp thấp nhất cả năm. Đây chỉ là mô tả một corpus/hardware run.
- Instrumentation pass ghi 5,091,397 candidates, 0 false collisions và 215,071,040 verification byte comparisons. Dense-output family đóng góp 5,091,340 matches và 215,067,784 comparisons; đúng hướng với `O(m·occ)`. Không quan sát false collision trong input này không loại bỏ `O(m·c)` ở input khác.

Các lần đo gồm một warm-up và chín raw timings/cell; không xóa outlier. Machine/compiler/AC state và giới hạn PRNG/checksum ghi trong metadata. Không rút kết luận expected-linear cho fixed-base Rabin–Karp, và không suy rộng kết quả ra ngoài bộ dữ liệu và máy này.

## Việc sinh viên cần tự làm

Rubric yêu cầu em tự giải thích các invariants, vì sao fallback giữ được match, worst-case và một live modification không dùng AI. Bản này chỉ là tài liệu học; chưa xác nhận em đã tự walkthrough hay bảo vệ độc lập.
