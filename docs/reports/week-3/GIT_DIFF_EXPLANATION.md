# Giải thích các diff quan trọng Week 3

Liên kết trỏ vào commit chứa thay đổi. Source baseline và các lượt đo cũ được giữ nguyên. Các kết quả dưới đây là evidence do công cụ chạy.

| Diff | Vấn đề → thay đổi | Correctness, chi phí, kiểm tra và giới hạn |
|---|---|---|
| [8364094](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/8364094586e9e97ce546d307595f7147038b05db) | API byte không biểu diễn 320 symbol. Thêm `vector<uint16_t>`, vị trí `size_t`, LPS, KMP, Naive và RK riêng. | Giữ overlap, pattern rỗng trả rỗng; KMP O(n+m+occ), Naive O((n-m+1)m). [Test](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/86b3e6500bf7770c797b6a35bec7e7ee1581ee79) đối chiếu oracle; API cũ vẫn dùng byte. |
| [43931d2](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/43931d29fdfe892efe886570c13cd13fd42689fe) | Cần input tái lập. Thêm SplitMix64, lấy mẫu có rejection và chèn 100 pattern vào nền để text cuối dài 1.000.000. | Seed và checksum nhận diện input; không bảo đảm giống RNG của paper. Sinh nền và sao chép O(n), chọn vị trí qua set; test vị trí và độ dài. |
| [70a3e4e](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/70a3e4e70cd72d4312c46967dfff0fd40cfb3124) | Cần so ba thuật toán trên cùng input. Runner kiểm tra oracle trước đo, xoay thứ tự, warm-up và 9 lượt. | Timer chỉ chứa search gồm preprocessing/output; so kết quả ngoài timer. Không thay complexity của thuật toán; timing phụ thuộc máy. |
| [2d57462](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/2d57462b77dfcf1018fafcae6cd4f78ff89b5c79) | CSV có thể thiếu hoặc trùng lượt. Validator kiểm matrix, seed, offset, checksum, diagnostic và tính lại thống kê. | Phát hiện dữ liệu sai bằng test âm; kiểm tra CSV không chứng minh máy đo không nhiễu. |
| [49ecd08](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/49ecd083f35bd6e2b533ee4a9551b513435d4695) | Before kiểm tra `!=` trong while rồi `==` trong if. After dùng một phép `==` mỗi lần thử, lùi `matched` qua LPS nếu lệch. | Giữ invariant và reset LPS khi match để có overlap. Cả hai O(n+m+occ); cận 2n cho so sánh search của After, không gồm LPS. [Test](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/1b7f88d3669383fbe77a13d6d6044244889d9fe9). |
| [1b7f88d](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/1b7f88d3669383fbe77a13d6d6044244889d9fe9) | Thêm bộ đếm comparisons/fallbacks bằng nhánh template riêng; runner đo bản không đếm. | Đếm biểu thức source, không đếm CPU instructions. Differential và validator kiểm tra output và cận; [kết quả](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/c67edccb7bfb04d087bb7dc070dd699ec0c0c655) không bảo đảm mọi input nhanh hơn. |
| [7e71d77](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/7e71d77f782aa83a3f25609c26595479e29bf757) | Oracle chưa chặn pattern rỗng; byte offset ép sang int có thể tràn. Thêm guard và checkedByteOffset ném overflow_error khi vượt INT_MAX. | Test biên INT_MAX và INT_MAX+1, oracle overlap. Không cấp phát text nhiều GiB; baseline int giữ nguyên. Chi phí guard O(1). |
| [ab9a326](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/ab9a326a3d8d9c7d56758d4aeee5515848e4384d), [c337e33](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/c337e3378f2dde61fbdcda3c448377bc7290cd5f) | Thêm audit tính lại fingerprint, oracle, counters và thống kê nhóm; kiểm tra cả pattern hex. Sửa định dạng hash của helper khi đối chiếu. | 715 fingerprint, lỗi cuối 0. Dùng lại generator dự án nên không phải generator độc lập; không chạy lại timing. |

## Đọc hai vòng tìm kiếm

Before tại `src/symbol_search.cpp`:

```cpp
while (matched > 0 && text[index] != pattern[matched]) {
    matched = lps[matched - 1];
}
if (text[index] == pattern[matched]) ++matched;
```

After tại `src/student_kmp.cpp`:

```cpp
for (;;) {
    if (text[index] == pattern[matched]) {
        ++matched;
        break;
    }
    if (matched == 0) break;
    matched = lps[matched - 1];
}
```

Đoạn After lược dòng tăng counter để dễ đọc. Khi matched > 0 và cặp bằng nhau, Before kiểm tra ở while rồi ở if. After chỉ kiểm tra một lần cho mỗi lần thử. Cả hai ghi `index + 1 - matched` khi đủ pattern rồi đặt `matched = lps[matched - 1]`. LPS giữ suffix hợp lệ nên không bỏ sót overlap. Mỗi fallback giảm matched, mỗi lần tăng gắn với một symbol: tối đa n fallback, tối đa 2n so sánh search của After. Dựng LPS tính riêng O(m); tổng O(n+m+occ), bộ nhớ phụ O(m), output O(occ).

## Đọc hai sửa lỗi biên

Oracle thêm `if (input.pattern.empty() || input.pattern.size() > input.text.size()) return matches;` trước vòng `std::search` để đúng contract. Rabin–Karp đổi `static_cast<int>(start)` thành `checkedByteOffset(start)`; helper kiểm tra INT_MAX và ném `overflow_error` nếu vượt. Mỗi guard O(1). Test biên gọi helper trực tiếp, chưa cấp phát text nhiều GiB. [Test](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/blob/7e71d77f782aa83a3f25609c26595479e29bf757/tests/week3_audit_edge_tests.cpp).
