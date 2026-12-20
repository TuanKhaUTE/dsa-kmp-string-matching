# Week 3 Phase 2 — Phân tích nghiên cứu

Nguồn số liệu là [raw](../../evidence/week-3/research-full/raw.csv), [summary](../../evidence/week-3/research-full/summary.csv), [manifest](../../evidence/week-3/research-full/manifest.csv), [diagnostics](../../evidence/week-3/research-full/diagnostics.csv) và [metadata](../../evidence/week-3/research-full/metadata.json).

## Kết quả chính

Theo median 9 lượt, KMP nhanh hơn Naive ở **97/600** case. Theo mean 9 lượt, con số là **103/600**. Nếu lấy mean của 10 input trong mỗi tổ hợp, KMP nhanh hơn ở **5/60** tổ hợp. Bài Amir et al. (2024) báo 3/600 cho exact matching và trình bày trung bình theo 10 test mỗi tổ hợp. Số đếm của lần chạy này không tái lập đúng claim 3/600. Cách tổng hợp theo tổ hợp cũng có đơn vị khác 600 case.

| Nhanh nhất theo median | Số case |
|---|---:|
| kmp | 63 |
| naive | 174 |
| rabin_karp | 363 |
| tie | 0 |

Mỗi input được chèn 100 bản pattern. Manifest cho thấy cả 600 input đều có đúng 100 match theo oracle; dữ liệu khác có thể có match tự nhiên hoặc overlap.

## Theo alphabet

Tỷ số là thời gian Naive / KMP. Giá trị trên 1 nghĩa là KMP nhanh hơn.

| Alphabet | KMP thắng Naive / 60 | Median tỷ số | Nhanh nhất KMP / Naive / RK |
|---:|---:|---:|---|
| 2 | 29 | 0.998 | 0 / 0 / 60 (hòa 0) |
| 4 | 1 | 0.822 | 0 / 0 / 60 (hòa 0) |
| 6 | 0 | 0.783 | 0 / 0 / 60 (hòa 0) |
| 8 | 1 | 0.790 | 0 / 0 / 60 (hòa 0) |
| 10 | 1 | 0.778 | 0 / 0 / 60 (hòa 0) |
| 20 | 1 | 0.854 | 0 / 0 / 60 (hòa 0) |
| 40 | 3 | 0.928 | 2 / 55 / 3 (hòa 0) |
| 80 | 10 | 0.967 | 10 / 50 / 0 (hòa 0) |
| 160 | 19 | 0.987 | 19 / 41 / 0 (hòa 0) |
| 320 | 32 | 1.001 | 32 / 28 / 0 (hòa 0) |

## Theo độ dài pattern

| m | KMP thắng Naive / 100 | Median tỷ số |
|---:|---:|---:|
| 32 | 12 | 0.883 |
| 64 | 11 | 0.913 |
| 128 | 9 | 0.895 |
| 256 | 13 | 0.900 |
| 512 | 18 | 0.896 |
| 1024 | 34 | 0.945 |

![Tỷ số median Naive/KMP theo tổ hợp](../../evidence/week-3/research-full/ratios.svg)

## Trường hợp đáng chú ý

- Tỷ số thấp nhất 0.638 ở case 532 (m=1024, alphabet=8), cao nhất 1.199 ở case 96 (m=32, alphabet=320). Có 115 case cách tỷ số 1 dưới 0,02. Chênh lệch nhỏ có thể nhạy với nhiễu thời gian.
- Số match thực tế từ 100 đến 100. RK ghi nhận 1 false collisions và 20,160,003 phép so sánh symbol khi xác minh.
- KMP giữ prefix qua LPS nên có cận tuyến tính, nhưng có chi phí điều khiển và dựng LPS. Naive thường dừng sớm khi alphabet lớn. RK cập nhật hash mỗi cửa sổ và xác minh candidate, chi phí phụ thuộc số match và collision.
- Máy, compiler, biểu diễn 16 bit, cách sinh input, implementation và cách đo đều khác bài báo. Bài báo đo Naive trước KMP, reserve output trước timer. Lần này xoay thứ tự, tính cấp phát output và preprocessing trong timer. Chưa thể quy riêng chênh lệch cho một nguyên nhân.
- Đây là tái lập có điều chỉnh. Kết quả không chứng minh thứ hạng trên mọi máy hoặc mọi input. Không đo optimization Phase 3.
- False collision xuất hiện ở case 7 (1). Verifier đã loại candidate sai và cả ba thuật toán vẫn khớp oracle.

## Nguồn và phương pháp

[Amir et al. (2024)](https://doi.org/10.1007/s42979-024-02679-7) · [Protocol](RESEARCH_PROTOCOL.md).
