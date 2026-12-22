# Reflection Week 3

Điểm đáng chú ý là Naive nhanh hơn KMP ở 503/600 input theo median. Với alphabet lớn, Naive có thể gặp mismatch ngay đầu cửa sổ. KMP có chi phí dựng LPS và xử lý nhánh. Khi prefix lặp dài, KMP có thể tận dụng thông tin đã khớp để tránh so lại.

Kết quả 97/600 của dự án khác claim 3/600 trong bài báo. Cách sinh dữ liệu, biểu diễn symbol, thứ tự đo và cách tổng hợp có khác biệt. Em chưa có phép đo tách riêng các yếu tố này. Vì vậy em chưa thể xác định một nguyên nhân duy nhất.

After giảm 7,552% phép so sánh ở mức source nhưng vẫn có 59/622 ca chậm hơn theo ngưỡng 2%. Compiler có thể đã tối ưu Before, còn nhánh và cấp phát output cũng ảnh hưởng thời gian. Em chưa có dữ liệu profiling để kết luận nguyên nhân từng ca.

Hai lỗi ở oracle với pattern rỗng và offset vượt INT_MAX nhắc em kiểm tra quy ước đầu vào và giới hạn kiểu dữ liệu. ASan/UBSan đã chạy trên Linux cho symbol và After, cả hai bộ test exit 0. Hướng kiểm tra tiếp theo là đo trên máy khác để xem kết quả có ổn định không.

Sinh viên xác nhận đã hoàn thành tự học, reflection và teach-back, có thể tự triển khai lại thuật toán theo yêu cầu GVHD. Nội dung trên được biên tập từ kết quả kỹ thuật với hỗ trợ của Codex. Giờ làm và kết quả oral defense chưa được cung cấp.
