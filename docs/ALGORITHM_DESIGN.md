# Thiết kế thuật toán và cấu trúc dữ liệu

**Ngày:** 10/12/2026<br>
**Trạng thái:** Đề xuất cho Tuần 1; chưa cài đặt

> **Phạm vi:** Chưa đối chiếu với baseline vì chưa tìm được repository nguồn đúng. C++17, `std::string_view`, byte offsets và API bên dưới là phương án thiết kế ban đầu, không khẳng định source kế thừa dùng ngôn ngữ hay giao diện này. Sau audit sẽ giữ phần phù hợp và thay phần không khớp.

## Mô hình bài toán

Mô hình khái niệm là văn bản T dài n symbol và mẫu P dài m symbol. Trả về mọi vị trí bắt đầu mà P khớp chính xác, theo thứ tự tăng dần; hai lần khớp có thể chồng lấn. Ví dụ T = aaaaa và P = aaa cho kết quả [0, 1, 2]. Đơn vị symbol/byte và quy ước chỉ số sẽ được điều chỉnh theo baseline sau khi có source.

Lựa chọn byte offset giúp API nhất quán với std::string_view. Với Unicode UTF-8, chỉ số này là vị trí byte, không phải vị trí ký tự hiển thị. Corpus và ví dụ ban đầu dùng ASCII/DNA.

## Cấu trúc dữ liệu và giao diện dự kiến

~~~cpp
std::vector<std::size_t> prefix_function(std::string_view pattern);
std::vector<std::size_t> kmp_search(std::string_view text, std::string_view pattern);
std::vector<std::size_t> naive_search(std::string_view text, std::string_view pattern);
std::vector<std::size_t> rabin_karp_search(
    std::string_view text,
    std::string_view pattern,
    std::uint64_t base
);
~~~

Đầu vào dạng string_view; kết quả dạng vector<size_t>. Base của Rabin-Karp được truyền vào để benchmark có thể tái lập.

vector phù hợp vì bảng pi cần truy cập ngẫu nhiên theo chỉ số, còn vector kết quả giữ các vị trí theo thứ tự và biểu diễn được occ lần xuất hiện. Không cần cây, hash table hay lớp tự quản lý bộ nhớ cho phần KMP.

## Prefix function và failure links

Với mỗi i, pi[i] là độ dài tiền tố riêng dài nhất của P[0..i] đồng thời là hậu tố của P[0..i]. Vì là tiền tố riêng nên pi[i] <= i. Nếu đã khớp j byte nhưng byte tiếp theo không khớp, trạng thái mới là pi[j-1]. Đây là failure link: nó chọn một tiền tố ngắn hơn có thể vẫn khớp với phần cuối đã đọc.

Lặp failure link luôn kết thúc vì mỗi bước thay j bằng một giá trị nhỏ hơn j. Tại j = 0, thử so sánh byte hiện tại với P[0]; nếu không khớp thì chuyển sang byte văn bản kế tiếp.

## KMP: vì sao không so sánh lại phần đã biết

Khi có mismatch sau j byte khớp, ta biết chính xác một số hậu tố của phần đã so sánh cũng là tiền tố của mẫu. Prefix function cho độ dài tiền tố dài nhất trong số đó. Những vị trí bắt đầu nằm giữa không thể tạo match vì cấu trúc tiền tố/hậu tố không khớp, nên có thể bỏ qua an toàn mà không quay lùi con trỏ văn bản.

Khi khớp hết mẫu, ghi i + 1 - m rồi đặt j = pi[m-1], không đặt j = 0. Prefix còn lại có thể mở đầu cho một match chồng lấn tiếp theo.

## Pseudocode

### Tạo prefix function

~~~text
prefix_function(P):
    if m == 0:
        return []
    pi[0..m-1] = 0
    for i = 1 .. m-1:
        j = pi[i-1]
        matched = false
        while j > 0:
            if P[i] == P[j]:
                j = j + 1
                matched = true
                break
            j = pi[j-1]
        if not matched and P[i] == P[j]:
            j = j + 1
        pi[i] = j
    return pi
~~~

### Tìm tất cả match bằng KMP

~~~text
kmp_search(T, P):
    if m == 0:
        return [0, 1, ..., n]
    pi = prefix_function(P)
    result = []
    j = 0
    for i = 0 .. n-1:
        matched = false
        while j > 0:
            if T[i] == P[j]:
                j = j + 1
                matched = true
                break
            j = pi[j-1]
        if not matched and T[i] == P[j]:
            j = j + 1
        if j == m:
            result.push(i + 1 - m)
            j = pi[m-1]
    return result
~~~

### Tìm kiếm ngây thơ

~~~text
naive_search(T, P):
    if m == 0:
        return [0, 1, ..., n]
    if m > n:
        return []
    result = []
    for start = 0 .. n-m:
        j = 0
        while j < m and T[start+j] == P[j]:
            j = j + 1
        if j == m:
            result.push(start)
    return result
~~~

Naive Search cố ý giữ cách duyệt đơn giản, độc lập với bảng pi để làm oracle. Worst case có thể so sánh m byte ở hầu hết mỗi cửa sổ: O((n-m+1)m), thường viết gọn O(nm) khi n >= m. Chi phí ghi kết quả vẫn tỉ lệ với occ.

### Rabin-Karp

Tính hash đa thức cho mẫu và cửa sổ đầu tiên; sau mỗi vị trí, loại đóng góp byte cũ, dịch hash và thêm byte mới bằng số học uint64_t, tức phép toán wrap-around modulo 2^64. Chỉ khi fingerprint bằng nhau mới so sánh đủ m byte. Do đó va chạm không làm xuất hiện false positive trong kết quả.

Hash không được coi là bằng chứng match. Đặt `c` là số cửa sổ có fingerprint bằng hash mẫu nhưng nội dung khác (false hash collisions), và `occ` là số match thật. Tạo hash ban đầu cùng các lần rolling update tốn O(n + m). Mỗi ứng viên hash đều được xác minh bằng tối đa m phép so sánh symbol, nên phần xác minh tốn O(m * occ) cho match thật và O(m * c) cho collision giả. Tổng thời gian là O(n + m + m(occ + c)); chi phí ghi kết quả O(occ) đã được chặn bởi biểu thức này khi m >= 1. Nếu collision giả hiếm, có thể mô tả work thực tế gần O(n + m + m * occ), nhưng các match thật dày vẫn chịu chi phí xác minh O(m * occ). Với hash uint64_t modulo 2^64 và một base cố định, không khẳng định bảo đảm expected-time tổng quát nếu chưa nêu và chứng minh giả định về họ hash. Nếu có nhiều collision giả, trường hợp xấu là O(nm) (khi n >= m). Thí nghiệm sẽ có test seam trả fingerprint cố định để buộc xác minh cả candidate sai và đúng.

~~~text
rabin_karp_search(T, P, base):
    if m == 0:
        return [0, 1, ..., n]
    if m > n:
        return []
    pattern_hash = polynomial_hash(P)
    window_hash = polynomial_hash(T[0..m-1])
    high_power = base^(m-1) modulo 2^64
    result = []
    for start = 0 .. n-m:
        if window_hash == pattern_hash and T[start..start+m-1] == P:
            result.push(start)
        if start < n-m:
            window_hash = (window_hash - value(T[start]) * high_power) modulo 2^64
            window_hash = (window_hash * base + value(T[start+m])) modulo 2^64
    return result
~~~

Hash được định nghĩa theo đa thức từ trái sang phải: byte đầu tiên có trọng số base^(m-1), byte cuối có trọng số 1; value(byte) = unsigned byte + 1. Phép cập nhật loại byte đầu, nhân base rồi cộng byte mới.

## Lập luận thế năng cho KMP

Phân tích scan T bằng potential Phi = j, số byte đầu mẫu hiện đang khớp. Pseudocode dùng cờ `matched`: mỗi byte văn bản có đúng một phép so sánh cuối — phép so sánh thành công trong vòng lặp khi `j > 0`, hoặc phép so sánh sau vòng lặp ở trạng thái `j = 0`. Nhờ vậy không so sánh lặp lại cặp byte làm điều kiện vòng lặp vừa xác nhận bằng nhau.

- Mỗi byte văn bản được tiêu thụ một lần. Mỗi so sánh khớp làm Phi tăng 1; tổng số lần tăng không vượt n.
- Mỗi so sánh mismatch trong vòng lặp ở `j > 0` đi theo failure link và làm Phi giảm ít nhất 1. Vì Phi không âm, tổng số lần fallback mismatch không vượt tổng số lần tăng, nên không vượt n. Reset sau khi tìm một match chỉ làm Phi giảm thêm.
- Ngoài các mismatch fallback, mỗi byte văn bản có nhiều nhất một so sánh: so sánh khớp trong vòng lặp hoặc phép kiểm tra cuối ở `j = 0`. Phần này có nhiều nhất n so sánh.
- Vậy scan có nhiều nhất `n + n = 2n` phép so sánh ký tự với pseudocode trên. Nếu dùng pseudocode dạng `while j > 0 and T[i] != P[j]` rồi tiếp tục `if T[i] == P[j]`, phép so sánh thành công tại `j > 0` sẽ bị thực hiện hai lần; không được dùng chứng minh 2n cho dạng đó mà không đổi pseudocode hoặc đếm thêm. Ghi kết quả tốn O(occ), nên tổng KMP là O(m + n + occ). Prefix function có cách đếm tương tự trên P và tốn O(m).

Tổng thời gian KMP là O(m + n + occ). Bộ nhớ phụ cho pi là O(m); vector kết quả tốn O(occ).

## Mẫu rỗng

Quy ước đề xuất: mẫu rỗng khớp tại mọi ranh giới byte trong văn bản, trả [0, 1, ..., n]. Cả ba API phải dùng cùng quy ước. Đây là quyết định thiết kế chờ xác nhận nếu hướng dẫn môn có quy ước khác.

## Ví dụ thiết kế

Với P = abacab, prefix function kỳ vọng là [0, 0, 1, 0, 1, 2]. Nếu T = abacababcabacab thì các vị trí khớp kỳ vọng là [0, 9]. Trace tham khảo và worksheet trống nằm riêng trong thư mục evidence/week-1; worksheet chưa phải bằng chứng viết tay của sinh viên.

## Nguồn kỹ thuật đã xác minh ở bước lập kế hoạch

- Knuth, Donald E., James H. Morris Jr., and Vaughan R. Pratt. “Fast Pattern Matching in Strings.” SIAM Journal on Computing, 6(2), 323-350, 1977. [DOI 10.1137/0206024](https://doi.org/10.1137/0206024). Bản ghi SIAM xác nhận tác giả, số tập, số kỳ và trang. Sinh viên chưa ghi nhận đã đọc bài.
- Amir, Ora, Amihood Amir, Aviezri Fraenkel, and David Sarne. “On the Practical Power of Automata in Pattern Matching.” SN Computer Science, 5, Article 400, 2024. [DOI 10.1007/s42979-024-02679-7](https://doi.org/10.1007/s42979-024-02679-7). Bản xuất bản 2024 có claim về 3 trên 600 test exact matching; bản preprint arXiv được đăng năm 2022. Hai mốc là phiên bản preprint và bản journal, không phải hai ấn phẩm khác nhau. Sinh viên chưa ghi nhận đã đọc hay tái lập claim.

Nội dung đọc, ghi chú và số liệu tái lập của sinh viên sẽ được bổ sung trong Tuần 3; việc tra cứu nguồn của AI không được tính là sinh viên đã đọc.
