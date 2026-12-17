# Week 3 — Phase 1: tìm kiếm theo symbol

Ngày 17/12/2026 UTC. Phạm vi gồm kernel và kiểm thử. Chưa chạy 600 research cases, benchmark mới hay thí nghiệm tối ưu.

## Thiết kế và thay đổi

Em giữ nguyên API byte và mã kế thừa trong `baseline/`. API riêng ở `include/symbol_search.h` dùng `uint16_t` cho từng symbol, nên các giá trị 0–319 được lưu trực tiếp. API chấp nhận cả miền 0–65535. Vị trí trả về là chỉ số symbol 0-based kiểu `size_t`, tăng dần và giữ overlap. Pattern rỗng hoặc dài hơn text trả danh sách rỗng.

| File | Thay đổi kỹ thuật |
|---|---|
| `src/symbol_search.cpp` | Thêm LPS/KMP, Naive và Rabin–Karp trên symbol. Các thuật toán so sánh trực tiếp giá trị 16 bit. |
| `tests/week3_symbol_tests.cpp` | Kiểm tra kết quả cố định, alphabet 320, overlap, prefix lặp, hash collision và differential với oracle độc lập. |
| `tools/week3/validate_phase1.ps1` | Build C++17 và chạy suite, dừng khi compiler hoặc test trả lỗi. |

### Invariant và chi phí

- LPS giữ `border` là độ dài prefix proper đang xét. Khi không khớp, `lps[border-1]` giảm độ dài và giữ một border hợp lệ. Sau bước tăng hoặc giữ 0, `lps[index]` là border proper dài nhất của prefix kết thúc tại `index`.
- KMP giữ `matched` symbol đầu của pattern bằng suffix đã đọc. Fallback giữ suffix tương ứng; sau match, dùng LPS để tiếp tục tìm overlap. Tổng số lần tăng và giảm `matched` bị chặn bởi số symbol đã đọc, nên thời gian là O(n+m+occ), bộ nhớ phụ O(m), output O(occ).
- Naive thử từng cửa sổ, tốn O((n-m+1)m) khi 0 < m ≤ n. Bộ nhớ phụ O(1), output O(occ).
- Rabin–Karp dùng base 65537, mã symbol cộng 1 và số học unsigned modulo 2^64. Hash ở mỗi bước biểu diễn đúng cửa sổ hiện tại trong modulo này. Khi hash bằng nhau, code so từng symbol trước khi ghi vị trí. Với c false collisions, cận O(n+m+m·occ+m·c), bộ nhớ phụ O(1), output O(occ).

## Kiểm thử và giới hạn

Transcript thực tế ở [phase1-validation-2026-12-17.txt](../../evidence/week-3/phase1-validation-2026-12-17.txt), nguồn `86b3e6500bf7770c797b6a35bec7e7ee1581ee79`, G++ 16.2.0 C++17. Bộ test chạy 20.000 differential cases và 10.000 LPS patterns dài 0–200, seed `0x5745454b33504831`. Oracle search dùng `std::search` trong test, oracle LPS xét các border bằng so sánh trực tiếp.

Collision cố định dùng hai dãy có hiệu polynomial `(base-1)^4 = 2^64`, nên hash bằng nhau modulo 2^64. Test xác nhận hash bằng nhau và kết quả tìm kiếm vẫn loại cửa sổ sai. Có thêm dữ liệu symbol 255, 256, 319 và 65535, input rỗng, pattern dài, overlap và repeated-prefix.

Đây là kiểm thử correctness do công cụ chạy. Chưa có kết quả timing, claim của paper hay xác minh độc lập của sinh viên cho Phase 1.

## Đối chiếu rubric 3.2

| Mục | Bằng chứng hiện có | Còn thiếu |
|---|---|---|
| A1 | Commit kernel, test và transcript có UTC | Giờ làm thực tế chờ em xác nhận |
| A2 | Invariant và ví dụ kiểm thử trong source | Em tự giải thích và hand-trace symbol, trả lời check-in |
| A3 | [AI log](../../../AI_USAGE_LOG.md) ghi cách kiểm tra output | Reflection và kiểm tra cá nhân chờ em |
| A4 | Project 17, String algorithms, prefix function và complexity | Đối chiếu wording với syllabus chính thức khi có |
| A5 | Có hướng dẫn chạy và evidence Phase 1 | Research, optimization và báo cáo các phase sau còn chờ |

## Việc tiếp theo

Phase 2–3 chưa triển khai. Cần chốt protocol và nguồn paper cho 600 cases, kiểm chứng claim định lượng, sau đó thiết kế thí nghiệm tối ưu before/after và phân tích thực nghiệm. Không dùng kết quả Week 2 làm số đo cho kernel mới.
