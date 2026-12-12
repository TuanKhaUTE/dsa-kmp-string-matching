# Thiết kế thuật toán và cấu trúc dữ liệu

**Ngày cập nhật:** 12/12/2026<br>
**Cơ sở:** API/source baseline `faea3a8c09ba217b797a2b40d97567538329c371`; Rabin-Karp mới ở `src/rabin_karp.cpp`<br>
**Phạm vi:** Baseline KMP/Naive và Week 2 Phase 1 Rabin-Karp core; chưa phải báo cáo cuối tuần

## Bài toán và baseline contract

Cho text T có n byte và pattern P có m byte, trả về mọi vị trí khớp chính xác theo thứ tự tăng dần, kể cả overlap. Với ASCII, byte offsets trùng với ký tự; với UTF-8, chúng không phải chỉ số Unicode code point.

Baseline dùng C++17 và `std::string`. Trong `baseline/include/search.h` khai báo:

~~~cpp
std::vector<int> buildLPS(const std::string& pattern);
std::vector<int> KMPSearch(const std::string& text, const std::string& pattern);
std::vector<int> NaiveSearch(const std::string& text, const std::string& pattern);
~~~

Search trả vector rỗng khi pattern rỗng hoặc dài hơn text. Vị trí 0-based; match overlap được giữ. Thiết kế mới phải giữ API/contract này nếu giảng viên không yêu cầu khác.

## Prefix function và KMP

`pi[i]` là độ dài border proper dài nhất của `P[0..i]`. Khi đã khớp j byte nhưng có mismatch, fallback tới `pi[j-1]`. Failure link luôn giảm j nên dừng. Sau khi ghi match, baseline đặt `j = lps[m-1]` để tiếp tục giữ suffix có thể mở đầu cho match overlap.

### Pseudocode tham chiếu theo baseline

~~~text
KMP(T, P):
    if m == 0 or m > n: return []
    lps = buildLPS(P)
    result = []
    i = 0; j = 0
    while i < n:
        if P[j] == T[i]:
            i++; j++
        if j == m:
            result.push(i - j)
            j = lps[j - 1]
        else if i < n and P[j] != T[i]:
            if j != 0:
                j = lps[j - 1]
            else:
                i++
    return result
~~~

Baseline code ở `baseline/src/kmp.cpp` có cùng cấu trúc nhánh. Phần `==` đầu và `!=` trong `else if` có thể xét lại cùng cặp ký tự sau mismatch; nếu match vừa làm tăng i, nhánh sau còn có thể kiểm tra ký tự text kế tiếp trong cùng vòng lặp. Vì thế không dùng nguyên lời chứng minh 2n operator evaluations của một pseudocode được tối ưu để chỉ so sánh từng cặp một lần.

### Cận tuyến tính nhất quán với source

Gọi q là số vòng của `while (i<n)`. Mỗi vòng hoặc tăng i, hoặc (khi không tăng i) giảm j ít nhất 1 qua failure link. i tăng nhiều nhất n lần. j chỉ tăng khi i tăng; tổng số lần tăng j không quá n. Vì j luôn không âm, tổng lượng giảm j không quá tổng lượng tăng, nên có nhiều nhất n vòng không tăng i. Do đó `q <= 2n`. Mỗi vòng có nhiều nhất hai phép toán so sánh ký tự: điều kiện `==` đầu và tối đa một điều kiện `!=` của nhánh `else if`. Cận bảo thủ của source là **4n operator evaluations**. Đây là upper bound, không phải số đo; cận chính vẫn O(n). Prefix construction O(m), scan O(n), xuất occ kết quả O(occ), tổng O(n+m+occ); auxiliary space O(m), output space O(occ).

Lập luận này tránh bỏ sót phép so sánh lặp. Một bản KMP khác có thể chứng minh chặt hơn, nhưng phải khớp chính xác với các điều kiện và cách đếm của pseudocode/code được nêu.

## Naive Search

`baseline/src/naive.cpp` thử lần lượt từng vị trí start và so sánh từ đầu pattern; vì không dùng LPS, đây là oracle dễ kiểm tra độc lập. Worst case có thể là `O((n-m+1)m)`, thường ghi gọn `O(nm)` khi n >= m. Việc trả kết quả vẫn có chi phí O(occ).

## Rabin-Karp — Week 2 Phase 1 implementation

Implementation mới ở `src/rabin_karp.cpp`; declaration/API ở `include/search.h`. Baseline chưa có Rabin-Karp và không bị sửa. Public `RabinKarpSearch` giữ contract `std::string` -> `std::vector<int>` của baseline, trả byte offsets 0-based tăng dần, giữ overlap, và trả vector rỗng khi pattern rỗng hoặc dài hơn text.

Byte được đổi thành `code(x) = unsigned_byte(x) + 1`, nên ký tự NUL và byte `0x80..0xFF` được xử lý như giá trị byte không âm. Hash là polynomial trái sang phải với base `B=257` trong ring `uint64_t`, tức phép toán modulo `2^64`. Tràn unsigned là hành vi được định nghĩa của C++, không phải overflow signed. Hash ban đầu được tạo cho pattern và window đầu; `highestPower=B^(m-1) mod 2^64`. Khi trượt một byte:

~~~text
h_next = (h_current - code(outgoing) * highestPower) * B + code(incoming)  (mod 2^64)
~~~

Hash bằng nhau chỉ tạo candidate. Source so sánh unsigned bytes lần lượt; chỉ candidate so khớp đủ m byte mới được thêm vào kết quả. Sau cửa sổ candidate hoặc không candidate, rolling window vẫn tiến từng byte nên có thể trả match overlap.

Internal test seam `rabin_karp_internal::searchWithBase` nhận base và thống kê candidate, false collision, số byte verification. Production gọi chính routine này với base 257; test base 1 tạo collision có chủ đích giữa `ab` và `ba` (cùng tổng byte-code), nên false candidate phải bị verifier loại. Đây là kiểm tra đường production chung, không phải hàm mock độc lập.

Với `occ` match thật và `c` false hash-collision candidates, khởi tạo/rolling hash tốn O(n+m); xác minh true matches tốn O(m*occ), false collisions O(m*c). Tổng worst-case `O(n+m+m*occ+m*c)` = `O(n+m+m(occ+c))`; khi c lớn có worst-case O(nm). Nếu true matches dày, O(m*occ) vẫn phải trả. Auxiliary state ngoài output là O(1); output vector dùng O(occ). Vì base cố định và hash modulo 2^64, không khẳng định expected O(n+m) nếu không nêu giả định xác suất/randomization phù hợp.

Code và complexity draft được AI soạn/đối chiếu source; sinh viên cần tự diễn đạt lại và bảo vệ invariant/cận trong teach-back. Test evidence ở [Week 2 core validation](evidence/week-2/core-validation-2026-12-12.txt).

## Research alphabet size 320

Core API dùng `std::string`, chỉ có 256 giá trị one-byte symbol. Bài nghiên cứu có cell alphabet size 320 nên cần suite riêng dùng `std::vector<std::uint16_t>` với codes 0..319 và search kernel indexable/generic. Không mã hóa symbol thành UTF-8 nhiều byte vì như vậy đổi độ dài và semantics. Nếu chưa có kernel riêng, ghi đây là tái lập một phần và nêu cell 320 đã bỏ qua; không gọi là đủ 600 tests.

## Kiểm chứng Week 1

Ảnh trace thật: `P=abacab`, `pi=[0,0,1,0,1,2]`, `T=abacababcabacab`, matches `[0,9]`; overlap `aaaaa` / `aaa` cho `[0,1,2]`. Baseline KMP và Naive cùng trả đúng hai vectors trong verifier; original tests 17/17 và benchmark-validation 5/5 PASS. Raw log: [baseline-validation-2026-12-10.txt](evidence/week-1/baseline-validation-2026-12-10.txt). Các kết quả do chương trình/AI kiểm tra; teach-back và human verification vẫn chờ.

## Nguồn kỹ thuật

- Knuth, Morris, Pratt, “Fast Pattern Matching in Strings,” SIAM Journal on Computing 6(2), 323–350 (1977), [DOI 10.1137/0206024](https://doi.org/10.1137/0206024).
- Amir et al., “On the Practical Power of Automata in Pattern Matching,” SN Computer Science 5, Article 400 (2024), [DOI 10.1007/s42979-024-02679-7](https://doi.org/10.1007/s42979-024-02679-7). Claim của bài về alphabet size 320 cần biểu diễn symbol-level riêng.

AI đã tra cứu metadata/claim; em chưa ghi nhận đã tự đọc hoặc tái lập. Xem [AI_USAGE_LOG.md](../AI_USAGE_LOG.md).
