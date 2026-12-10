# Thiết kế thuật toán và cấu trúc dữ liệu

**Ngày:** 10/12/2026<br>
**Trạng thái:** Đề xuất cho Tuần 1; chưa cài đặt

## Mô hình bài toán

Cho văn bản T dài n byte và mẫu P dài m byte. Trả về mọi vị trí bắt đầu trong T mà P khớp chính xác, theo thứ tự tăng dần và tính từ 0. Hai lần khớp có thể chồng lấn. Ví dụ T = aaaaa và P = aaa cho kết quả [0, 1, 2].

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
        while j > 0 and P[i] != P[j]:
            j = pi[j-1]
        if P[i] == P[j]:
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
        while j > 0 and T[i] != P[j]:
            j = pi[j-1]
        if T[i] == P[j]:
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

Hash không được coi là bằng chứng match. Với base được chọn ngẫu nhiên có seed, expected work là O(n + m + occ) dưới giả định xác suất va chạm thấp; một cửa sổ va chạm giả cần thêm O(m) để xác minh. Trường hợp xấu có nhiều cửa sổ collision vẫn có thể đạt O(nm). Thí nghiệm sẽ có test seam trả fingerprint cố định để bắt buộc đi qua bước xác minh.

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

Phân tích scan T bằng potential Phi = j, số byte đầu mẫu hiện đang khớp.

- Mỗi byte văn bản chỉ được tiêu thụ một lần. So sánh thành công làm Phi tăng 1; tổng số lần tăng không vượt quá n.
- Mỗi mismatch ở j > 0 đi theo failure link và làm Phi giảm ít nhất 1. Vì Phi không âm, tổng lượng giảm không thể lớn hơn tổng lượng tăng; do đó tổng số lần đi failure link không vượt n.
- Với mỗi byte văn bản, sau chuỗi failure link có nhiều nhất một phép so sánh cuối cùng ở trạng thái 0 hoặc một phép so sánh thành công. Có nhiều nhất n phép so sánh kiểu này.
- Vì vậy có nhiều nhất 2n phép so sánh trong scan, ngoài O(n) thao tác điều khiển và O(occ) lần ghi kết quả. Prefix function có lập luận tương tự trên P và tốn O(m).

Tổng thời gian KMP là O(m + n + occ). Bộ nhớ phụ cho pi là O(m); vector kết quả tốn O(occ).

## Mẫu rỗng

Quy ước đề xuất: mẫu rỗng khớp tại mọi ranh giới byte trong văn bản, trả [0, 1, ..., n]. Cả ba API phải dùng cùng quy ước. Đây là quyết định thiết kế chờ xác nhận nếu hướng dẫn môn có quy ước khác.

## Ví dụ thiết kế

Với P = abacab, prefix function kỳ vọng là [0, 0, 1, 0, 1, 2]. Nếu T = abacababcabacab thì các vị trí khớp kỳ vọng là [0, 9]. Trace tham khảo và worksheet trống nằm riêng trong thư mục evidence/week-1; worksheet chưa phải bằng chứng viết tay của sinh viên.

## Nguồn kỹ thuật đã xác minh ở bước lập kế hoạch

- Knuth, Donald E., James H. Morris Jr., and Vaughan R. Pratt. “Fast Pattern Matching in Strings.” SIAM Journal on Computing, 6(2), 323-350, 1977. [DOI 10.1137/0206024](https://doi.org/10.1137/0206024). Bản ghi SIAM xác nhận tác giả, số tập, số kỳ và trang. Sinh viên chưa ghi nhận đã đọc bài.
- Amir, Ora, Amihood Amir, Aviezri Fraenkel, and David Sarne. “On the Practical Power of Automata in Pattern Matching.” SN Computer Science, 5, Article 400, 2024. [DOI 10.1007/s42979-024-02679-7](https://doi.org/10.1007/s42979-024-02679-7). Bản xuất bản 2024 có claim về 3 trên 600 test exact matching; bản preprint arXiv được đăng năm 2022. Hai mốc là phiên bản preprint và bản journal, không phải hai ấn phẩm khác nhau. Sinh viên chưa ghi nhận đã đọc hay tái lập claim.

Nội dung đọc, ghi chú và số liệu tái lập của sinh viên sẽ được bổ sung trong Tuần 3; việc tra cứu nguồn của AI không được tính là sinh viên đã đọc.
