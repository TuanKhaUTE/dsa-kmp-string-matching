# Báo cáo tiến độ Final Project - Tuần 1

> **TRẠNG THÁI: BẢN NHÁP DO AI HỖ TRỢ - CHƯA SẴN SÀNG NỘP.** Sinh viên cần tự đọc, kiểm tra và viết lại phần giải thích bằng lời của mình; tự làm trace bằng tay; xác minh với syllabus/hướng dẫn chính thức; cập nhật repository link và bằng chứng thật. Không dùng nguyên văn như lời cam kết cá nhân.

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
| Repository URL | [TuanKhaUTE/dsa-kmp-string-matching](https://github.com/TuanKhaUTE/dsa-kmp-string-matching) — private, nhánh `main`; không đổi visibility. Tại mốc review `d58be7a`, có 8 commit trên remote. |

Repository local đang ở nhánh `main`. Ở mốc review ban đầu, remote HEAD đã được xác minh khớp `main` tại `d58be7adfa9aed03c0ee79843417f5d8925f16d8`. Ba commit nội dung của phiên này đã được push; sau push, remote HEAD được xác minh tại `55aac85dd2e96be162168c238d3c0dde92471457`. GitHub metadata trước đó xác nhận visibility `private`, default branch `main`; không đổi visibility. Bản ghi xác minh này sẽ được push trong commit riêng và remote HEAD sẽ được kiểm tra lại sau đó. Các liên kết commit có trong mục 11.

## 2. Mục tiêu Tuần 1 và trạng thái thực tế

Tuần 1 cần làm rõ bài toán, chọn thuật toán/cấu trúc dữ liệu, chuẩn bị trace bằng tay, lập test plan và benchmark plan, đối chiếu syllabus, ghi AI usage và lên lịch bốn tuần.

AI đã soạn tài liệu yêu cầu, thiết kế, kế hoạch kiểm tra/đo, syllabus mapping tạm, roadmap, worksheet trống và trace tham khảo. AI đã đọc rubric cục bộ và kiểm chứng thư mục hai nguồn nghiên cứu dự kiến. Các tài liệu này chưa được sinh viên xác nhận.

Chưa hoàn thành: trace viết tay thật, sinh viên teach-back, xác nhận syllabus/mẫu báo cáo/chính sách, xác nhận baseline vòng trước và mời giảng viên vào repo (chưa có GitHub username). Repository riêng, push `main` và permalink commit đã xác minh. Chưa có mã nguồn, test chạy, benchmark, corpus hay kết quả đọc/tái lập nghiên cứu.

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

Thiết kế đề xuất dùng C++17 và thư viện chuẩn; đây là giả định chưa được kiểm tra với hướng dẫn ngôn ngữ chính thức. API dự kiến nhận string_view và trả vector<size_t>. Prefix function dùng vector<size_t> vì cần truy cập bảng theo chỉ số; vector kết quả giữ mọi vị trí theo thứ tự.

- **KMP:** pi[i] là độ dài border proper dài nhất của P[0..i]. Khi mismatch ở trạng thái j, chuyển sang pi[j-1]. Con trỏ T không quay lùi. Pseudocode dùng cờ `matched` để không lặp lại so sánh thành công tại j>0. Phi=j tăng nhiều nhất n; mỗi fallback mismatch giảm ít nhất 1, nên có nhiều nhất n fallback. Tối đa một so sánh không phải fallback cho mỗi byte, do đó scan có tối đa 2n phép so sánh ký tự; prefix function tốn O(m), và ghi mọi match tốn O(occ). Tổng là O(n+m+occ).
- **Naive Search:** thử từng vị trí bắt đầu và so sánh từ đầu mẫu. Cách cài đơn giản, độc lập để làm oracle; worst case O(nm).
- **Rabin-Karp:** cập nhật fingerprint cửa sổ bằng hash cuộn uint64_t. Hash bằng nhau chỉ tạo ứng viên; phải xác minh bytes trước khi báo match. Nếu có `occ` match thật và `c` false hash collisions, tổng work là O(n+m+m(occ+c)): phần xác minh match thật O(m*occ), false collision O(m*c). Với nhiều collision giả, trường hợp xấu là O(nm). Fixed-base hash modulo 2^64 không có cam kết expected-time tổng quát nếu chưa nêu giả định hash phù hợp.

Với KMP, prefix function tốn O(m), scan có tối đa 2n phép so sánh ký tự theo pseudocode có cờ `matched`: nhiều nhất n phép so sánh fallback và nhiều nhất một so sánh cuối/so sánh khớp cho từng byte text. Dạng pseudocode cũ vừa thoát vòng `while` vì ký tự bằng nhau vừa chạy `if` so sánh lại cặp đó, nên không khớp với chứng minh 2n; thiết kế đã đổi pseudocode để chỉ đếm một lần. Có thêm O(occ) để ghi các vị trí, nên tổng là O(n+m+occ).

Chỉ số dự kiến là byte offset zero-based. Mẫu rỗng được đề xuất trả [0..n]; cả hai quy ước này cần giảng viên xác nhận nếu có quy định chính thức khác. Xem [thiết kế chi tiết](../../ALGORITHM_DESIGN.md).

## 5. Trace ngắn và trạng thái bằng chứng

Ví dụ dự kiến dùng P = abacab, có 6 ký tự. Prefix function tham khảo là [0, 0, 1, 0, 1, 2]. Với T = abacababcabacab, các match tham khảo là [0, 9]. Khi mismatch tại i=7 ở trạng thái j=3, KMP theo pi[2]=1 rồi so sánh lại cùng byte b với P[1]; không quay lại vị trí cũ trong text. Ví dụ overlap riêng: T = aaaaa, P = aaa -> [0,1,2].

Worksheet trống: [TRACE_WORKSHEET.md](../../evidence/week-1/TRACE_WORKSHEET.md). Bảng tham khảo riêng: [TRACE_REFERENCE.md](../../evidence/week-1/TRACE_REFERENCE.md).

**Bằng chứng viết tay thật:** chưa có. Sinh viên phải tự viết tay và lưu ảnh/scan; bảng tham khảo do AI soạn không thể dùng làm bằng chứng cá nhân.

## 6. Kế hoạch kiểm thử

- Ví dụ cố định: khớp thường, không khớp, nhiều match, overlap, text rỗng, pattern rỗng, pattern một byte, pattern dài hơn text, ký tự lặp và trace abacab.
- Random oracle: mục tiêu 10.000 cặp text/pattern, độ dài text 0-500, pattern 0-200, alphabet a-d, seed 0x4B4D505F32303236. So sánh nguyên vector của KMP và Rabin-Karp với Naive Search.
- Prefix property: mục tiêu 10.000 mẫu dài 0-200; kiểm tra pi bounds, mỗi failure link giảm nghiêm ngặt và chuỗi kết thúc tại 0; thêm brute-force border oracle cho mẫu ngắn.
- Va chạm hash: ép fingerprint bằng nhau giữa hai cửa sổ có bytes khác nhau, xác nhận bước so sánh nội dung loại match giả.
- Adversarial/large: a^(n-1)b với a^(m-1)b; a^n với a^(m-1)b; chuỗi a^n có pattern a^m để kiểm tra match dày.

**Đã chạy:** 0 test case trong phiên Tuần 1. Các con số trên là mục tiêu kế hoạch, không phải kết quả. Kết quả cuối cần nêu số lượng thực chạy và mismatch thật.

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

AI Usage Log đã bắt đầu trong [AI_USAGE_LOG.md](../../../AI_USAGE_LOG.md). Phiên trước dùng Codex desktop, GitHub connected tools, Computer Use và web search; runtime chỉ hiện model family GPT-6, không lộ build cụ thể. Theo thông tin sinh viên cung cấp, lượt ChatGPT review trước đã đọc 14 tệp Markdown, 8 commit và 16 internal links tại HEAD `d58be7a`, rồi nêu ba vấn đề được sửa trong phiên này: chi phí xác minh Rabin-Karp, so sánh KMP bị đếm lặp và giới hạn alphabet 320. Codex tra lại claim alphabet 320 trên trang nhà xuất bản Springer. AI review là kiểm tra của AI; chưa có human verification của sinh viên.

AI đã đọc trực quan đủ 12 trang rubric PDF và tra SIAM/Springer để kiểm tra thư mục. Ở lần kiểm tra hiện tại, script đã quét 19 internal Markdown links và không phát hiện target/anchor hỏng; kiểm tra XML của báo cáo Word xác nhận 199/199 run văn bản dùng Times New Roman màu đen và tài liệu có 9 bảng. `style_lint.py` hoàn tất với exit code 0; heuristic nhận diện một số tiêu đề bìa/nhãn bảng là heading-like dù lưu bằng Normal và định dạng trực tiếp. AI đã xem đủ 7 trang trong Microsoft Word Print Layout; không thấy tràn/cắt chữ. Chưa xuất được PDF/PNG vì máy thiếu LibreOffice `soffice.exe`. AI chưa chạy compiler/test/benchmark, chưa có sinh viên xác minh, và chưa có sửa đổi do sinh viên thực hiện.

### Các trường khai báo AI trên portal

- **AI tool:** Codex desktop; GitHub connected tools; web search.
- **Model/version:** GPT-6 (tên triển khai chi tiết không được runtime hiển thị).
- **Prompt used:** Brief Final Project đính kèm và yêu cầu hiện tại sửa ba phát hiện từ review ChatGPT, hoàn thiện báo cáo Word/nội dung portal, kiểm tra link/diff, commit và push nếu PASS.
- **AI-generated output:** Bản nháp requirements, thuật toán, test/benchmark plan, mapping, roadmap, worksheet trống, trace tham khảo, report, checklist, AI log và các sửa đổi phân tích/benchmark/report trong phiên này.
- **Revised/completed version:** AI đã cập nhật tài liệu và soạn báo cáo Word cùng nội dung portal. Không có sinh viên sửa/duyệt được ghi nhận; sinh viên vẫn cần viết lại teach-back, tự làm trace thật, xác nhận syllabus/giả định và bổ sung kết quả thực nghiệm sau này.

## 11. Commit history có thể xác minh

Tám commit nền đã có tại review HEAD `d58be7adfa9aed03c0ee79843417f5d8925f16d8`; remote HEAD ở mốc đó đã được xác minh trỏ `refs/heads/main`. GitHub metadata trước đây báo `visibility=private`, `default_branch=main`. Ba commit nội dung được push lên `main`; lần `git ls-remote --symref origin HEAD refs/heads/main` sau push trả về cùng SHA `55aac85dd2e96be162168c238d3c0dde92471457` cho `HEAD` và `refs/heads/main`.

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

Một commit tiếp theo ghi lại bảng commit và xác minh push đã nêu; sau đó remote HEAD được kiểm tra lại.

## 12. Vấn đề còn mở và giới hạn

- Syllabus Appendix A và chính sách liêm chính riêng chưa tìm thấy. Có mẫu OOP `OOP_Week3_ProgressReport_Elearning.docx` ngoài thư mục DSA; báo cáo Word này dùng bố cục và logo của mẫu làm tham khảo, không lấy dữ kiện OOP. Chưa có weekly template riêng của DSA.
- C++17, byte indexing và empty-pattern behavior đang là quyết định đề xuất.
- Giảng viên chưa xác nhận baseline vòng trước; không dùng tài sản của nhóm khác.
- Git 2.51.1 và Python 3.13 có sẵn; GitHub CLI `gh` và compiler C++ chưa có trong PATH nên chưa build/test. Repo private đã tạo và push; chưa biết username GitHub của giảng viên để mời.
- Chưa có nghiên cứu sinh viên đọc, thí nghiệm, dữ liệu corpus, benchmark hay ảnh trace.
- Bản report do AI soạn chưa phải lời văn sinh viên, và không được nộp nguyên dạng.

## 13. Cam kết Tuần 2

Sinh viên cần xác nhận tài liệu/ngôn ngữ/empty pattern với giảng viên, viết tay và nộp trace, cung cấp username giảng viên để cấp quyền xem repo private, cài compiler, rồi bắt đầu KMP + Naive Search và test cố định/ngẫu nhiên. Mục tiêu là chạy 10.000 cặp oracle, lưu số thực tế, lập luận complexity bằng lời của sinh viên và cập nhật báo cáo bằng commit nhỏ, có kiểm chứng.

## 14. Rubric Tuần 1 - checklist trạng thái

| Tiêu chí tuần | Trạng thái tại 10/12/2026 |
|---|---|
| A1 - Tiến độ có artifact và lịch sử xác minh được | Lịch sử commit đã push; remote HEAD và permalink xác minh được. Trace viết tay của sinh viên chưa có. Chưa đủ. |
| A2 - Hiểu bằng lời riêng/teach-back | Có bản nháp AI và câu hỏi ôn; sinh viên chưa viết lại/trả lời. Chờ sinh viên. |
| A3 - AI log và xác minh cụ thể | Log đã ghi đầu ra/lỗi thật; sinh viên chưa tự xác minh. Một phần, chưa đủ. |
| A4 - Liên hệ syllabus | Mapping theo Project 17 trong PDF; chưa đối chiếu syllabus chính thức. Tạm thời. |
| A5 - Đủ nội dung và đúng hạn | Draft có link private repo/commit; cần bằng chứng trace, rà soát của sinh viên và cấp quyền cho giảng viên trước hạn 11/12/2026. Chưa sẵn sàng nộp. |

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
