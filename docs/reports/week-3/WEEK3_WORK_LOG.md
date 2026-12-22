# Work log và timeline Week 3

Ngày giờ trong bảng là **committer timestamp UTC** từ Git, không phải giờ làm của sinh viên. Author timestamp của 27 commit này trùng thời điểm committer sau khi đổi sang UTC. Liên kết mở diff tương ứng; kết quả chi tiết nằm ở [evidence index](WEEK3_EVIDENCE_INDEX.md).

## Công việc theo ngày

| Ngày | Công việc có evidence | Giờ thực tế của em |
|---|---|---|
| 17/12 | Kernel symbol, test và research 600 input | 2 giờ |
| 18/12 | Harness, After, đo và phân tích 622 cặp | 2 giờ |
| 19/12 | Audit, sửa lỗi biên và hướng dẫn ôn | 2 giờ |
| 20/12 | Sửa mapping, ví dụ và bản nháp | 2 giờ |
| 21/12 | Tổng hợp timeline, giải thích diff, bổ sung bài tự luyện và bản nháp | 2 giờ |
| 22/12 | Ôn tập cá nhân Week 3 | 1 giờ |

Tổng giờ cá nhân đã xác nhận theo ngày là **11 giờ**. Mốc ngày trong bảng là ngày làm thực tế, timestamp Git bên dưới dùng UTC.

## 27 commit đến checkpoint 20/12

| # | UTC | Full SHA và diff | Thay đổi và kết quả |
|---:|---|---|---|
| 1 | 2026-12-17T02:38:07Z | [8364094586e9e97ce546d307595f7147038b05db](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/8364094586e9e97ce546d307595f7147038b05db) | Thêm API uint16_t và KMP/Naive/RK theo symbol; hỗ trợ alphabet 320. |
| 2 | 2026-12-17T02:39:28Z | [86b3e6500bf7770c797b6a35bec7e7ee1581ee79](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/86b3e6500bf7770c797b6a35bec7e7ee1581ee79) | Thêm test alphabet rộng, overlap và collision; đối chiếu oracle. |
| 3 | 2026-12-17T02:41:22Z | [133b5bcdc7db269c87447c61029433b4d7abd17d](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/133b5bcdc7db269c87447c61029433b4d7abd17d) | Lưu log kiểm thử Phase 1 và trạng thái rubric. |
| 4 | 2026-12-17T03:20:06Z | [ecdb112709a2cbabfdcace1270ab4b0ec4a28da9](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/ecdb112709a2cbabfdcace1270ab4b0ec4a28da9) | Chốt protocol và khác biệt với nghiên cứu. |
| 5 | 2026-12-17T03:21:11Z | [43931d29fdfe892efe886570c13cd13fd42689fe](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/43931d29fdfe892efe886570c13cd13fd42689fe) | Sinh input theo seed, chèn 100 pattern mỗi input. |
| 6 | 2026-12-17T03:24:39Z | [70a3e4e70cd72d4312c46967dfff0fd40cfb3124](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/70a3e4e70cd72d4312c46967dfff0fd40cfb3124) | Thêm runner đo luân phiên và kiểm tra output. |
| 7 | 2026-12-17T03:24:56Z | [2d57462b77dfcf1018fafcae6cd4f78ff89b5c79](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/2d57462b77dfcf1018fafcae6cd4f78ff89b5c79) | Kiểm tra ma trận và CSV, thêm test biên. |
| 8 | 2026-12-17T03:29:12Z | [7c6c5c233af7be30c42338e1c5c2bc6bf2c0c551](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/7c6c5c233af7be30c42338e1c5c2bc6bf2c0c551) | Lưu 600 case và kết quả validator. |
| 9 | 2026-12-17T03:29:49Z | [23ba58ca36acfd7992d3809eec8fe7a04dea688d](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/23ba58ca36acfd7992d3809eec8fe7a04dea688d) | Tổng hợp tỷ số và biểu đồ theo alphabet. |
| 10 | 2026-12-17T03:32:41Z | [bcd5fbb581e84060238b92e9a5b6eff527919aae](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/bcd5fbb581e84060238b92e9a5b6eff527919aae) | Đồng bộ evidence và rubric Phase 2. |
| 11 | 2026-12-18T07:13:48Z | [cb634a883748841a52f56bb31ea98777c1ba19bb](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/cb634a883748841a52f56bb31ea98777c1ba19bb) | Chuẩn bị harness Before/After và instrumentation. |
| 12 | 2026-12-18T07:13:57Z | [10e376c37aca8df3fd847d63bc0de5ee32c6c96c](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/10e376c37aca8df3fd847d63bc0de5ee32c6c96c) | Kiểm tra workflow và dữ liệu lỗi. |
| 13 | 2026-12-18T07:16:18Z | [23ed99bccd359c47ebfbb906b833bac34eeab9c2](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/23ed99bccd359c47ebfbb906b833bac34eeab9c2) | Ghi protocol và invariant tối ưu. |
| 14 | 2026-12-18T07:17:17Z | [b20103948dde4173168881ec6cc9f192be5f2689](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/b20103948dde4173168881ec6cc9f192be5f2689) | Lưu regression trước tối ưu. |
| 15 | 2026-12-18T07:27:50Z | [49ecd083f35bd6e2b533ee4a9551b513435d4695](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/49ecd083f35bd6e2b533ee4a9551b513435d4695) | Thêm After, mỗi lần thử chỉ so sánh một lần. |
| 16 | 2026-12-18T07:27:50Z | [1b7f88d3669383fbe77a13d6d6044244889d9fe9](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/1b7f88d3669383fbe77a13d6d6044244889d9fe9) | Kiểm tra counters và runner ngoài timer. |
| 17 | 2026-12-18T07:31:30Z | [c67edccb7bfb04d087bb7dc070dd699ec0c0c655](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/c67edccb7bfb04d087bb7dc070dd699ec0c0c655) | Lưu 622 cặp đo và metadata. |
| 18 | 2026-12-18T07:34:35Z | [3e2fcc119323d342bc11bf1776659aebb0694398](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/3e2fcc119323d342bc11bf1776659aebb0694398) | Phân tích nhóm, biểu đồ và giới hạn. |
| 19 | 2026-12-18T07:34:47Z | [2fa9f9f5006c79b57135b342a86c9f5719ec94da](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/2fa9f9f5006c79b57135b342a86c9f5719ec94da) | Đồng bộ kế hoạch và AI log. |
| 20 | 2026-12-19T08:37:43Z | [ab9a326a3d8d9c7d56758d4aeee5515848e4384d](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/ab9a326a3d8d9c7d56758d4aeee5515848e4384d) | Thêm helper fingerprint, oracle và audit CSV. |
| 21 | 2026-12-19T08:39:27Z | [7e71d77f782aa83a3f25609c26595479e29bf757](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/7e71d77f782aa83a3f25609c26595479e29bf757) | Sửa oracle rỗng và kiểm tra offset int. |
| 22 | 2026-12-19T08:41:03Z | [7c90e9ddb92f64fd5d99242044631b8d94ada731](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/7c90e9ddb92f64fd5d99242044631b8d94ada731) | Ghi audit và giới hạn sanitizer. |
| 23 | 2026-12-19T08:41:18Z | [2ad08715ce3c128ca050f59276815d8381f9760e](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/2ad08715ce3c128ca050f59276815d8381f9760e) | Chuẩn bị hướng dẫn teach-back. |
| 24 | 2026-12-19T08:43:39Z | [c337e3378f2dde61fbdcda3c448377bc7290cd5f](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/c337e3378f2dde61fbdcda3c448377bc7290cd5f) | Kiểm tra thống kê theo nhóm và fingerprint pattern. |
| 25 | 2026-12-19T08:45:57Z | [99905e268d5121ca925769b4eaf40caa17c0741e](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/99905e268d5121ca925769b4eaf40caa17c0741e) | Đồng bộ audit, rubric và evidence index. |
| 26 | 2026-12-20T08:31:16Z | [142c0cd990595a41372d7699b223e817dfc12762](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/142c0cd990595a41372d7699b223e817dfc12762) | Sửa mapping rubric và kiểm tra worked examples. |
| 27 | 2026-12-20T08:31:44Z | [d7067caa4e6b9cfccd4940cd827875660fb46008](https://github.com/TuanKhaUTE/dsa-kmp-string-matching/commit/d7067caa4e6b9cfccd4940cd827875660fb46008) | Soạn report, reflection và khai báo AI nháp. |

Các commit 21/12 được ghi thêm trong evidence index sau khi xác minh Git. Không suy ra giờ làm cá nhân từ số commit hay runtime.
