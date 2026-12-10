# Báo cáo tiến độ Final Project - Tuần 1

> **TRẠNG THÁI: BẢN NHÁP ĐỂ SINH VIÊN RÀ SOÁT.** Hai ảnh hand trace viết tay đã được sinh viên cung cấp sau khi làm theo hướng dẫn ChatGPT; kết quả được AI review. Independent teach-back, oral defense và xác minh syllabus còn chờ. Repository baseline chưa tìm thấy; không tự nhận đã clone hoặc chạy test gốc.

Tệp Markdown này là bản nội dung đầy đủ để nhập portal; báo cáo Word được cung cấp riêng dưới tên `DSA_Week1_ProgressReport_KMP.docx`. Nội dung portal gồm cả các trường khai báo AI ở mục 10.

## 1. Thông tin sinh viên và repository

| Trường | Nội dung |
|---|---|
| Họ tên | Trần Tuấn Kha |
| Mã số sinh viên | 23110028 |
| Môn | Data Structures & Algorithms |
| Đề tài | Knuth-Morris-Pratt String Matching |
| Hình thức | Cá nhân; brief cho biết đã được giảng viên chấp thuận |
| Giảng viên | Huỳnh Xuân Phụng |
| Hạn báo cáo Tuần 1 | 11/12/2026 (theo định dạng ngày/tháng/năm trong brief) |
| Thư mục local | D:\School\DSA\dsa-kmp-string-matching |
| Tài khoản GitHub đã xác nhận qua kết nối | TuanKhaUTE |
| Repository đích | [TuanKhaUTE/dsa-kmp-string-matching](https://github.com/TuanKhaUTE/dsa-kmp-string-matching) — private, nhánh `main`; đây là repo cá nhân, không phải repository nguồn của nhóm vòng trước. |

Khi bắt đầu tiếp nhận baseline, `main`, `origin/main` và remote HEAD cùng ở `62f37961d51e243397b21a171cc94395de44d863`; tại thời điểm đó có 12 commit tài liệu của project cá nhân. Nhánh backup local `backup/pre-baseline-audit-2026-12-10` giữ nguyên commit này. Repo vẫn private; visibility không thay đổi. Không có commit hoặc source nào từ nhóm trước được nhập.

Theo email ngày 10/12/2026 do em cung cấp, thầy Huỳnh Xuân Phụng chỉ đạo: “Em tạo repo mới, clone bài 2 bạn kia về làm tiếp.” Em và trợ lý AI đã tìm repository của hai bạn có MSSV 25110018 và 25110017 trong tài liệu truy cập được, Drive, GitHub và email kết nối nhưng chưa xác định được URL đúng. Vì vậy em chưa thể clone, xác minh baseline SHA, kiểm tra số commit/test hay chạy test. Chi tiết và giới hạn xác minh nằm trong [BASELINE_AUDIT.md](../../BASELINE_AUDIT.md).

## 2. Mục tiêu Tuần 1 và trạng thái thực tế

Trong tuần này, em tập trung tìm hiểu bài toán KMP và tiếp nhận chỉ đạo kế thừa source code vòng trước. Em đã làm hai trang hand trace theo hướng dẫn của ChatGPT, ghi prefix function, scan KMP, ví dụ overlap và độ phức tạp. ChatGPT đã kiểm tra kết quả; điều này chưa xác nhận em có thể giải thích độc lập trong teach-back hoặc oral defense. Em cũng cập nhật kế hoạch kiểm thử, benchmark, syllabus mapping và báo cáo. Repository nguồn chưa tìm thấy nên phần kiểm kê code/test vẫn để mở.

AI đã soạn tài liệu yêu cầu, thiết kế, kế hoạch kiểm tra/đo, syllabus mapping tạm, roadmap, worksheet trống và trace tham khảo. AI đã đọc rubric cục bộ và kiểm chứng thư mục hai nguồn nghiên cứu dự kiến. Sinh viên đã gửi hai ảnh viết tay; trợ lý AI đối chiếu kết quả với thuật toán. Phần giải thích độc lập của sinh viên chưa được kiểm tra.

Chưa hoàn thành: tìm đúng repository baseline; chạy test gốc; teach-back/oral defense; đối chiếu syllabus/mẫu chính thức; và mời giảng viên vào repo (chưa có GitHub username). Chưa có source baseline, test output, benchmark, corpus hay kết quả nghiên cứu do sinh viên tự tái lập.

### Kết quả tiếp nhận baseline

| Hạng mục | Trạng thái |
|---|---|
| Chỉ đạo | Theo email thầy Huỳnh Xuân Phụng ngày 10/12/2026 do em cung cấp: tạo repo mới và tiếp tục từ bài 2 của hai bạn trước. |
| Repository/commit nguồn | Chưa tìm thấy URL hoặc SHA có thể xác minh đúng nhóm MSSV 25110018, 25110017. |
| Con số trong brief | 17 test và 39 commit chưa được kiểm chứng; không ghi là kết quả thực tế. |
| Ngôn ngữ/cấu trúc/chức năng | Chưa xác định vì chưa có README hoặc source để đọc. |
| Test baseline | Chưa chạy; không có command/output để lưu. Đây không phải kết quả pass hoặc fail. |
| Quyết định | Chưa clone/import; không dùng repo KMP khác thay thế. Chi tiết: [BASELINE_AUDIT.md](../../BASELINE_AUDIT.md). |

## 3. Hiểu bài toán

Ta có một đoạn văn bản T và một mẫu P muốn tìm trong đó. Kết quả là các vị trí bắt đầu mà toàn bộ P khớp chính xác với một đoạn liên tiếp của T. Đồ án phải trả tất cả vị trí, kể cả khi hai lần khớp chồng lên nhau. Ví dụ T = aaaaa, P = aaa thì vị trí bắt đầu là 0, 1 và 2.

Brief yêu cầu sáu việc chính:

1. KMP tìm mọi match, kể cả overlap; kiểm tra với thuật toán độc lập; báo số case ngẫu nhiên và sai khác thật.
2. So sánh KMP với Naive Search trên dữ liệu thường và dữ liệu xấu, rồi giải thích nơi KMP thắng và nơi không thắng.
3. Cài Rabin-Karp bằng hash cuộn 64-bit hoặc double hash; kiểm tra ký tự thật để xử lý va chạm; đo cả ba thuật toán và báo median từ ít nhất 5 lượt mỗi cell.
4. Property test prefix function trên pattern tối đa 200 ký tự; các failure link phải giảm nghiêm ngặt tới 0.
5. Đọc nguồn KMP gốc và một bài thực nghiệm thực tế; tái lập một claim định lượng; xác minh/cite nguồn và ghi sai khác thư mục.
6. Dùng corpus thật khoảng 1 MB hoặc DNA-style; tìm ít nhất 5 pattern độ dài khác nhau và báo thời gian thực tế.

Các yêu cầu bổ sung gồm raw CSV, input edge/large/trace, giải thích độ phức tạp, Self-Explanation, hướng dẫn build/run, báo cáo, AI log và chuẩn bị bảo vệ. Chi tiết nằm trực tiếp trong [yêu cầu dự án](../../PROJECT_REQUIREMENTS.md).

## 4. Lựa chọn thuật toán và cấu trúc dữ liệu

Thiết kế thuật toán trong tài liệu hiện là tham chiếu, chưa đối chiếu với source nhóm trước. C++17, `string_view`, byte offset và API `vector<size_t>` là giả định cũ; em sẽ chỉ giữ chúng nếu phù hợp với baseline và yêu cầu môn.

- **KMP:** pi[i] là độ dài border proper dài nhất của P[0..i]. Khi mismatch ở trạng thái j, chuyển sang pi[j-1]. Con trỏ text không lùi. Pseudocode tham chiếu dùng cờ `matched` để không so sánh lặp lại cặp ký tự thành công sau vòng fallback. Chứng minh giới hạn phép so sánh nằm ngay dưới đây; cần đối chiếu cách cài với baseline trước khi áp dụng cho source thật.
- **Naive Search:** thử từng vị trí bắt đầu và so sánh từ đầu mẫu. Cách cài đơn giản, độc lập để làm oracle; worst case O(nm).
- **Rabin-Karp:** phương án tham chiếu cập nhật fingerprint cửa sổ bằng hash cuộn 64-bit. Hash bằng nhau chỉ tạo ứng viên; phải xác minh nội dung thật. Nếu có `occ` match thật và `c` false hash collisions, tổng work là O(n+m+m(occ+c)): xác minh match thật O(m*occ), collision giả O(m*c). Cần kiểm tra hash và API thực tế của baseline trước khi coi đây là thiết kế cuối.

Trong pseudocode KMP, mỗi mismatch ở vòng fallback làm j giảm ít nhất 1. Qua toàn bộ scan, j tăng không quá n lần, nên số fallback mismatch cũng không quá n. Với mỗi byte text còn nhiều nhất một so sánh cuối: so sánh khớp trong vòng lặp hoặc phép kiểm tra khi j = 0. Cờ `matched` ngăn tính lại phép so sánh thành công vừa làm thoát vòng lặp. Vì vậy scan có tối đa 2n phép so sánh; prefix function tốn O(m), còn ghi mọi vị trí tốn O(occ), tổng là O(n+m+occ). Dạng pseudocode cũ vừa thoát `while` khi hai ký tự bằng nhau vừa chạy `if` so sánh lại cặp đó, nên giới hạn 2n không áp dụng cho dạng ấy.

Byte offset zero-based và quy ước mẫu rỗng `[0..n]` là các đề xuất cũ, chưa đối chiếu với baseline hoặc hướng dẫn chính thức. Xem [thiết kế chi tiết](../../ALGORITHM_DESIGN.md).

## 5. Hand trace viết tay và giải thích

Trong ảnh, em dùng pattern `abacab` và ghi prefix function `[0, 0, 1, 0, 1, 2]`. Với text `abacababcabacab`, các vị trí match là `[0, 9]`. Ở `i = 7`, trạng thái `j = 3` gặp `T[7] = b` khác `P[3] = c`; KMP lùi theo `pi[2] = 1`, so sánh lại cùng ký tự `b` với `P[1]`, rồi tiếp tục ở `j = 2`. Con trỏ text không quay về đầu cửa sổ.

Ví dụ overlap riêng trong ảnh là `T = aaaaa`, `P = aaa`, với kết quả `[0, 1, 2]`. Với KMP, prefix function tốn `O(m)`, scan text tốn `O(n)` và ghi kết quả tốn `O(occ)`, nên tổng thời gian là `O(n + m + occ)`. Auxiliary space là `O(m)`; output space là `O(occ)`.

Em đã làm hand trace theo hướng dẫn của ChatGPT. ChatGPT đã kiểm tra các giá trị và kết quả; trong phiên này AI cũng đối chiếu bảng với thuật toán tham chiếu. Đây là AI review, không phải xác nhận độc lập của con người, oral defense hay independent teach-back.

Ảnh gốc: [hand_trace_page_1.webp](../../evidence/week-1/hand_trace_page_1.webp) và [hand_trace_page_2.webp](../../evidence/week-1/hand_trace_page_2.webp). [Worksheet](../../evidence/week-1/TRACE_WORKSHEET.md) vẫn là mẫu trống để luyện thêm; [trace tham khảo](../../evidence/week-1/TRACE_REFERENCE.md) là tài liệu AI riêng.

## 6. Kế hoạch kiểm thử

- Ví dụ cố định: khớp thường, không khớp, nhiều match, overlap, text rỗng, pattern rỗng, pattern một byte, pattern dài hơn text, ký tự lặp và trace abacab.
- Random oracle: mục tiêu 10.000 cặp text/pattern, độ dài text 0-500, pattern 0-200, alphabet a-d, seed 0x4B4D505F32303236. So sánh nguyên vector của KMP và Rabin-Karp với Naive Search.
- Prefix property: mục tiêu 10.000 mẫu dài 0-200; kiểm tra pi bounds, mỗi failure link giảm nghiêm ngặt và chuỗi kết thúc tại 0; thêm brute-force border oracle cho mẫu ngắn.
- Va chạm hash: ép fingerprint bằng nhau giữa hai cửa sổ có bytes khác nhau, xác nhận bước so sánh nội dung loại match giả.
- Adversarial/large: a^(n-1)b với a^(m-1)b; a^n với a^(m-1)b; chuỗi a^n có pattern a^m để kiểm tra match dày.

**Test của project cá nhân:** chưa chạy; các con số trên là mục tiêu, không phải kết quả. **Test baseline:** chưa chạy vì source/repository chưa có. Kết quả cuối cần nêu đúng số lượng thực chạy và mismatch thật.

## 7. Kế hoạch benchmark

Protocol gồm 93 core cells: 48 cell random, 12 cell gần worst-case, 12 cell tiền tố lặp không match, 16 cell output dày và 5 cell DNA. Kích thước text đến 1.000.000 byte; pattern dài từ 1 đến 512 byte theo họ. Nguồn mẫu DNA dự kiến là chuỗi DNA-style sinh tái lập 1 MiB, với năm pattern dài 8, 16, 32, 64 và 128 byte.

Mỗi cell có 1 warm-up không lưu và 9 lượt đo cho mỗi thuật toán; median là giá trị thứ 5 sau khi sắp xếp. Cùng input/seed được dùng cho cả ba thuật toán. Tạo input ngoài vùng timer; thời gian search gồm preprocessing/hash và tạo vector kết quả; checksum tính sau timer. Timer dự kiến là steady_clock. Timing CSV ghi elapsed_ns và match_count, cùng `length_unit` (`byte` hoặc `symbol`); một diagnostics CSV riêng cho Rabin-Karp ghi `hash_candidate_count`, `false_collision_count` và `verification_symbol_comparisons`, không để instrumentation làm thay đổi timing.

Bài báo nghiên cứu dùng alphabet size đến 320, vượt giới hạn 256 giá trị byte của core `string_view`. Phương án tái lập là `vector<uint16_t>` symbol codes 0..319 trong suite riêng; nếu kernel symbol-level chưa sẵn sàng thì kết quả phải được ghi là tái lập một phần, không tuyên bố đủ 600 tests. Xem [benchmark plan](../../BENCHMARK_PLAN.md).

**Đo thực tế:** 0 cell, 0 lượt và 0 timing rows. Xem [benchmark protocol](../../BENCHMARK_PLAN.md).

## 8. Đối chiếu syllabus

Rubric cục bộ ghi Project 17 KMP matching với String algorithms, prefix function, KMP O(n+m) và naive worst case. Kế hoạch nối prefix function với bảng pi/property test; KMP scan có tối đa 2n so sánh theo pseudocode đã tránh đếm lặp; báo cáo mọi vị trí có thêm O(occ). Naive được kiểm tra với worst-case input. Rubric yêu cầu kiểm tra Appendix A theo syllabus chính thức, nhưng file syllabus chính thức chưa tìm thấy. Mapping hiện là tạm: [SYLLABUS_MAPPING.md](../../SYLLABUS_MAPPING.md).

## 9. Nguồn nghiên cứu dự kiến

1. Knuth, Donald E., James H. Morris Jr., and Vaughan R. Pratt. “Fast Pattern Matching in Strings.” SIAM Journal on Computing 6(2), 323-350 (1977). [DOI 10.1137/0206024](https://doi.org/10.1137/0206024). SIAM publisher record confirms the citation. Sinh viên chưa xác nhận đã đọc.
2. Amir, Ora, Amihood Amir, Aviezri Fraenkel, and David Sarne. “On the Practical Power of Automata in Pattern Matching.” SN Computer Science 5, Article 400 (2024). [DOI 10.1007/s42979-024-02679-7](https://doi.org/10.1007/s42979-024-02679-7). Bài báo ghi 600 exact-matching tests và alphabet sizes đến 320; claim KMP thắng Naive ở 3/600 cần được mô tả cùng các khác biệt môi trường/biểu diễn của bản tái lập.

Bất nhất cần ghi nhãn: preprint arXiv của bài thứ hai có năm 2022, còn bản tạp chí là năm 2024. Dự kiến trích dẫn bản journal 2024 và ghi rõ nếu dùng số liệu/bản preprint để đọc. AI đã xác minh metadata/claim; sinh viên chưa đọc hai bài và chưa tái lập kết quả.

## 10. AI usage và xác minh

AI Usage Log ở [AI_USAGE_LOG.md](../../../AI_USAGE_LOG.md) ghi các tương tác đáng kể. Theo thông tin sinh viên cung cấp, ChatGPT từng review 14 tệp Markdown, 8 commit và 16 internal links tại HEAD `d58be7a`; sau đó ba phát hiện về độ phức tạp Rabin-Karp, đếm so sánh KMP và alphabet 320 được sửa. Trong phiên này, AI tìm baseline trong GitHub, Drive và email nhưng chưa tìm được nguồn đúng; ChatGPT hướng dẫn và review hand trace. AI review và search không thay cho human verification; teach-back/oral defense chưa được xác nhận.

AI đã đọc rubric PDF và tra SIAM/Springer ở phiên trước. Trong phiên trước, GitHub API xác nhận repo đích private và lịch sử ban đầu. Trước lần xét public này, kiểm tra 16 commit cho thấy không có mẫu credentials, nhưng student IDs của nhóm vòng trước còn trong history. Visibility được giữ private; không rewrite history. Baseline chưa tìm thấy, test gốc và benchmark chưa chạy, Week 2 chưa bắt đầu. Sinh viên chưa xác nhận độc lập thuật toán hoặc báo cáo.

### Các trường khai báo AI trên portal

- **AI tool:** Codex desktop; GitHub connected tools; web search.
- **Model/version:** GPT-6 (tên triển khai chi tiết không được runtime hiển thị).
- **Prompt used:** Các brief Final Project đính kèm; yêu cầu tiếp nhận baseline đúng, làm hand trace theo hướng dẫn ChatGPT, cập nhật report/Word/log, quét bảo mật lịch sử trước khi đổi repo sang public, và commit/push khi validation PASS.
- **AI-generated output:** Bản nháp requirements, thuật toán, test/benchmark plan, mapping, roadmap, worksheet, trace tham khảo, report, checklist, AI log và các sửa đổi phân tích/benchmark/report. Hai ảnh hand trace là do sinh viên cung cấp, không do AI tạo.
- **Revised/completed version:** AI đã kiểm tra giá trị trên hai ảnh và tích hợp chúng vào hồ sơ. Đây là trace có hướng dẫn AI; em chưa được ghi nhận hoàn thành oral defense hoặc independent teach-back. Baseline tests và benchmark chưa chạy.

## 11. Commit history có thể xác minh

Các commit trong bảng dưới đây là lịch sử project cá nhân của Trần Tuấn Kha, không phải commit kế thừa từ nhóm trước. Tại đầu công việc baseline intake, có 12 commit; remote HEAD `62f37961d51e243397b21a171cc94395de44d863` được GitHub API xác nhận khớp local. Repo private, nhánh `main`. Không có history baseline được nhập.

| SHA | Commit message | Permalink GitHub |
|---|---|---|
| f85f9d1 | docs: define project scope and weekly roadmap | [f85f9d1](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/f85f9d1dc9b9682791bb37eea2ddb0d0b71ae51e) |
| aa7c8c3 | docs: design string matching algorithms and hand trace | [aa7c8c3](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/aa7c8c37058867004bca089de83cca855c055f96) |
| 5a6625c | docs: specify correctness and benchmark protocols | [5a6625c](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/5a6625c309f5eda1f1098bb39c942030d8ea88a7) |
| f3297f1 | docs: map syllabus and week one rubric | [f3297f1](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/f3297f17ee7ac4c34c8f17b61c58c2f6457858c2) |
| 1ac5455 | docs: record design decisions and AI usage | [1ac5455](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/1ac54558a30b797fc6746258399d02582075a979) |
| 5604352 | docs: draft week one progress report | [5604352](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/5604352c237652fbc4b2eab7dc4879015a020e2a) |
| 0a1e750 | docs: correct report commit reference | [0a1e750](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/0a1e750b00983c6d0a0d27958d8b3a1641536d7f) |
| d58be7a | docs: sync week one report with GitHub | [d58be7a](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/d58be7adfa9aed03c0ee79843417f5d8925f16d8) |
| e40e8ec | docs: correct KMP and Rabin-Karp analysis | [e40e8ec](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/e40e8ec) |
| 5184712 | docs: update Week 1 portal report and AI log | [5184712](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/5184712) |
| 55aac85 | docs: add Week 1 progress report in Word | [55aac85](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/55aac85) |
| 62f3796 | docs: record Week 1 commit evidence | [62f3796](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/62f37961d51e243397b21a171cc94395de44d863) |

Đây là 12 commit có sẵn trước khi bắt đầu tiếp nhận baseline. Các commit thay đổi tài liệu trong phiên hiện tại được phân biệt trong lịch sử Git sau khi hoàn thành.

### Commit sau khi tiếp nhận chỉ đạo

| SHA | Nội dung | Link |
|---|---|---|
| eda9de3 | Ghi nhận tìm kiếm và blocker baseline; cập nhật hướng dẫn, yêu cầu, kế hoạch, thiết kế, test/benchmark plan, rubric và syllabus mapping. | [eda9de3](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/eda9de3) |
| f7eaa2d | Cập nhật báo cáo portal và AI_USAGE_LOG.md với kết quả audit, giới hạn và kiểm tra tài liệu. | [f7eaa2d](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/f7eaa2d) |
| d843709 | Cập nhật báo cáo Word Week 1 về tiếp nhận baseline và bằng chứng cá nhân hiện có. | [d843709](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/d843709) |
| f75c017 | Ghi nhận bằng chứng và trạng thái bàn giao Week 1 trước khi nhận ảnh hand trace. | [f75c017](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/f75c017449225134355144c6dc86d5f1528c8ddf) |

Bốn commit sau 12 commit cá nhân ban đầu được push lên `origin/main`; trước khi bổ sung ảnh trace, Git xác nhận local `main` và `origin/main` tại `f75c017449225134355144c6dc86d5f1528c8ddf` (16 commit trên nhánh). Lần quét lịch sử tìm thấy student IDs của nhóm trước; vì vậy repo vẫn private, không rewrite history và chưa đổi visibility.

## 12. Vấn đề còn mở và giới hạn

- Syllabus Appendix A và chính sách liêm chính riêng chưa tìm thấy. Có mẫu OOP `OOP_Week3_ProgressReport_Elearning.docx` ngoài thư mục DSA; báo cáo Word này dùng bố cục và logo của mẫu làm tham khảo, không lấy dữ kiện OOP. Chưa có weekly template riêng của DSA.
- C++17, byte indexing và empty-pattern behavior đang là quyết định đề xuất.
- Giảng viên đã chỉ đạo kế thừa; repository nguồn chưa tìm thấy. Không có baseline SHA, commit/test count, source tree, language, build command hoặc test result để báo.
- C++17, byte indexing, API và empty-pattern behavior chỉ là giả định cũ. Repo đích private; chưa biết username GitHub của giảng viên để mời.
- Chưa có nghiên cứu sinh viên đọc, thí nghiệm, dữ liệu corpus hay benchmark.
- Bản report do AI soạn chưa phải lời văn sinh viên, và không được nộp nguyên dạng.

## 13. Cam kết Tuần 2

Trước khi bắt đầu Week 2, em cần nhận URL/quyền truy cập repository đúng, clone baseline riêng, đọc toàn bộ source/tests/history/build instructions, chạy test gốc và lập bảng đối chiếu R1-R6. Chỉ sau audit mới chốt môi trường và phần cần bổ sung. Hand trace đã nộp dưới dạng ảnh, có hướng dẫn và AI review; teach-back/oral defense vẫn chờ. Week 2 chưa bắt đầu.

## 14. Rubric Tuần 1 - checklist trạng thái

| Tiêu chí tuần | Trạng thái tại 10/12/2026 |
|---|---|
| A1 - Tiến độ có artifact và lịch sử xác minh được | Có hai ảnh hand trace viết tay do sinh viên cung cấp và đã AI review; baseline source/test chưa xác minh. Một phần, chưa đủ. |
| A2 - Hiểu bằng lời riêng/teach-back | Có bản nháp AI và câu hỏi ôn; sinh viên chưa viết lại/trả lời. Chờ sinh viên. |
| A3 - AI log và xác minh cụ thể | Log đã ghi đầu ra/lỗi thật; sinh viên chưa tự xác minh. Một phần, chưa đủ. |
| A4 - Liên hệ syllabus | Mapping theo Project 17 trong PDF; chưa đối chiếu syllabus chính thức. Tạm thời. |
| A5 - Đủ nội dung và đúng hạn | Draft có trace ảnh và commit evidence; còn teach-back, xác minh syllabus, xử lý visibility gate và cấp quyền cho giảng viên trước hạn 11/12/2026. Chưa sẵn sàng nộp. |

## 15. Teach-back draft cá nhân - cần sinh viên tự viết lại

**Không phải lời nói đã được sinh viên xác nhận. Dùng để tự học, sau đó viết lại và tập trả lời không dùng AI.**

“Bài toán là tìm tất cả vị trí một mẫu xuất hiện trong văn bản, kể cả khi các lần xuất hiện chồng lấn. KMP lưu độ dài tiền tố của mẫu cũng là hậu tố của đoạn đã khớp. Khi gặp ký tự không khớp, em theo failure link để giữ lại phần còn có thể khớp, thay vì đưa con trỏ văn bản quay lại. Bảng prefix function tốn O(m); quét văn bản tốn O(n), còn ghi kết quả tốn O(occ), nên tổng là O(n+m+occ). Naive Search đơn giản và có thể nhanh trên dữ liệu ngẫu nhiên ngắn nhưng có worst case O(nm). Rabin-Karp dùng hash để tìm ứng viên, nhưng phải so sánh byte thật khi hash bằng nhau để không báo match giả. Em cần chứng minh điều này bằng test, trace, benchmark và tự giải thích được từng bước.”

### Câu hỏi tự luyện

1. Với abacab, vì sao pi cuối bằng 2?
2. Khi mismatch tại j=3, tại sao chuyển sang pi[2] chứ không phải j-1?
3. Vì sao KMP vẫn tìm được overlap sau một full match?
4. KMP có bao nhiêu lần fallback tối đa trong quá trình scan, và potential nào giải thích điều đó?
5. Rabin-Karp xử lý thế nào nếu hai cửa sổ khác nhau có cùng 64-bit hash?
6. Khi nào Naive Search có thể chạy nhanh hơn KMP dù worst case tệ hơn?
7. Làm sao tái lập một hàng CSV từ seed và commit SHA?

**Sinh viên đã tự trả lời:** chưa.
