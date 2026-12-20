# Reflection Week 3 — bản nháp cần em sửa

Em thấy điểm khó là phân biệt số phép so sánh trong source với thời gian CPU thực sự chạy. After giảm so sánh lặp nhưng vẫn có 59 ca chậm hơn trong lượt đo. Em cần giải thích được vì sao kết quả này không mâu thuẫn với cận tuyến tính.

Khi đối chiếu nghiên cứu, em cần phân biệt 100 bản chèn trong mỗi input với số match thực tế, và 97/600 với claim 3/600 của bài báo. Việc tính lại median và kiểm tra oracle giúp phát hiện sai lệch trong cách diễn đạt. Hai lỗi biên ở oracle và offset nhắc em kiểm tra contract trước khi tin kết quả test.

Nếu làm lại, em muốn chuẩn bị test biên sớm hơn và đo thêm trên máy khác. **Em đọc, sửa theo trải nghiệm thật và xác nhận trước khi dùng.** Phần tự làm, giờ và kết quả teach-back chưa được xác nhận.
