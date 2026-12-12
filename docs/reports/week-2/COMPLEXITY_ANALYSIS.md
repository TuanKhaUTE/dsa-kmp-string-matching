# Complexity analysis — Week 2 Phase 1 draft

**Ngày:** 12/12/2026<br>
**Phạm vi:** KMP/Naive kế thừa và Rabin-Karp mới trong Phase 1<br>
**Trạng thái:** Bản nháp do AI hỗ trợ; sinh viên chưa xác nhận là lời giải thích/teach-back của mình.

Ký hiệu: `n` là số byte của text, `m` là số byte của pattern, `occ` là số lần khớp thật trả về, và `c` là số cửa sổ có hash trùng nhưng byte sequence không bằng pattern. Mẫu rỗng hoặc dài hơn text trả sớm theo hợp đồng baseline.

## Prefix function và KMP

`buildLPS` lưu `lps[i]`, độ dài border proper dài nhất của prefix kết thúc ở `i`. Khi ký tự kế tiếp bằng `pattern[len]`, thuật toán tăng `i` và `len`. Khi khác và `len>0`, nó thay `len` bằng `lps[len-1]`; failure link này nhỏ hơn `len`, nên không lặp vô hạn. Nếu `len==0`, ghi 0 rồi tăng `i`.

Trong `baseline/src/kmp.cpp`, chỉ số `i` tăng nhiều nhất `m-1` lần và mỗi lần không tăng `i` thì `len` giảm nghiêm ngặt. Tổng lượng giảm bị chặn bởi tổng lượng tăng của `len`, tối đa `m-1`. Vì thế số vòng lặp là O(m); vector LPS cần O(m) auxiliary space.

Ở `KMPSearch`, `i` chỉ tiến về trước qua text. Nếu ký tự không khớp và `j>0`, `j` lùi theo `lps[j-1]` mà không lùi `i`; nếu `j==0`, `i` tăng. Sau match, source thêm vị trí `i-j`, rồi đặt `j=lps[m-1]` để giữ suffix có thể mở đầu overlap tiếp theo. Mỗi vòng giảm trạng thái hữu hạn; tổng scan O(n), thêm preprocessing O(m), và ghi kết quả O(occ): tổng O(n+m+occ), auxiliary O(m), output O(occ).

Chi tiết đếm phép so sánh của source hiện tại: trong một vòng while có thể chạy `==` và sau đó chạy thêm `!=` cho cùng hoặc cặp kế tiếp. Cận dùng trong Week 1 là số vòng không quá `2n` và tối đa hai phép so sánh ký tự mỗi vòng, tức upper bound bảo thủ `4n` operator evaluations. Đây không phải số đo và không thay đổi độ phức tạp O(n).

## Naive Search

`baseline/src/naive.cpp` thử mỗi start position từ 0 đến `n-m`, rồi so khớp từ đầu pattern. Một start tốn tối đa m phép so sánh, nên thời gian O((n-m+1)m), thường viết O(nm) khi `n>=m`. Auxiliary space O(1), không tính vector output O(occ). Cùng thuật toán độc lập với LPS được dùng làm oracle trong randomized differential suite.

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

Khi c lớn, worst case O(nm); output dày cũng phát sinh O(m*occ), dù không có false collision. Auxiliary state ngoài vector kết quả O(1); output space O(occ). Hash base 257 cố định không tự tạo bảo đảm expected O(n+m). Chỉ có thể nêu expected bound nếu bổ sung mô hình ngẫu nhiên/base assumption và chứng minh tương ứng.

Tính đúng: mọi cửa sổ khớp thật có cùng dãy byte nên tạo cùng polynomial hash, được xét làm candidate và qua verifier (completeness). Không candidate sai nào được trả vì kết quả chỉ được append sau khi đủ m byte bằng nhau (soundness). Vòng scan đi qua mọi start position tăng dần từng byte nên giữ thứ tự và overlap.

Test seam `rabin_karp_internal::searchWithBase` cho phép test base 1 để ép collision `ab`/`ba` trên cùng verifier dùng bởi production wrapper. Base test này chỉ phục vụ collision fixture; production dùng base 257.

## Việc sinh viên cần tự làm

Rubric yêu cầu complexity derivation draft và line-level teach-back. Sinh viên cần tự lần theo source, diễn đạt lại invariants/cận bằng lời mình, và nêu nếu có chỗ muốn sửa. Tài liệu này không xác nhận em đã đọc hiểu hoặc bảo vệ độc lập.
