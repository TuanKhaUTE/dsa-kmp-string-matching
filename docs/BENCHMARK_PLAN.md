# Kế hoạch benchmark

**Ngày cập nhật:** 14/12/2026<br>
**Trạng thái:** Phase 3 full 93-cell run và validator PASS; analysis dùng raw CSV đã hoàn tất

## Quan hệ với baseline kế thừa

Baseline đã xác minh dùng C++17, `std::string`/`std::vector<int>`, vị trí byte 0-based; `KMPSearch`, `NaiveSearch` và các benchmark/counter đã có. Audit trước Phase 2 chỉ chạy 5 benchmark-validation cases, không đo timing. Historical CSV trong `baseline/results/` được giữ nguyên; smoke output mới nằm trong evidence Week 2 riêng. Xem [BASELINE_AUDIT.md](BASELINE_AUDIT.md).

Core benchmark dùng byte symbols và không vượt alphabet size 256. Suite nghiên cứu có alphabet size 320 phải tách riêng sang symbol-level `std::vector<std::uint16_t>`/kernel hoặc được báo là tái lập một phần.

## Câu hỏi thực nghiệm

1. KMP giảm thời gian hoặc số phép so sánh đến mức nào trên họ adversarial có tiền tố lặp dài?
2. Trên dữ liệu ngẫu nhiên alphabet lớn và pattern ngắn, phần đơn giản hơn của Naive Search có thể nhanh hơn KMP hay không?
3. Rabin-Karp có hành vi thế nào khi ít/nhiều match và khi cố tình ép collision?
4. Kết quả thay đổi ra sao với độ dài pattern và mật độ kết quả?
5. Trên chuỗi DNA 1 MiB, cả ba cách mất bao lâu cho ít nhất 5 độ dài pattern?

Đây là câu hỏi đo, chưa phải kết luận.

## Các benchmark cell dự kiến

Mỗi cell là một tuple input family, n, m và alphabet size; generator có seed cố định tạo đúng cùng một cặp T/P cho cả ba thuật toán. Với core suite, seed của cell bằng seed gốc 0x42454E43485F3236 cộng với số thứ tự cell bắt đầu từ 0. Thứ tự cell: random lặp theo n → m → alphabet; sau đó lần lượt near-worst, repeated-prefix/no-match, dense-output theo các thứ tự tham số trong bảng; cuối cùng DNA theo m/offset. Năm pattern DNA được chèn vào cùng một corpus A/C/G/T 1 MiB trước khi tạo cells. Corpus seed là 0x444E415F32303236; pattern của từng DNA cell dùng seed gốc cộng ordinal 0..4. `input_manifest.csv` ghi seed, độ dài, pattern dạng hex, text/pattern/input FNV-1a checksum, corpus checksum và offset chèn.

| Họ | Tham số |
|---|---|
| Ngẫu nhiên | n thuộc {1.000, 16.000, 256.000, 1.000.000}; m thuộc {8, 32, 128, 512}; alphabet size thuộc {4, 26, 256}. Tổng cộng 48 cell. |
| Gần worst-case | n thuộc {1.000, 16.000, 256.000, 1.000.000}; m thuộc {32, 128, 512}; T = a^(n-1)b, P = a^(m-1)b. Tổng cộng 12 cell. |
| Prefix lặp, không match | Cùng các n/m; T = a^n, P = a^(m-1)b. Tổng cộng 12 cell. |
| Output dày | n thuộc {1.000, 16.000, 256.000, 1.000.000}; m thuộc {1, 8, 32, 128}; T = a^n, P = a^m. Tổng cộng 16 cell. |
| DNA | Chuỗi DNA sinh tái lập được dài 1 MiB với seed 0x444E415F32303236; m thuộc {8, 16, 32, 64, 128}; dùng offset mẫu theo m lần lượt {1.000, 100.000, 250.000, 500.000, 900.000}. Tổng cộng 5 cell. |

Core suite có 93 cell. Generator trong `src/week2_benchmark.cpp` tạo đúng 48/12/12/16/5 cells theo family. Thí nghiệm tái lập nghiên cứu bên dưới là suite riêng.

Harness dùng `std::chrono::steady_clock`, một warm-up và chín measured runs cho mỗi thuật toán/cell; thứ tự thuật toán xoay vòng qua từng measured run. Search call hoàn chỉnh nằm trong timer, gồm preprocessing và tạo vector output; input, oracle, checksum, ghi CSV và console nằm ngoài. Kết quả được kiểm tra với oracle và tiêu thụ qua volatile sink sau khi dừng timer.

Phase 2 smoke suite chọn random, near-worst-case, repeated-prefix/no-match, dense-output và DNA (5 cells); vẫn giữ nguyên làm evidence lịch sử. Phase 3 đã chạy đủ 93 cells, với 2.511 raw timing rows, 279 summary rows, 93 Rabin–Karp diagnostic rows và 93 input manifest rows. Validator kiểm tra đúng IDs, 3 algorithms, 9 run indices/cell, match count liên thuật toán, toàn bộ median từ raw, metadata và diagnostics; 8 negative mutations đều bị từ chối. Xem [full benchmark evidence](evidence/week-2/benchmark-full/), [validation log](evidence/week-2/phase3-validation-2026-12-14.txt) và [analysis](reports/week-2/BENCHMARK_ANALYSIS.md).

## Kế hoạch tái lập claim từ bài thực nghiệm

Amir và cộng sự báo rằng trong 600 exact-matching tests của họ, KMP nhanh hơn Naive Search ở 3 test; Naive nhanh hơn trong phần lớn trường hợp. Protocol gốc dùng text dài 1.000.000 ký tự, 6 pattern lengths (32, 64, 128, 256, 512, 1024), 10 alphabet sizes (2, 4, 6, 8, 10, 20, 40, 80, 160, 320) và 10 test cho mỗi cặp, với 100 vị trí pattern được chèn trong biến thể phân bố đều.

Kế hoạch của dự án là tạo 600 input cases theo 60 cặp m/alphabet size x 10 seed; n = 1.000.000 và chèn 100 match tại vị trí hợp lệ đã sinh. Với mỗi cặp tham số, seed case thứ r là 0x4B4D505F50415045 + 10 x combo_index + r, trong đó r thuộc 0..9. Vị trí chèn được lấy từ PRNG cùng seed; nếu các match chồng lấn hoặc trùng vị trí thì ghi nhận số match thực tế của input. Mỗi algorithm/input case được đo 9 lần. Tính median cho từng input case rồi đếm bao nhiêu trong 600 case KMP nhanh hơn Naive. So sánh số đếm với 3/600, nhưng ghi rõ compiler, CPU, cách tạo text/pattern, phiên bản bài báo và mọi khác biệt. Đây là tái lập gần đúng trên máy khác, không kỳ vọng bằng tuyệt đối.

Nguồn claim: Amir et al., SN Computer Science 5, Article 400 (2024), DOI 10.1007/s42979-024-02679-7. Bài báo ghi alphabet sizes 2, 4, 6, 8, 10, 20, 40, 80, 160 và 320, với 10 tests cho mỗi cặp pattern length/alphabet size. Bản preprint xuất hiện năm 2022; trích dẫn chính sẽ dùng bản journal 2024.

### Biểu diễn alphabet size 320

Bài báo mô tả symbol trong một alphabet; `std::string` của baseline truy cập byte, nên chỉ biểu diễn tối đa 256 giá trị one-byte symbol. Không thể chạy cell `|Sigma|=320` bằng một byte/symbol. Phương án research suite là tạo `std::vector<std::uint16_t>` với mã 0..319 và chạy ba thuật toán trên kernel symbol-level riêng, cùng semantics và input. Không mã hóa thành UTF-8 nhiều byte vì sẽ đổi độ dài và nghĩa dữ liệu. Nếu kernel chưa được viết và kiểm tra, báo kết quả tái lập một phần, nêu rõ bỏ cell 320 và không gọi là đủ 600 tests. Chưa triển khai hay đo phương án này.

## Protocol đo công bằng

- Biên dịch một lần ở chế độ tối ưu, cùng compiler/version/flags cho ba thuật toán. Không tính thời gian build.
- Sinh và cấp phát T/P ngoài vùng đo; không để đọc file hoặc random generation lọt vào timer.
- Timer dùng std::chrono::steady_clock. Đo một lần gọi search hoàn chỉnh: preprocessing/hash setup của chính thuật toán, scan và tạo vector kết quả đều nằm trong thời gian.
- Sau khi dừng timer, tính checksum từ vector kết quả để kết quả không bị bỏ tối ưu; checksum và in output nằm ngoài vùng đo.
- Mỗi cell có một warm-up không ghi vào CSV, sau đó 9 lần đo được ghi đủ. Chạy KMP/Naive/Rabin-Karp theo thứ tự xoay vòng giữa các lượt để giảm ảnh hưởng thứ tự/nhiệt.
- Ba thuật toán nhận đúng cùng bytes và trả toàn bộ vị trí. Xác minh output giống nhau trước khi giữ timing.
- Ghi nguồn điện nếu đọc được, OS, CPU, compiler/version, flags, seed, source commit SHA và checksums input. Trong run này CPU lấy được qua CIM, nguồn điện qua Windows API; metadata ghi đầy đủ. `std::uniform_int_distribution` không cam kết cùng chuỗi giữa standard-library implementations, nên manifest checksums định danh input đã đo.
- Với hash, lưu base/seed dùng cho lượt. Collision vẫn phải được xác minh bằng so sánh bytes.
- Rabin-Karp timed run vẫn thực hiện đầy đủ bước xác minh candidate. Thu thập chẩn đoán candidate/verification ở lượt riêng không tính thời gian để instrumentation không làm thay đổi timing.
- Trong lượt chẩn đoán Rabin-Karp, đếm `hash_candidate_count`, `false_collision_count` (candidate hash bằng nhau nhưng bytes/symbol khác) và `verification_symbol_comparisons` thực tế. Kiểm tra `hash_candidate_count = match_count + false_collision_count` khi không có lỗi. Các bộ đếm được lưu trong file diagnostics riêng, không điền vào các dòng timing của KMP/Naive.
- Tổng hợp median từ 9 số đã sắp xếp: phần tử thứ 5 (index 4). Không bỏ outlier âm thầm; nếu loại lượt lỗi thì ghi lý do và giữ dòng raw.

## CSV dữ liệu thô

Một dòng cho mỗi algorithm và mỗi lượt đo:

~~~text
suite,cell_id,input_case_id,family,algorithm,seed,length_unit,text_length,pattern_length,alphabet_size,hash_base,run_index,elapsed_ns,match_count,compiler,build_flags,commit_sha,text_checksum_fnv1a64,pattern_checksum_fnv1a64,input_checksum_fnv1a64,dna_corpus_checksum_fnv1a64,planted_offset
~~~

`length_unit` là `byte` cho core byte-based suite và `symbol` cho research suite có alphabet 320. Rabin-Karp counters được lưu riêng, một dòng cho mỗi input case/cell:

~~~text
suite,cell_id,input_case_id,hash_candidate_count,false_collision_count,verification_symbol_comparisons,match_count
~~~

CSV chỉ ghi sau khi có số đo thật. Lưu kết quả tổng hợp riêng hoặc dựng lại từ raw CSV; không ghi median giả vào raw data.

Input manifest của benchmark lưu một dòng/cell: `cell_id,input_case_id,family,seed,text_length,pattern_length,alphabet_size,text_checksum_fnv1a64,pattern_checksum_fnv1a64,input_checksum_fnv1a64,dna_corpus_checksum_fnv1a64,planted_offset,pattern_hex`. FNV-1a 64-bit dùng định danh/check input, không phải hash mật mã. Input checksum bao gồm độ dài text/pattern 64-bit little-endian rồi bytes text và pattern. Do `std::uniform_int_distribution` output có thể khác giữa standard-library implementations, seed không đảm bảo cross-toolchain identical data; đối chiếu checksum và `pattern_hex` trong manifest.

## Báo cáo và trạng thái hiện tại

- Core suite dự kiến: 93 cell x 3 thuật toán x 9 lượt = 2.511 timing rows.
- Tái lập nghiên cứu: 600 input cases x 3 thuật toán x 9 lượt = 16.200 timing rows.
- Nếu cả hai suite chạy đủ, tổng raw rows dự kiến là 18.711, chưa tính warm-up.
- Smoke Phase 2: 5 cells/135 timing rows, giữ trong evidence cũ.
- Full Phase 3: 93 cells; 2.511 raw timings, 279 summary medians, 93 diagnostics; test/build script tổng cộng 68.342 giây, không phải thời gian chạy benchmark tách riêng. Full data được kiểm tra tự động.
- Kết quả/giải thích theo family, random parameters, adversarial speedup, DNA chung và diagnostics nằm trong [benchmark analysis](reports/week-2/BENCHMARK_ANALYSIS.md); không kết luận thuật toán luôn thắng.
- Báo median từng cell; dùng biểu đồ log-scale khi chênh lệch lớn. Diễn giải cả trường hợp KMP thắng và không thắng, cùng giới hạn phần cứng.
