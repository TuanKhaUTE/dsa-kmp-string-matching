# Phân tích benchmark Week 2 — Phase 3

**Ngày chạy:** 14/12/2026<br>
**Source commit:** `14fe399f1f1866e8c180733c60a20bea60c11bef`<br>
**Phạm vi:** 93 core cells; không gồm 600-case research reproduction.

## Phương pháp và môi trường

Em chạy cùng input cho KMP, Naive và Rabin–Karp. Mỗi thuật toán/cell có một warm-up và 9 lượt đo bằng `std::chrono::steady_clock`; thứ tự thuật toán xoay vòng. Search call gồm preprocessing và tạo vector kết quả; sinh input, oracle, checksum, ghi file và in kết quả nằm ngoài timer. Không bỏ outlier. Raw timings và metadata ở [`benchmark-full/`](../../evidence/week-2/benchmark-full/), regression output ở [`phase3-validation-2026-12-14.txt`](../../evidence/week-2/phase3-validation-2026-12-14.txt).

| Trường | Giá trị |
|---|---|
| Cells / measured timings | 93 / 2.511 (93 × 3 × 9) |
| Raw / summary / RK diagnostic rows | 2,511 / 279 / 93 |
| Compiler / flags | g++.exe (Rev7, Built by MSYS2 project) 16.2.0 / `-std=c++17 -O2 -Wall -Wextra` |
| Máy / hệ điều hành | 12th Gen Intel(R) Core(TM) i5-12450H / Microsoft Windows 10.0.26200 |
| Nguồn điện tại lượt chạy | AC online |
| Source commit đo benchmark | `14fe399f1f1866e8c180733c60a20bea60c11bef` |
| DNA corpus chung | 1 MiB; FNV-1a 64 `d14fdf4fe58ff048` |

Mỗi median được tính lại từ 9 raw samples. Input checksum là FNV-1a 64-bit để nhận diện input, không phải checksum mật mã. `std::uniform_int_distribution` có thể cho dãy khác giữa các thư viện chuẩn; manifest lưu seed và checksum của input thực tế để đối chiếu.

## Tóm tắt theo từng cell

KMP có median thấp hơn Naive ở **39** cells; Naive thấp hơn ở **54**; bằng nhau ở **0**. Thuật toán có median thấp nhất duy nhất là KMP ở **15**, Naive ở **37**, Rabin–Karp ở **41** cells; không có cell hòa.

| Family | Cells | KMP median của cell medians (ns) | Naive (ns) | Rabin–Karp (ns) |
|---|---:|---:|---:|---:|
| `random` | 48 | 135,500 | 87,700 | 169,900 |
| `near_worst_case` | 12 | 318,850 | 2,615,650 | 173,550 |
| `repeated_prefix_no_match` | 12 | 392,050 | 4,879,500 | 355,100 |
| `dense_output` | 16 | 569,550 | 1,394,100 | 1,543,400 |
| `dna` | 5 | 5,342,400 | 4,227,700 | 2,850,900 |

| Family | KMP nhanh hơn Naive | Naive nhanh hơn KMP | Bằng nhau |
|---|---:|---:|---:|
| `random` | 0 | 48 | 0 |
| `near_worst_case` | 12 | 0 | 0 |
| `repeated_prefix_no_match` | 12 | 0 | 0 |
| `dense_output` | 15 | 1 | 0 |
| `dna` | 0 | 5 | 0 |

Các median family là median của median từng cell, không phải phép đo tổng hợp một input đại diện. Hình dưới dùng trục log cho family để thể hiện độ chênh lệch; panel DNA tách riêng theo pattern length.

![Median benchmark theo family và DNA pattern length](../../evidence/week-2/benchmark-full/benchmark_analysis.png)

## Input adversarial và speedup quan sát

Speedup ở bảng là tỷ số median `Naive / KMP` hoặc `Naive / Rabin–Karp` theo từng cell; trên 1× nghĩa là thuật toán ở mẫu số nhanh hơn Naive.

| Family | KMP thắng Naive | Naive/KMP | Naive/Rabin–Karp |
|---|---:|---:|---:|
| `near_worst_case` | 12/12 | median 16.74×; range 3.12–90.39× | median 30.73×; range 5.57–111.58× |
| `repeated_prefix_no_match` | 12/12 | median 22.86×; range 4.80–94.84× | median 28.31×; range 5.67–109.72× |

Trong hai họ adversarial, KMP nhanh hơn Naive trên cả 24 cells. Ở họ near-worst-case, pattern dài có thể làm chi phí Naive tăng mạnh do mỗi vị trí thử so sánh tiền tố lặp dài trước mismatch cuối. Họ repeated-prefix/no-match cho cùng xu hướng vì Naive lặp lại nhiều phép so sánh; KMP giữ `i` và lùi trạng thái qua failure links. Đây là các input được cấu tạo cho mẫu hành vi đó, không đại diện mọi văn bản.

## Thay đổi theo kích thước trong random family

Các bảng dưới tổng hợp median theo từng trục tham số, giữ các tham số khác trong ma trận đã sinh. Chúng mô tả những input và máy chạy này; không tách riêng ảnh hưởng nhân quả hay đưa ra quy luật cho mọi implementation.

### Random family by text length n

| Text length n | KMP median (ns) | Naive median (ns) | RK median (ns) | KMP faster than Naive |
|---:|---:|---:|---:|---:|
| 1,000 | 1,750 | 700 | 1,300 | 0/12 |
| 16,000 | 20,050 | 13,700 | 20,000 | 0/12 |
| 256,000 | 346,100 | 247,500 | 333,900 | 0/12 |
| 1,000,000 | 1,374,200 | 969,350 | 1,295,200 | 0/12 |

### Random family by pattern length m

| Pattern length m | KMP median (ns) | Naive median (ns) | RK median (ns) | KMP faster than Naive |
|---:|---:|---:|---:|---:|
| 8 | 132,800 | 87,000 | 172,750 | 0/12 |
| 32 | 134,950 | 87,300 | 169,700 | 0/12 |
| 128 | 136,300 | 89,150 | 177,750 | 0/12 |
| 512 | 138,000 | 87,100 | 177,150 | 0/12 |

### Random family by alphabet size

| Alphabet size | KMP median (ns) | Naive median (ns) | RK median (ns) | KMP faster than Naive |
|---:|---:|---:|---:|---:|
| 4 | 531,650 | 441,100 | 172,650 | 0/16 |
| 26 | 173,250 | 126,950 | 169,800 | 0/16 |
| 256 | 113,400 | 69,750 | 170,900 | 0/16 |


Naive thường có median thấp hơn KMP trong random family (KMP không thắng ở 48/48 cells). Trên input ngẫu nhiên nhiều alphabet, nhiều start position thất bại sớm ở ký tự đầu; vòng lặp đơn giản của Naive tránh preprocessing prefix table. Với alphabet nhỏ, prefix trùng nhiều hơn nên median của Naive tăng rõ. Khi `n` tăng, thời gian mọi thuật toán tăng theo lượng text cần quét; thay đổi `m` trong random family nhỏ hơn hiệu ứng `n` trong các median nhóm này. Rabin–Karp phải hash cửa sổ và cập nhật rolling hash ở mọi vị trí, nên chi phí cố định có thể lớn hơn các mismatch sớm của Naive.

## DNA: năm pattern trên cùng corpus

Mọi dòng dưới dùng cùng text dài 1 MiB, cùng checksum corpus `d14fdf4fe58ff048`, với 5 pattern được chèn trước khi tạo cells. Generator test xác nhận mỗi pattern có mặt tại offset đã ghi; runner so output của ba thuật toán với Naive oracle trên toàn corpus. Pattern length 8 có thêm ngẫu nhiên 19 lần xuất hiện, tổng 20; các pattern còn lại mỗi pattern có một match trong lần chạy này.

| Pattern (bases) | m (bytes) | Insert offset | Matches | KMP median (ns) | Naive median (ns) | RK median (ns) | Pattern FNV-1a |
|---|---:|---:|---:|---:|---:|---:|---|
| `AATACATC` | 8 | 1,000 | 20 | 5,342,400 | 3,864,300 | 2,850,900 | `cbb5440f231bf35d` |
| `GCTTTCCTTTAAGGCG` | 16 | 100,000 | 1 | 5,797,800 | 4,423,000 | 2,973,400 | `55b011e1876c1b33` |
| `TCTGACTACCTGACCACCCCAGTGGTGCAGTT` | 32 | 250,000 | 1 | 5,264,400 | 4,227,700 | 2,790,900 | `cee89c89a27224c5` |
| `TACTATTCCGCCACCTTGGGACTGGCCCCCGAGTACGGCAGAGCGACACAGCCAGGACAGTAGT` | 64 | 500,000 | 1 | 5,773,100 | 4,811,500 | 2,995,500 | `e155f8be5e1a6ce5` |
| `TAACATTCCAATTATCGATGTAGGCGGTGAGGTTGGCTGATTAATGCTGTAACGACGGCAAGCGAAAGACCAACCCTGTTGAGCGTTATTCCCCACTTGTGAATGCGCCGGGGCGGCTAACGGTAGTT` | 128 | 900,000 | 1 | 5,188,400 | 4,147,200 | 2,651,900 | `885561ed1702a2bd` |

Thời gian KMP nằm trong khoảng **5,188,400–5,797,800 ns**, Naive **3,864,300–4,811,500 ns**, và Rabin–Karp **2,651,900–2,995,500 ns**. Scan 1 MiB chiếm phần lớn thời gian quan sát; đổi pattern length không tạo xu hướng tuyến tính rõ ở năm điểm này.

## Rabin–Karp diagnostics

Diagnostics được thu ở lượt riêng không instrument timing. Trên 93 cells có 5,091,397 hash candidates, 0 false collisions, 215,071,040 verification comparisons và 5,091,397 true matches. Không thấy false collision trong bộ input này; điều đó không loại bỏ khả năng collision ở input/hash khác.

| Family | Candidates | False collisions | Verification comparisons | True matches |
|---|---:|---:|---:|---:|
| `random` | 21 | 0 | 168 | 21 |
| `near_worst_case` | 12 | 0 | 2,688 | 12 |
| `repeated_prefix_no_match` | 0 | 0 | 0 | 0 |
| `dense_output` | 5,091,340 | 0 | 215,067,784 | 5,091,340 |
| `dna` | 24 | 0 | 400 | 24 |

Dense output tạo 5,091,340 true matches và 215,067,784 byte comparisons trong verifier. Mỗi match được so đủ `m` bytes; do đó Rabin–Karp vẫn trả chi phí xác minh `O(m·occ)` khi output dày, cộng scan/hash và tạo output. Trong ma trận này verifier không gặp false candidate, nhưng complexity vẫn phải tính thêm `O(m·c)` khi có `c` false collisions.

## So với complexity draft

- KMP được dự kiến `O(n+m+occ)`. Trên near-worst và repeated-prefix, KMP thắng Naive ở toàn bộ cells; trong random, preprocessing/constant factors khiến KMP thua Naive dù cận tiệm cận của KMP tốt hơn ở worst case.
- Naive có worst-case `O(nm)`. Chênh lệch tăng lên ở các input adversarial dài và có prefix lặp; trên random nhiều mismatch đầu, phép so sánh đơn giản có thể rẻ hơn preprocessing KMP.
- Rabin–Karp có bound `O(n+m+m·occ+m·c)` cho implementation có byte-by-byte verification. Dense output làm `m·occ` đáng kể; hash base cố định 257 modulo `2^64` không tự bảo đảm expected-linear runtime.

Không thuật toán nào thắng mọi family: KMP có lợi trên các input tiền tố adversarial; Naive có hằng số nhỏ khi mismatch sớm; Rabin–Karp thấp nhất trong nhiều cell random/DNA ở lần chạy này nhưng trả chi phí verification cao ở output dày.

## Giới hạn

- Đây là một lần chạy trên một laptop Windows 10, Intel i5-12450H, GCC 16.2.0, AC online. Không cố định CPU frequency, nền hệ thống hoặc nhiệt độ; median chín lượt giảm ảnh hưởng một sample nhưng không loại nhiễu môi trường.
- Raw timings được giữ nguyên; không loại outlier. So sánh tuyệt đối phụ thuộc implementation baseline, compiler, build flags, phần cứng và sinh input.
- `std::uniform_int_distribution` không đảm bảo cùng dãy giữa các implementation thư viện chuẩn. Seed cộng input manifest checksums ghi rõ input thực tế; FNV-1a là checksum không mật mã.
- Core matrix có alphabet tối đa 256. Research reproduction 600 cases, alphabet 320 với `uint16_t`, và optimization experiments chưa chạy. Không suy kết quả này sang research paper hay tuyên bố thuật toán luôn nhanh hơn.
