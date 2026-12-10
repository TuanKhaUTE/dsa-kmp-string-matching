# DSA Final Project: KMP String Matching

**Giai đoạn:** Tuần 1 - tìm hiểu và lập kế hoạch<br>
**Sinh viên:** Trần Tuấn Kha (23110028)<br>
**Giảng viên:** Huỳnh Xuân Phụng<br>
**Ngày cập nhật:** 10/12/2026

Theo chỉ đạo của giảng viên ngày 10/12/2026 (email được sinh viên trích dẫn), đồ án sẽ tiếp tục từ source code của nhóm vòng trước. Chưa tìm được đúng repository của nhóm MSSV 25110018 và 25110017, nên chưa clone, kiểm tra source hoặc xác định ngôn ngữ/API. Không dùng repository tương tự thay thế. Chi tiết nằm trong [baseline audit](docs/BASELINE_AUDIT.md).

## Trạng thái

Tại thời điểm tiếp nhận, `main` có 12 commit tài liệu của project riêng này và được giữ nguyên; nhánh backup local `backup/pre-baseline-audit-2026-12-10` trỏ về commit `62f3796`. Chưa có source baseline được xác minh, nên không biết số commit/test gốc và chưa chạy test baseline. Benchmark chưa chạy. Sinh viên đã cung cấp hai ảnh hand trace viết tay theo hướng dẫn ChatGPT; ChatGPT đã review kết quả. Việc này chưa thay cho independent teach-back hoặc oral defense.

Ảnh gốc được giữ nguyên: [Hand trace page 1](docs/evidence/week-1/hand_trace_page_1.webp) và [Hand trace page 2](docs/evidence/week-1/hand_trace_page_2.webp). Trước khi đổi visibility, quét 16 commit lịch sử không thấy mẫu credentials, nhưng history có student IDs của nhóm vòng trước. Repository vẫn private cho tới khi việc công khai các định danh đó được cho phép hoặc có kế hoạch xử lý history được duyệt.

## Tài liệu

- [Yêu cầu dự án](docs/PROJECT_REQUIREMENTS.md)
- [Kiểm toán baseline kế thừa](docs/BASELINE_AUDIT.md)
- [Kế hoạch bốn tuần](docs/PROJECT_PLAN.md)
- [Thiết kế thuật toán](docs/ALGORITHM_DESIGN.md)
- [Kế hoạch kiểm thử](docs/TEST_PLAN.md)
- [Kế hoạch benchmark](docs/BENCHMARK_PLAN.md)
- [Đối chiếu syllabus](docs/SYLLABUS_MAPPING.md)
- [Checklist rubric](docs/RUBRIC_CHECKLIST.md)
- [Quyết định thiết kế](docs/DECISIONS.md)
- [Báo cáo Tuần 1 dạng Markdown để nhập portal](docs/reports/week-1/REPORT.md)
- [Báo cáo Tuần 1 dạng Word](DSA_Week1_ProgressReport_KMP.docx)
- [Worksheet trace trống](docs/evidence/week-1/TRACE_WORKSHEET.md)
- [Hand trace page 1](docs/evidence/week-1/hand_trace_page_1.webp)
- [Hand trace page 2](docs/evidence/week-1/hand_trace_page_2.webp)

Repository GitHub riêng tư: [TuanKhaUTE/dsa-kmp-string-matching](https://github.com/TuanKhaUTE/dsa-kmp-string-matching). `origin` đã cấu hình, nhánh `main` đã push và remote HEAD được xác minh khớp local sau mỗi lần push. Tài khoản GitHub là `TuanKhaUTE`.

## Công nghệ dự kiến

Ngôn ngữ, compiler, thư viện và cấu trúc sẽ theo baseline sau khi tìm đúng repo. C++17 và thư viện chuẩn trong bản thiết kế hiện là giả định, chưa được xác nhận từ code vòng trước.

## Build/run

Chưa có source baseline, lệnh build/run hay test command nào được kiểm chứng. Không bắt đầu triển khai Week 2 cho tới khi nhận và audit đúng repo nguồn.
