#!/usr/bin/env python3
"""Summarize a validated Week 2 core benchmark run and plot its medians."""

from __future__ import annotations

import argparse
import csv
import statistics
from collections import Counter, defaultdict
from pathlib import Path

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt


ALGORITHMS = ("KMP", "Naive", "Rabin-Karp")
FAMILY_ORDER = (
    "random",
    "near_worst_case",
    "repeated_prefix_no_match",
    "dense_output",
    "dna",
)


def read_csv(path: Path) -> list[dict[str, str]]:
    with path.open(newline="", encoding="utf-8-sig") as stream:
        return list(csv.DictReader(stream))


def fmt_ns(value: int | float) -> str:
    return f"{value:,.0f}"


def ratio_summary(values: list[float]) -> str:
    return (
        f"median {statistics.median(values):.2f}×; "
        f"range {min(values):.2f}–{max(values):.2f}×"
    )


def write_chart(
    output: Path,
    family_medians: dict[str, dict[str, int]],
    dna_rows: list[dict[str, str]],
    timings: dict[int, dict[str, int]],
) -> None:
    figure, axes = plt.subplots(1, 2, figsize=(12.5, 5.2), constrained_layout=True)
    family_axis, dna_axis = axes
    x_positions = list(range(len(FAMILY_ORDER)))
    width = 0.24
    for index, algorithm in enumerate(ALGORITHMS):
        offsets = [x + (index - 1) * width for x in x_positions]
        values = [family_medians[family][algorithm] for family in FAMILY_ORDER]
        family_axis.bar(offsets, values, width=width, label=algorithm)
    family_axis.set_yscale("log")
    family_axis.set_xticks(x_positions)
    family_axis.set_xticklabels(
        ["Random", "Near worst", "Repeated prefix", "Dense output", "DNA"],
        rotation=20,
        ha="right",
    )
    family_axis.set_ylabel("Median of per-cell medians (ns, log scale)")
    family_axis.set_title("Timing by input family")
    family_axis.grid(axis="y", which="both", alpha=0.25)
    family_axis.legend()

    dna_rows = sorted(dna_rows, key=lambda row: int(row["pattern_length"]))
    pattern_lengths = [int(row["pattern_length"]) for row in dna_rows]
    for algorithm in ALGORITHMS:
        values = [timings[int(row["cell_id"])][algorithm] for row in dna_rows]
        dna_axis.plot(pattern_lengths, values, marker="o", label=algorithm)
    dna_axis.set_xticks(pattern_lengths)
    dna_axis.set_xlabel("Pattern length (bytes)")
    dna_axis.set_ylabel("Median search time (ns)")
    dna_axis.set_title("Shared 1 MiB DNA corpus")
    dna_axis.grid(alpha=0.25)
    dna_axis.legend()

    figure.suptitle("Week 2 core benchmark — 93 cells, 9 measured runs", fontsize=14)
    output.parent.mkdir(parents=True, exist_ok=True)
    figure.savefig(output, dpi=180)
    plt.close(figure)


def analyze(input_dir: Path, markdown_path: Path, chart_path: Path) -> None:
    raw = read_csv(input_dir / "raw.csv")
    summary = read_csv(input_dir / "summary.csv")
    diagnostics = read_csv(input_dir / "rabin_karp_diagnostics.csv")
    manifest = read_csv(input_dir / "input_manifest.csv")
    metadata = {}
    for line in (input_dir / "metadata.txt").read_text(encoding="utf-8-sig").splitlines():
        key, separator, value = line.partition("=")
        if separator:
            metadata[key] = value

    if metadata.get("suite") != "core-93":
        raise ValueError("analysis expects a core-93 dataset")
    if (len(raw), len(summary), len(diagnostics), len(manifest)) != (2511, 279, 93, 93):
        raise ValueError("benchmark CSV row counts do not match the full 93-cell suite")

    timings: dict[int, dict[str, int]] = defaultdict(dict)
    raw_samples: dict[tuple[int, str], list[int]] = defaultdict(list)
    by_cell: dict[int, dict[str, dict[str, str]]] = defaultdict(dict)
    family_by_cell = {int(row["cell_id"]): row["family"] for row in manifest}
    for row in raw:
        key = (int(row["cell_id"]), row["algorithm"])
        raw_samples[key].append(int(row["elapsed_ns"]))
    for row in summary:
        cell_id = int(row["cell_id"])
        algorithm = row["algorithm"]
        expected_median = sorted(raw_samples[(cell_id, algorithm)])[4]
        if int(row["median_ns"]) != expected_median:
            raise ValueError(f"median mismatch in cell {cell_id} / {algorithm}")
        timings[cell_id][algorithm] = int(row["median_ns"])
        by_cell[cell_id][algorithm] = row
    if any(set(timings[cell].keys()) != set(ALGORITHMS) for cell in range(93)):
        raise ValueError("one or more cells lack a timing row for an algorithm")

    comparisons = Counter()
    fastest = Counter()
    for cell_id, values in timings.items():
        if values["KMP"] < values["Naive"]:
            comparisons["KMP faster"] += 1
        elif values["Naive"] < values["KMP"]:
            comparisons["Naive faster"] += 1
        else:
            comparisons["Equal"] += 1
        minimum = min(values.values())
        winners = [algorithm for algorithm in ALGORITHMS if values[algorithm] == minimum]
        if len(winners) == 1:
            fastest[winners[0]] += 1
        else:
            fastest["Tied cells"] += 1

    family_medians: dict[str, dict[str, int]] = {}
    family_rows: list[str] = []
    family_win_rows: list[str] = []
    for family in FAMILY_ORDER:
        ids = [cell for cell in range(93) if family_by_cell[cell] == family]
        family_medians[family] = {
            algorithm: int(statistics.median([timings[cell][algorithm] for cell in ids]))
            for algorithm in ALGORITHMS
        }
        kmp_wins = sum(timings[cell]["KMP"] < timings[cell]["Naive"] for cell in ids)
        naive_wins = sum(timings[cell]["Naive"] < timings[cell]["KMP"] for cell in ids)
        equal = len(ids) - kmp_wins - naive_wins
        family_rows.append(
            f"| `{family}` | {len(ids)} | "
            + " | ".join(fmt_ns(family_medians[family][algorithm]) for algorithm in ALGORITHMS)
            + " |"
        )
        family_win_rows.append(
            f"| `{family}` | {kmp_wins} | {naive_wins} | {equal} |"
        )

    adversarial_rows = []
    for family in ("near_worst_case", "repeated_prefix_no_match"):
        ids = [cell for cell in range(93) if family_by_cell[cell] == family]
        ratios = [timings[cell]["Naive"] / timings[cell]["KMP"] for cell in ids]
        rk_ratios = [timings[cell]["Naive"] / timings[cell]["Rabin-Karp"] for cell in ids]
        adversarial_rows.append(
            f"| `{family}` | {sum(timings[cell]['KMP'] < timings[cell]['Naive'] for cell in ids)}/{len(ids)} | "
            f"{ratio_summary(ratios)} | {ratio_summary(rk_ratios)} |"
        )

    parameter_tables = []
    for label, field in (
        ("Text length n", "text_length"),
        ("Pattern length m", "pattern_length"),
        ("Alphabet size", "alphabet_size"),
    ):
        grouped: dict[str, list[int]] = defaultdict(list)
        for cell_id, row in by_cell.items():
            if row["KMP"]["family"] == "random":
                grouped[row["KMP"][field]].append(cell_id)
        rows = [f"### Random family by {label.lower()}", "", f"| {label} | KMP median (ns) | Naive median (ns) | RK median (ns) | KMP faster than Naive |", "|---:|---:|---:|---:|---:|"]
        for value in sorted(grouped, key=int):
            ids = grouped[value]
            medians = {
                algorithm: int(statistics.median([timings[cell][algorithm] for cell in ids]))
                for algorithm in ALGORITHMS
            }
            wins = sum(timings[cell]["KMP"] < timings[cell]["Naive"] for cell in ids)
            rows.append(
                f"| {int(value):,} | {fmt_ns(medians['KMP'])} | {fmt_ns(medians['Naive'])} | "
                f"{fmt_ns(medians['Rabin-Karp'])} | {wins}/{len(ids)} |"
            )
        parameter_tables.extend(rows + [""])

    diagnostics_by_family = defaultdict(lambda: Counter())
    diagnostic_by_cell = {}
    for row in diagnostics:
        cell_id = int(row["cell_id"])
        family = family_by_cell[cell_id]
        target = diagnostics_by_family[family]
        for key in (
            "hash_candidate_count",
            "false_collision_count",
            "verification_symbol_comparisons",
            "match_count",
        ):
            target[key] += int(row[key])
        diagnostic_by_cell[cell_id] = row
    overall_diagnostics = Counter()
    for values in diagnostics_by_family.values():
        overall_diagnostics.update(values)
    diagnostic_rows = [
        f"| `{family}` | {values['hash_candidate_count']:,} | {values['false_collision_count']:,} | "
        f"{values['verification_symbol_comparisons']:,} | {values['match_count']:,} |"
        for family, values in ((name, diagnostics_by_family[name]) for name in FAMILY_ORDER)
    ]

    dna_rows = [row for row in manifest if row["family"] == "dna"]
    dna_rows.sort(key=lambda row: int(row["pattern_length"]))
    dna_table = [
        "| Pattern (bases) | m (bytes) | Insert offset | Matches | KMP median (ns) | Naive median (ns) | RK median (ns) | Pattern FNV-1a |",
        "|---|---:|---:|---:|---:|---:|---:|---|",
    ]
    for row in dna_rows:
        cell_id = int(row["cell_id"])
        pattern = bytes.fromhex(row["pattern_hex"]).decode("ascii")
        matches = int(by_cell[cell_id]["KMP"]["match_count"])
        dna_table.append(
            f"| `{pattern}` | {len(pattern)} | {int(row['planted_offset']):,} | {matches} | "
            f"{fmt_ns(timings[cell_id]['KMP'])} | {fmt_ns(timings[cell_id]['Naive'])} | "
            f"{fmt_ns(timings[cell_id]['Rabin-Karp'])} | `{row['pattern_checksum_fnv1a64']}` |"
        )

    write_chart(chart_path, family_medians, dna_rows, timings)
    chart_relative = Path(chart_path).name
    dna_checksum = dna_rows[0]["dna_corpus_checksum_fnv1a64"]
    text = f"""# Phân tích benchmark Week 2 — Phase 3

**Ngày chạy:** 14/12/2026<br>
**Source commit:** `{metadata['commit_sha']}`<br>
**Phạm vi:** 93 core cells; không gồm 600-case research reproduction.

## Phương pháp và môi trường

Em chạy cùng input cho KMP, Naive và Rabin–Karp. Mỗi thuật toán/cell có một warm-up và 9 lượt đo bằng `std::chrono::steady_clock`; thứ tự thuật toán xoay vòng. Search call gồm preprocessing và tạo vector kết quả; sinh input, oracle, checksum, ghi file và in kết quả nằm ngoài timer. Không bỏ outlier. Raw timings và metadata ở [`benchmark-full/`](../../evidence/week-2/benchmark-full/), regression output ở [`phase3-validation-2026-12-14.txt`](../../evidence/week-2/phase3-validation-2026-12-14.txt).

| Trường | Giá trị |
|---|---|
| Cells / measured timings | 93 / 2.511 (93 × 3 × 9) |
| Raw / summary / RK diagnostic rows | {len(raw):,} / {len(summary):,} / {len(diagnostics):,} |
| Compiler / flags | {metadata['compiler']} / `{metadata['build_flags']}` |
| Máy / hệ điều hành | {metadata['cpu']} / {metadata['os']} |
| Nguồn điện tại lượt chạy | {metadata['power_source']} |
| Source commit đo benchmark | `{metadata['commit_sha']}` |
| DNA corpus chung | 1 MiB; FNV-1a 64 `{dna_checksum}` |

Mỗi median được tính lại từ 9 raw samples. Input checksum là FNV-1a 64-bit để nhận diện input, không phải checksum mật mã. `std::uniform_int_distribution` có thể cho dãy khác giữa các thư viện chuẩn; manifest lưu seed và checksum của input thực tế để đối chiếu.

## Tóm tắt theo từng cell

KMP có median thấp hơn Naive ở **{comparisons['KMP faster']}** cells; Naive thấp hơn ở **{comparisons['Naive faster']}**; bằng nhau ở **{comparisons['Equal']}**. Thuật toán có median thấp nhất duy nhất là KMP ở **{fastest['KMP']}**, Naive ở **{fastest['Naive']}**, Rabin–Karp ở **{fastest['Rabin-Karp']}** cells; không có cell hòa.

| Family | Cells | KMP median của cell medians (ns) | Naive (ns) | Rabin–Karp (ns) |
|---|---:|---:|---:|---:|
{chr(10).join(family_rows)}

| Family | KMP nhanh hơn Naive | Naive nhanh hơn KMP | Bằng nhau |
|---|---:|---:|---:|
{chr(10).join(family_win_rows)}

Các median family là median của median từng cell, không phải phép đo tổng hợp một input đại diện. Hình dưới dùng trục log cho family để thể hiện độ chênh lệch; panel DNA tách riêng theo pattern length.

![Median benchmark theo family và DNA pattern length](../../evidence/week-2/benchmark-full/{chart_relative})

## Input adversarial và speedup quan sát

Speedup ở bảng là tỷ số median `Naive / KMP` hoặc `Naive / Rabin–Karp` theo từng cell; trên 1× nghĩa là thuật toán ở mẫu số nhanh hơn Naive.

| Family | KMP thắng Naive | Naive/KMP | Naive/Rabin–Karp |
|---|---:|---:|---:|
{chr(10).join(adversarial_rows)}

Trong hai họ adversarial, KMP nhanh hơn Naive trên cả 24 cells. Ở họ near-worst-case, pattern dài có thể làm chi phí Naive tăng mạnh do mỗi vị trí thử so sánh tiền tố lặp dài trước mismatch cuối. Họ repeated-prefix/no-match cho cùng xu hướng vì Naive lặp lại nhiều phép so sánh; KMP giữ `i` và lùi trạng thái qua failure links. Đây là các input được cấu tạo cho mẫu hành vi đó, không đại diện mọi văn bản.

## Thay đổi theo kích thước trong random family

Các bảng dưới tổng hợp median theo từng trục tham số, giữ các tham số khác trong ma trận đã sinh. Chúng mô tả những input và máy chạy này; không tách riêng ảnh hưởng nhân quả hay đưa ra quy luật cho mọi implementation.

{chr(10).join(parameter_tables)}

Naive thường có median thấp hơn KMP trong random family (KMP không thắng ở 48/48 cells). Trên input ngẫu nhiên nhiều alphabet, nhiều start position thất bại sớm ở ký tự đầu; vòng lặp đơn giản của Naive tránh preprocessing prefix table. Với alphabet nhỏ, prefix trùng nhiều hơn nên median của Naive tăng rõ. Khi `n` tăng, thời gian mọi thuật toán tăng theo lượng text cần quét; thay đổi `m` trong random family nhỏ hơn hiệu ứng `n` trong các median nhóm này. Rabin–Karp phải hash cửa sổ và cập nhật rolling hash ở mọi vị trí, nên chi phí cố định có thể lớn hơn các mismatch sớm của Naive.

## DNA: năm pattern trên cùng corpus

Mọi dòng dưới dùng cùng text dài 1 MiB, cùng checksum corpus `{dna_checksum}`, với 5 pattern được chèn trước khi tạo cells. Generator test xác nhận mỗi pattern có mặt tại offset đã ghi; runner so output của ba thuật toán với Naive oracle trên toàn corpus. Pattern length 8 có thêm ngẫu nhiên 19 lần xuất hiện, tổng 20; các pattern còn lại mỗi pattern có một match trong lần chạy này.

{chr(10).join(dna_table)}

Thời gian KMP nằm trong khoảng **{fmt_ns(min(timings[int(row['cell_id'])]['KMP'] for row in dna_rows))}–{fmt_ns(max(timings[int(row['cell_id'])]['KMP'] for row in dna_rows))} ns**, Naive **{fmt_ns(min(timings[int(row['cell_id'])]['Naive'] for row in dna_rows))}–{fmt_ns(max(timings[int(row['cell_id'])]['Naive'] for row in dna_rows))} ns**, và Rabin–Karp **{fmt_ns(min(timings[int(row['cell_id'])]['Rabin-Karp'] for row in dna_rows))}–{fmt_ns(max(timings[int(row['cell_id'])]['Rabin-Karp'] for row in dna_rows))} ns**. Scan 1 MiB chiếm phần lớn thời gian quan sát; đổi pattern length không tạo xu hướng tuyến tính rõ ở năm điểm này.

## Rabin–Karp diagnostics

Diagnostics được thu ở lượt riêng không instrument timing. Trên 93 cells có {overall_diagnostics['hash_candidate_count']:,} hash candidates, {overall_diagnostics['false_collision_count']:,} false collisions, {overall_diagnostics['verification_symbol_comparisons']:,} verification comparisons và {overall_diagnostics['match_count']:,} true matches. Không thấy false collision trong bộ input này; điều đó không loại bỏ khả năng collision ở input/hash khác.

| Family | Candidates | False collisions | Verification comparisons | True matches |
|---|---:|---:|---:|---:|
{chr(10).join(diagnostic_rows)}

Dense output tạo {diagnostics_by_family['dense_output']['match_count']:,} true matches và {diagnostics_by_family['dense_output']['verification_symbol_comparisons']:,} byte comparisons trong verifier. Mỗi match được so đủ `m` bytes; do đó Rabin–Karp vẫn trả chi phí xác minh `O(m·occ)` khi output dày, cộng scan/hash và tạo output. Trong ma trận này verifier không gặp false candidate, nhưng complexity vẫn phải tính thêm `O(m·c)` khi có `c` false collisions.

## So với complexity draft

- KMP được dự kiến `O(n+m+occ)`. Trên near-worst và repeated-prefix, KMP thắng Naive ở toàn bộ cells; trong random, preprocessing/constant factors khiến KMP thua Naive dù cận tiệm cận của KMP tốt hơn ở worst case.
- Naive có worst-case `O(nm)`. Chênh lệch tăng lên ở các input adversarial dài và có prefix lặp; trên random nhiều mismatch đầu, phép so sánh đơn giản có thể rẻ hơn preprocessing KMP.
- Rabin–Karp có bound `O(n+m+m·occ+m·c)` cho implementation có byte-by-byte verification. Dense output làm `m·occ` đáng kể; hash base cố định 257 modulo `2^64` không tự bảo đảm expected-linear runtime.

Không thuật toán nào thắng mọi family: KMP có lợi trên các input tiền tố adversarial; Naive có hằng số nhỏ khi mismatch sớm; Rabin–Karp thấp nhất trong nhiều cell random/DNA ở lần chạy này nhưng trả chi phí verification cao ở output dày.

## Giới hạn

- Đây là một lần chạy trên một laptop Windows 10, Intel i5-12450H, GCC 16.2.0, AC online. Không cố định CPU frequency, nền hệ thống hoặc nhiệt độ; median chín lượt giảm ảnh hưởng một sample nhưng không loại nhiễu môi trường.
- Raw timings được giữ nguyên; không loại outlier. So sánh tuyệt đối phụ thuộc implementation baseline, compiler, build flags, phần cứng và sinh input.
- `std::uniform_int_distribution` không đảm bảo cùng dãy giữa các implementation thư viện chuẩn. Seed cộng input manifest checksums ghi rõ input thực tế; FNV-1a là checksum không mật mã.
- Core matrix có alphabet tối đa 256. Research reproduction 600 cases, alphabet 320 với `uint16_t`, và optimization experiments chưa chạy. Không suy kết quả này sang research paper hay tuyên bố thuật toán luôn nhanh hơn.
"""
    markdown_path.parent.mkdir(parents=True, exist_ok=True)
    markdown_path.write_text(text, encoding="utf-8")


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("--input-dir", type=Path, required=True)
    parser.add_argument("--markdown", type=Path, required=True)
    parser.add_argument("--chart", type=Path, required=True)
    args = parser.parse_args()
    analyze(args.input_dir, args.markdown, args.chart)
    print(f"[PASS] analysis written: {args.markdown}")
    print(f"[PASS] chart written: {args.chart}")


if __name__ == "__main__":
    main()
