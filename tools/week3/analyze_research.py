"""Summarize validated research timings and draw a dependency-free SVG chart."""

import argparse
import csv
import html
import statistics
from collections import Counter, defaultdict
from pathlib import Path

from validate_research import ALGORITHMS, ALPHABETS, LENGTHS, read_rows, validate, validate_summary


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("directory", type=Path)
    parser.add_argument("--report", type=Path, required=True)
    args = parser.parse_args()
    manifest, raw, diagnostics, summary = (read_rows(args.directory, x)
        for x in ("manifest", "raw", "diagnostics", "summary"))
    validate_summary(summary, validate(manifest, raw, diagnostics, 600))
    cases = {int(row["case_id"]): row for row in manifest}
    values = defaultdict(dict)
    for row in summary:
        values[int(row["case_id"])][row["algorithm"]] = (
            int(row["median_ns"]), float(row["mean_ns"]))

    def winners(metric, ids):
        result = Counter()
        for i in ids:
            times = values[i]
            best = min(times[a][metric] for a in ALGORITHMS)
            fastest = [a for a in ALGORITHMS if times[a][metric] == best]
            result[fastest[0] if len(fastest) == 1 else "tie"] += 1
        return result

    def ratio(i, metric=0):
        return values[i]["naive"][metric] / values[i]["kmp"][metric]

    def kmp_wins(ids, metric):
        return sum(ratio(i, metric) > 1 for i in ids)

    all_ids = sorted(cases)
    med_wins = kmp_wins(all_ids, 0)
    mean_wins = kmp_wins(all_ids, 1)
    grouped_mean = 0
    heat = {}
    for m in LENGTHS:
        for alphabet in ALPHABETS:
            ids = [i for i in all_ids if int(cases[i]["pattern_length"]) == m
                   and int(cases[i]["alphabet"]) == alphabet]
            grouped_mean += sum(values[i]["kmp"][1] for i in ids) < sum(values[i]["naive"][1] for i in ids)
            heat[m, alphabet] = statistics.median(ratio(i) for i in ids)

    lines = [
        "# Week 3 Phase 2 — Phân tích nghiên cứu",
        "",
        "Nguồn số liệu là [raw](../../evidence/week-3/research-full/raw.csv), "
        "[summary](../../evidence/week-3/research-full/summary.csv), "
        "[manifest](../../evidence/week-3/research-full/manifest.csv), "
        "[diagnostics](../../evidence/week-3/research-full/diagnostics.csv) và "
        "[metadata](../../evidence/week-3/research-full/metadata.json).",
        "",
        "## Kết quả chính",
        "",
        f"Theo median 9 lượt, KMP nhanh hơn Naive ở **{med_wins}/600** case. "
        f"Theo mean 9 lượt, con số là **{mean_wins}/600**. "
        f"Nếu lấy mean của 10 input trong mỗi tổ hợp, KMP nhanh hơn ở **{grouped_mean}/60** tổ hợp. "
        "Bài Amir et al. (2024) báo 3/600 cho exact matching và trình bày trung bình theo 10 test mỗi tổ hợp. "
        "Số đếm của lần chạy này không tái lập đúng claim 3/600. Cách tổng hợp theo tổ hợp cũng có đơn vị khác 600 case.",
        "",
        "| Nhanh nhất theo median | Số case |",
        "|---|---:|",
    ]
    counts = winners(0, all_ids)
    lines += [f"| {a} | {counts[a]} |" for a in (*ALGORITHMS, "tie")]
    lines += ["", "## Theo alphabet", "",
              "Tỷ số là thời gian Naive / KMP. Giá trị trên 1 nghĩa là KMP nhanh hơn.",
              "", "| Alphabet | KMP thắng Naive / 60 | Median tỷ số | Nhanh nhất KMP / Naive / RK |",
              "|---:|---:|---:|---|"]
    for alphabet in ALPHABETS:
        ids = [i for i in all_ids if int(cases[i]["alphabet"]) == alphabet]
        count = winners(0, ids)
        lines.append(f"| {alphabet} | {kmp_wins(ids, 0)} | "
                     f"{statistics.median(ratio(i) for i in ids):.3f} | "
                     f"{count['kmp']} / {count['naive']} / {count['rabin_karp']} "
                     f"(hòa {count['tie']}) |")
    lines += ["", "## Theo độ dài pattern", "",
              "| m | KMP thắng Naive / 100 | Median tỷ số |", "|---:|---:|---:|"]
    for m in LENGTHS:
        ids = [i for i in all_ids if int(cases[i]["pattern_length"]) == m]
        lines.append(f"| {m} | {kmp_wins(ids, 0)} | {statistics.median(ratio(i) for i in ids):.3f} |")
    low, high = min(all_ids, key=ratio), max(all_ids, key=ratio)
    near = sum(abs(ratio(i) - 1) < 0.02 for i in all_ids)
    matches = [int(row["match_count"]) for row in manifest]
    collisions = sum(int(row["false_collisions"]) for row in diagnostics)
    comparisons = sum(int(row["verification_comparisons"]) for row in diagnostics)
    collision_cases = [row for row in diagnostics if int(row["false_collisions"]) > 0]
    lines += [
        "", "![Tỷ số median Naive/KMP theo tổ hợp](../../evidence/week-3/research-full/ratios.svg)",
        "", "## Trường hợp đáng chú ý", "",
        f"- Tỷ số thấp nhất {ratio(low):.3f} ở case {low} "
        f"(m={cases[low]['pattern_length']}, alphabet={cases[low]['alphabet']}), "
        f"cao nhất {ratio(high):.3f} ở case {high} "
        f"(m={cases[high]['pattern_length']}, alphabet={cases[high]['alphabet']}). "
        f"Có {near} case cách tỷ số 1 dưới 0,02. Chênh lệch nhỏ có thể nhạy với nhiễu thời gian.",
        f"- Số match thực tế từ {min(matches)} đến {max(matches)}. RK ghi nhận {collisions} false collisions "
        f"và {comparisons:,} phép so sánh symbol khi xác minh.",
        "- KMP giữ prefix qua LPS nên có cận tuyến tính, nhưng có chi phí điều khiển và dựng LPS. "
        "Naive thường dừng sớm khi alphabet lớn. RK cập nhật hash mỗi cửa sổ và xác minh candidate, "
        "chi phí phụ thuộc số match và collision.",
        "- Máy, compiler, biểu diễn 16 bit, cách sinh input, implementation và cách đo đều khác bài báo. "
        "Bài báo đo Naive trước KMP, reserve output trước timer. Lần này xoay thứ tự, tính cấp phát output "
        "và preprocessing trong timer. Chưa thể quy riêng chênh lệch cho một nguyên nhân.",
        "- Đây là tái lập có điều chỉnh. Kết quả không chứng minh thứ hạng trên mọi máy hoặc mọi input. "
        "Không đo optimization Phase 3.",
        "", "## Nguồn và phương pháp", "",
        "[Amir et al. (2024)](https://doi.org/10.1007/s42979-024-02679-7) · "
        "[Protocol](RESEARCH_PROTOCOL.md).",
    ]
    if collision_cases:
        details = ", ".join(f"case {row['case_id']} ({row['false_collisions']})"
                            for row in collision_cases)
        lines.insert(lines.index("## Nguồn và phương pháp") - 1,
                     f"- False collision xuất hiện ở {details}. Verifier đã loại candidate sai "
                     "và cả ba thuật toán vẫn khớp oracle.")
    args.report.write_text("\n".join(lines) + "\n", encoding="utf-8")

    width, height = 850, 380
    svg = [f'<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="{height}" viewBox="0 0 {width} {height}">',
           '<rect width="100%" height="100%" fill="white"/>',
           '<g font-family="Arial,sans-serif" fill="#111" font-size="13">',
           '<text x="20" y="25" font-size="19">Median Naive / KMP by pattern and alphabet</text>',
           '<text x="20" y="46">Each cell is the median ratio of 10 inputs. Above 1 favors KMP.</text>']
    for j, alphabet in enumerate(ALPHABETS):
        svg.append(f'<text x="{110+j*70}" y="72" text-anchor="middle">{alphabet}</text>')
    for i, m in enumerate(LENGTHS):
        y = 82 + i * 40
        svg.append(f'<text x="58" y="{y+25}" text-anchor="end">{m}</text>')
        for j, alphabet in enumerate(ALPHABETS):
            value = heat[m, alphabet]
            color = "#c4e6d1" if value > 1 else "#f2d5b3"
            x = 76 + j * 70
            svg.append(f'<rect x="{x}" y="{y}" width="68" height="38" fill="{color}"/>')
            svg.append(f'<text x="{x+34}" y="{y+24}" text-anchor="middle">{value:.3f}</text>')
    svg += ['<text x="20" y="350">Rows: pattern length. Columns: alphabet size.</text>', '</g></svg>']
    (args.directory / "ratios.svg").write_text("\n".join(svg) + "\n", encoding="utf-8")
    print(f"Analysis written: median KMP wins {med_wins}/600, mean {mean_wins}/600, "
          f"group mean {grouped_mean}/60")


if __name__ == "__main__":
    main()
