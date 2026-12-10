# Trace tham khảo - không phải bằng chứng viết tay của sinh viên

**Pattern P:** abacab<br>
**Text T:** abacababcabacab<br>
**Quy ước:** zero-based byte offset

## Prefix function

| i | P[i] | Lý do ngắn | pi[i] |
|---:|:---:|---|---:|
| 0 | a | Prefix không rỗng chưa có | 0 |
| 1 | b | “ab” không có border proper | 0 |
| 2 | a | “a” vừa là prefix vừa là suffix của “aba” | 1 |
| 3 | c | Không có border proper cho “abac” | 0 |
| 4 | a | “a” là border của “abaca” | 1 |
| 5 | b | “ab” là border của “abacab” | 2 |

pi = [0, 0, 1, 0, 1, 2].

## Scan KMP

| i | T[i] | j trước | fallback | phép so sánh cuối | j sau | output |
|---:|:---:|---:|---|---|---:|---|
| 0 | a | 0 | không | P[0]=a, khớp | 1 | - |
| 1 | b | 1 | không | P[1]=b, khớp | 2 | - |
| 2 | a | 2 | không | P[2]=a, khớp | 3 | - |
| 3 | c | 3 | không | P[3]=c, khớp | 4 | - |
| 4 | a | 4 | không | P[4]=a, khớp | 5 | - |
| 5 | b | 5 | không | P[5]=b, khớp đủ mẫu | 2 | 0 |
| 6 | a | 2 | không | P[2]=a, khớp | 3 | - |
| 7 | b | 3 | 1 | P[3]=c lệch; j=pi[2]=1; P[1]=b khớp | 2 | - |
| 8 | c | 2 | 0 | P[2]=a lệch; j=pi[1]=0; P[0]=a cũng lệch | 0 | - |
| 9 | a | 0 | không | P[0]=a, khớp | 1 | - |
| 10 | b | 1 | không | P[1]=b, khớp | 2 | - |
| 11 | a | 2 | không | P[2]=a, khớp | 3 | - |
| 12 | c | 3 | không | P[3]=c, khớp | 4 | - |
| 13 | a | 4 | không | P[4]=a, khớp | 5 | - |
| 14 | b | 5 | không | P[5]=b, khớp đủ mẫu | 2 | 9 |

Output tham khảo: [0, 9]. Sau match tại 0, KMP giữ j=pi[5]=2; tại i=7, trạng thái 3 rơi về 1 và tiếp tục trên cùng byte b. Điều này tránh quay lại trong text mà không bỏ sót match.

## Ví dụ riêng về overlap

- T = aaaaa
- P = aaa
- Kết quả tham khảo: [0, 1, 2]

Tài liệu này do AI soạn để đối chiếu thuật toán, không phải bằng chứng viết tay. Sinh viên đã cung cấp ảnh trace riêng trong [hand_trace_page_1.webp](hand_trace_page_1.webp) và [hand_trace_page_2.webp](hand_trace_page_2.webp); các ảnh được làm theo hướng dẫn ChatGPT và AI review. Oral defense và independent teach-back vẫn chờ.
