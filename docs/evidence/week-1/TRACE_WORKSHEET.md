# Worksheet trace viết tay - Tuần 1

**Đây vẫn là worksheet trống để luyện tập thêm.** Sinh viên đã cung cấp hai trang trace viết tay riêng: [trang 1](hand_trace_page_1.webp) và [trang 2](hand_trace_page_2.webp). Hai trang đó được làm theo hướng dẫn ChatGPT và được AI review; chúng không xác nhận oral defense hay independent teach-back.

Sinh viên tự điền bằng bút trên giấy hoặc in trang này để viết tay, sau đó chụp/scan bản thật vào thư mục này. Không dùng bảng đã điền trong tài liệu tham khảo làm bằng chứng cá nhân.

## Dữ liệu

- Text T: abacababcabacab
- Pattern P: abacab
- Quy ước: chỉ số byte bắt đầu từ 0; phải tìm mọi match.

## Bảng prefix function - tự tính trước

| i | P[i] | pi[i] |
|---:|:---:|---:|
| 0 | a | |
| 1 | b | |
| 2 | a | |
| 3 | c | |
| 4 | a | |
| 5 | b | |

## Bảng mô phỏng KMP - tự điền

Ở cột fallback, ghi các giá trị j sau mỗi lần theo failure link. Nếu không fallback, ghi “không”.

| i | T[i] | j trước | fallback | phép so sánh cuối | j sau | vị trí match nếu có |
|---:|:---:|---:|---|---|---:|---|
| 0 | a | | | | | |
| 1 | b | | | | | |
| 2 | a | | | | | |
| 3 | c | | | | | |
| 4 | a | | | | | |
| 5 | b | | | | | |
| 6 | a | | | | | |
| 7 | b | | | | | |
| 8 | c | | | | | |
| 9 | a | | | | | |
| 10 | b | | | | | |
| 11 | a | | | | | |
| 12 | c | | | | | |
| 13 | a | | | | | |
| 14 | b | | | | | |

## Câu hỏi để sinh viên tự trả lời

1. Vì sao tại một mismatch KMP không quay con trỏ text về đầu cửa sổ cũ?
2. Ở i = 7, failure link nào giữ lại được một phần prefix?
3. Sau khi tìm xong một pattern, vì sao j không được đặt về 0?
4. Các vị trí bắt đầu nào khớp?

**Ảnh/scan do sinh viên cung cấp:** xem hai liên kết ở đầu tài liệu. Worksheet này vẫn để trống và không phải bản chụp evidence.
