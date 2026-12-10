# Kiểm toán baseline kế thừa - Tuần 1

**Ngày cập nhật:** 10/12/2026<br>
**Sinh viên tiếp nhận:** Trần Tuấn Kha - 23110028<br>
**Đề tài:** Knuth-Morris-Pratt String Matching

## Chỉ đạo của giảng viên

Theo nội dung email ngày 10/12/2026 do sinh viên cung cấp, thầy Huỳnh Xuân Phụng phản hồi: “Em tạo repo mới, clone bài 2 bạn kia về làm tiếp.” Chỉ đạo này xác nhận hướng kế thừa project của nhóm trước. AI chưa truy xuất được email gốc qua Gmail kết nối nên câu trích dẫn được ghi theo thông tin sinh viên cung cấp, chưa được kiểm tra độc lập.

## Kết quả tìm repository nguồn

Chưa tìm được repository có thể xác minh là đúng project KMP của hai sinh viên MSSV 25110018 và 25110017. Đã tìm trong tài liệu môn học cục bộ và Google Drive kết nối theo hai MSSV, KMP, Knuth-Morris-Pratt, prefix function và Final Project; tìm trong GitHub theo tên thuật toán và MSSV; kiểm tra các repository GitHub mà tài khoản kết nối có quyền truy cập; đồng thời tìm email theo câu chỉ đạo và MSSV. Không kết quả nào cung cấp URL nguồn có thể đối chiếu đúng thành viên.

Repository đích `TuanKhaUTE/dsa-kmp-string-matching` là repo riêng của sinh viên 23110028, không phải baseline. Tại thời điểm bắt đầu kiểm toán, `main`, `origin/main` và remote HEAD cùng ở `62f37961d51e243397b21a171cc94395de44d863`, với 12 commit đã có. Nhánh backup local `backup/pre-baseline-audit-2026-12-10` được tạo tại SHA này trước các thay đổi hiện tại.

**Kết luận:** Không clone hay nhập một repository KMP khác thay thế. Cần URL chính xác hoặc quyền truy cập repository nguồn trước khi tiếp nhận.

## Thông tin baseline có thể xác nhận

| Trường | Kết quả |
|---|---|
| Thành viên theo brief | MSSV 25110018 và 25110017; chưa đối chiếu với README/roster của repo nguồn |
| Đề tài theo brief | Knuth-Morris-Pratt String Matching; chưa xác minh trực tiếp trong repo nguồn |
| Repository URL | Chưa tìm thấy |
| Baseline commit SHA | Chưa xác định |
| Số commit nguồn | Chưa kiểm chứng; con số 39 trong brief chưa được xác nhận |
| Số test nguồn | Chưa kiểm chứng; con số 17 trong brief chưa được xác nhận |
| Ngôn ngữ, cấu trúc source, build instructions | Chưa xác định |
| Chức năng thực tế | Chưa thể kiểm tra source; không suy diễn từ tên đề tài |

## Test output thực tế

Không chạy test của baseline vì chưa có repository hoặc source code. Do đó không có lệnh test, stdout/stderr, số test pass/fail hay test output để lưu. Đây là trạng thái **chưa chạy**, không phải pass hoặc fail. Không tạo test output giả.

## Source tree và chức năng

Chưa có cây thư mục, README, mã nguồn, bộ kiểm thử, lịch sử commit hoặc build instructions của baseline để khảo sát. Không thể xác nhận prefix function, API, xử lý overlap, xử lý pattern rỗng, so sánh byte/ký tự, Rabin-Karp, benchmark hay bất kỳ chức năng nào khác.

## Đối chiếu với sáu yêu cầu Final Project

| Yêu cầu | Cần xác minh sau khi có nguồn | Kết quả baseline hiện tại |
|---|---|---|
| R1 - KMP và mọi match | Prefix function, trả mọi vị trí/overlap, complexity, oracle độc lập, số test | Chưa đánh giá; source/test chưa truy cập được |
| R2 - So sánh KMP với Naive | Input thường và adversarial, phép so sánh hoặc timing, phân tích | Chưa đánh giá; chưa có benchmark evidence |
| R3 - Rabin-Karp | Hash 64-bit/double hash, xác minh ký tự thật, va chạm, median >=5 lượt | Chưa đánh giá; chưa xem source hoặc dữ liệu |
| R4 - Prefix property tests | Mẫu tối đa 200, failure links giảm đến 0, seed/số case | Chưa đánh giá; không có bộ test để chạy |
| R5 - Nghiên cứu và tái lập | Hai nguồn, ghi chú đọc, protocol và kết quả định lượng | Chưa đánh giá; chưa có ghi chú sinh viên hay thực nghiệm baseline |
| R6 - Corpus thực tế/DNA | Khoảng 1 MB, ít nhất 5 độ dài mẫu, thời gian thực tế | Chưa đánh giá; không có chương trình hoặc số đo |

## Công việc kế thừa và công việc mới

- **Được kế thừa:** chỉ đạo của giảng viên về tiếp tục project nhóm trước, theo email được sinh viên trích dẫn.
- **Chưa kế thừa:** chưa nhập source, tests, commit, build script hay kết quả nào từ nhóm trước. 12 commit hiện có trên `main` là lịch sử tài liệu của project riêng của Trần Tuấn Kha, không phải commit của nhóm trước.
- **Công việc mới trong project cá nhân:** tìm và ghi nhận nguồn, lập audit này, cập nhật kế hoạch/report để phản ánh đúng blocker. Không sửa hay push vào repository gốc của nhóm trước.
- Khi có repo đúng: clone vào thư mục con riêng, lưu SHA gốc, giữ attribution và author/timestamp; tạo backup branch trước khi tích hợp; ưu tiên merge lịch sử gốc nếu cấu trúc phù hợp; không force-push và không đổi visibility.

## Kế hoạch Tuần 2-4

| Tuần | Phạm vi dự kiến, chỉ bắt đầu sau cổng kiểm tra |
|---|---|
| Week 2 | Nhận URL/quyền truy cập chính xác; clone baseline riêng; đọc README/source/tests/history/build; chạy lại test gốc và lưu output; lập ma trận chức năng R1-R6. Chưa bắt đầu triển khai tính năng mới. |
| Week 3 | Chỉ sau audit và xác nhận rubric: chọn phần thiếu, bổ sung test và hiện thực nhỏ theo ngôn ngữ/cấu trúc của baseline; giữ riêng commit kế thừa và commit của Kha. |
| Week 4 | Hoàn thiện benchmark/research/report, xác minh test/output và chuẩn bị bảo vệ theo mã thực tế. |

**Week 2 chưa bắt đầu.** Repository nguồn và khả năng chạy baseline tests là blocker hiện tại.
