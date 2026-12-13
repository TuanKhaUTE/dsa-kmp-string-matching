# Week 2 work log — Phase 1

**Ngày ghi:** 12/12/2026<br>
**Deadline Week 2 theo brief sinh viên cung cấp:** 18/12/2026

| Date | Task | Actual student time | AI/tool execution time | Evidence / commit | Notes |
|---|---|---|---|---|---|
| 2026-12-12 | Xác minh remote, đọc rubric/tài liệu và chạy baseline trước thay đổi | Chưa được sinh viên cung cấp; không ước lượng | Không đo tổng thời gian riêng | [Pre-change validation](../../evidence/week-2/pre-change-validation-2026-12-12.txt) | GitHub API read-only báo Public; fetch main khớp local tại `0b077ae` trước thay đổi. Baseline 17/17 và benchmark-validation 5/5. |
| 2026-12-12 | Viết tests trước, triển khai Rabin-Karp, thêm test cố định/differential/LPS, viết build script và complexity draft | Chưa được sinh viên cung cấp; không ước lượng | Một lượt build+run core đo bởi tool runtime: 6.927 giây; lượt script cuối chạy cả ba suites đo bằng .NET Stopwatch: 7.937 giây; không đo tổng phiên | [Core validation](../../evidence/week-2/core-validation-2026-12-12.txt); `src/rabin_karp.cpp`; [complexity draft](COMPLEXITY_ANALYSIS.md); code commit [`64cd4a1`](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/64cd4a1476b871c08f34782a49d5d65f5f468676) | Lần compile test-first đầu tiên link nhầm hai chương trình có `main`, linker báo multiple definition; đã tách original test executable khỏi core executable; lần compile đỏ tiếp theo xác nhận thiếu RK, sau đó test xanh. ASan/UBSan link libraries không có trong toolchain. |

Thời gian agent/tool không được cộng vào 8 giờ làm việc của sinh viên. Sinh viên cần tự ghi actual time của mình và xác nhận nội dung báo cáo. Không có bằng chứng sinh viên đã làm teach-back, independent review hoặc bảo vệ trong phiên này.
