# Reflection Week 3 — bản nháp cần em sửa

**Bản nháp lịch sử.** Xem [reflection Week 3](REFLECTION.md) và xác nhận của sinh viên trong báo cáo chính thức.

Em bất ngờ khi Naive nhanh hơn KMP ở 503/600 input theo median. Với dữ liệu ngẫu nhiên, Naive thường gặp mismatch sớm nên ít phải so sánh. KMP có chi phí dựng LPS và xử lý nhánh; lợi thế về cận tệ nhất không quyết định thời gian của từng input.

Kết quả 97/600 khác 3/600 trong bài báo. Em cần phân biệt cách sinh dữ liệu, thứ tự đo, cách tổng hợp và chi phí cấp phát output. Những khác biệt này có thể ảnh hưởng kết quả, nhưng thí nghiệm chưa tách riêng từng yếu tố để kết luận nguyên nhân.

Em thấy điểm khó là phân biệt số phép so sánh trong source với thời gian CPU thực sự chạy. After giảm so sánh lặp nhưng vẫn có 59 ca chậm hơn trong lượt đo. Em cần giải thích được vì sao kết quả này không mâu thuẫn với cận tuyến tính.

Khi đối chiếu nghiên cứu, em cần phân biệt 100 bản chèn trong mỗi input với số match thực tế, và 97/600 với claim 3/600 của bài báo. Việc tính lại median và kiểm tra oracle giúp phát hiện sai lệch trong cách diễn đạt. Hai lỗi biên ở oracle và offset nhắc em kiểm tra contract trước khi tin kết quả test.

Nếu làm lại, em muốn chuẩn bị test biên sớm hơn và đo thêm trên máy khác. **Em đọc, sửa theo trải nghiệm thật và xác nhận trước khi dùng.** Phần tự làm, giờ và kết quả teach-back chưa được xác nhận.

Sau tối ưu, 59/622 ca chậm hơn theo ngưỡng 2%. Giảm phép so sánh ở source chưa chắc giảm lệnh CPU: compiler có thể đã tối ưu Before, còn nhánh và cấp phát ảnh hưởng thời gian. Em chưa có dữ liệu profiling để xác định nguyên nhân từng ca. Week 4 em có thể kiểm tra sanitizer khi có runtime và đo thêm trên môi trường khác nếu được phép.
