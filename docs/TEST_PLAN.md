# Kế hoạch kiểm thử

**Ngày:** 10/12/2026<br>
**Trạng thái:** Kế hoạch; chưa có test nào được chạy

## Cổng kiểm thử baseline

Giảng viên đã chỉ đạo kế thừa source nhóm trước nhưng repository chưa xác định được. Không có baseline test command hoặc test suite để chạy và lưu output. Không coi 17 tests trong brief là số test đã kiểm tra; xem [BASELINE_AUDIT.md](BASELINE_AUDIT.md). Kế hoạch bên dưới là đề xuất của project cá nhân, chưa chạy và chưa thay thế test gốc.

## Quy ước cho kết quả kỳ vọng

Chỉ số là byte offset zero-based; kết quả sắp tăng dần; match chồng lấn được giữ. Mẫu rỗng dự kiến trả mọi ranh giới [0..n], chờ xác nhận giảng viên. Mỗi test đối chiếu KMP và Rabin-Karp với Naive Search, trừ property test chỉ kiểm tra prefix function.

## Kiểm thử ví dụ cố định

| Nhóm | Văn bản T | Mẫu P | Kết quả dự kiến | Mục đích |
|---|---|---|---|---|
| Khớp bình thường | ABABDABACDABABCABAB | ABABCABAB | [10] | Có nhiều lần lệch tiền tố trước khi khớp. |
| Không khớp | abcdef | gh | [] | Không có match. |
| Nhiều match | ABCABCABC | ABC | [0, 3, 6] | Thu thập mọi vị trí. |
| Match chồng lấn | aaaaa | aaa | [0, 1, 2] | Không bỏ qua overlap. |
| Văn bản rỗng | chuỗi rỗng | a | [] | Không có cửa sổ hợp lệ. |
| Mẫu rỗng | abc | chuỗi rỗng | [0, 1, 2, 3] | Quy ước thiết kế đang chờ xác nhận. |
| Mẫu một byte | banana | n | [2, 4] | Kiểm tra trạng thái nhỏ. |
| Mẫu dài hơn văn bản | ab | aba | [] | Không truy cập ngoài biên. |
| Lặp ký tự | aaaaa | aaaa | [0, 1] | Prefix lặp và overlap. |
| Toàn ký tự giống nhau | aaaaa | a | [0, 1, 2, 3, 4] | Nhiều match dày đặc. |
| Trace 6 byte | abacababcabacab | abacab | [0, 9] | Đối chiếu worksheet và tham khảo. |

## Oracle độc lập và kiểm thử ngẫu nhiên

- Viết Naive Search riêng bằng cách thử từng start position; không gọi KMP hay dùng bảng pi trong oracle.
- Mục tiêu là 10.000 cặp T/P sinh bằng PRNG chuẩn C++ với seed 0x4B4D505F32303236.
- Độ dài T chọn trong [0, 500], độ dài P trong [0, 200], ký tự lấy đều từ alphabet {a,b,c,d}. Có thể có pattern dài hơn text và mẫu rỗng.
- So sánh nguyên vector vị trí KMP == Naive == Rabin-Karp; nếu có sai khác, dừng ở case đầu tiên, in seed, T, P và ba vector.
- Kết quả Tuần 1: chưa chạy, 0 case đã thực thi. Mục tiêu 10.000 không phải số test đã hoàn thành.
- Báo cáo cuối phải ghi số case thực chạy và mismatch thực tế; chỉ ghi 0 mismatch khi log xác nhận.

## Property test cho prefix function

- Sinh 10.000 mẫu có độ dài 0..200 byte, cùng alphabet {a,b,c,d}, bằng seed 0x50495F50524F5031.
- Với từng mẫu, kiểm tra pi có độ dài bằng pattern, pi[0] = 0 khi mẫu không rỗng, và 0 <= pi[i] <= i.
- Với mọi i, đặt b = pi[i]. Khi b > 0, cạnh failure kế tiếp là pi[b-1] và phải nhỏ hơn b. Lặp cho đến 0; kiểm tra chuỗi kết thúc ở 0.
- Kiểm tra bổ sung bằng brute force với mẫu ngắn để xác nhận mỗi pi[i] là border dài nhất; đây là oracle khác cho bảng pi.
- Báo số mẫu, chiều dài lớn nhất đã sinh và số vi phạm thực tế.

## Va chạm Rabin-Karp

- Dùng test seam nội bộ để ép fingerprint của hai cửa sổ khác nội dung thành cùng một giá trị.
- Khẳng định ứng viên có cùng hash nhưng khác byte không được đưa vào output.
- Khẳng định cửa sổ cùng hash và cùng nội dung vẫn được đưa vào output.
- Khẳng định hash candidate bằng số match thật cộng số false collision; đếm symbol comparisons riêng cho bước xác minh.
- Kiểm tra case có một true match và case có nhiều true matches để không bỏ sót chi phí xác minh O(m * occ); case cố định false collision để xác nhận candidate đó cũng trả tối đa m symbol comparisons và không xuất kết quả giả.
- So sánh toàn bộ output sau test với Naive Search. Không cần chờ xác suất tạo va chạm 64-bit ngẫu nhiên. Các bộ đếm là chẩn đoán riêng, không dùng timing có instrumentation làm số đo benchmark.

## Họ adversarial và quy mô lớn

- T = a^(n-1)b, P = a^(m-1)b: các cửa sổ trước match cuối cùng khớp phần lớn tiền tố rồi lệch. So sánh số phép so sánh nếu có instrument và thời gian.
- T = a^n, P = a^m: pattern không khớp nhưng tiền tố lặp dài; trường hợp điển hình để quan sát Naive xấu.
- T = a^n, P = a^m với cùng ký tự: nhiều match chồng lấn, kiểm tra output count = n-m+1.
- Chạy bản lớn với n = 1 MiB và m trong {32, 128, 512}; trước khi đo, xác nhận kết quả KMP bằng Naive trên kích thước nhỏ hơn hoặc dùng oracle đếm/fixture đã kiểm tra.
- Các test lớn chưa chạy; không đưa kết quả hiệu năng giả vào báo cáo.

## Cách thực hiện và lưu bằng chứng

Khi có compiler, tạo test executable nhỏ không cần framework ngoài. Mỗi nhóm test có tên, input cố định hoặc seed, expected output và lỗi có thể đọc được. Lưu lệnh build/run cùng phiên bản compiler, stdout/stderr và tổng số case. CSV benchmark tách khỏi output kiểm thử correctness.
