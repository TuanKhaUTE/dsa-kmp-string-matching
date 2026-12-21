# Khai báo AI Week 3 — bản nháp

**Bản nháp lịch sử.** Khai báo dùng cho portal nằm tại [WEEK3_AI_DECLARATION.txt](../../../WEEK3_AI_DECLARATION.txt).

- Công cụ: Codex / ChatGPT; ngày 17–20/12/2026 theo lịch sử và log.
- Yêu cầu: mở rộng symbol, lập và chạy research, tối ưu KMP, kiểm thử, audit và chuẩn bị hồ sơ.
- Output: Codex hỗ trợ thiết kế API, viết kernel và test, generator, runner, validator, triển khai After, phân tích CSV và soạn tài liệu. Baseline và attribution được giữ riêng.
- Điều chỉnh: làm rõ 100 bản chèn mỗi input, phân biệt median speedup với giảm runtime, source comparisons với lệnh CPU. Audit sửa oracle pattern rỗng và kiểm tra offset vượt INT_MAX; sửa định dạng hash của helper.
- Kiểm chứng: công cụ chạy regression, differential, LPS properties, collision và tính lại thống kê/fingerprint. ASan/UBSan chưa chạy vì thiếu runtime. Xem [log](../../../AI_USAGE_LOG.md) và [audit](PHASE4_AUDIT.md).
- Phần cá nhân: em cần đọc và xác nhận khai báo, tự làm teach-back, reflection và ghi giờ thực tế. Chưa có xác nhận human verification.
