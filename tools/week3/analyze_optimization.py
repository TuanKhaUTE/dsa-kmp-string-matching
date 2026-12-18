"""Summarize validated Phase 3 CSVs without changing timing evidence."""

import argparse
import csv
import json
import statistics
from collections import Counter
from pathlib import Path


def rows(directory, name):
    with (directory / (name + ".csv")).open(encoding="utf-8", newline="") as stream:
        return list(csv.DictReader(stream))


def describe(group):
    counts = Counter(row["status"] for row in group)
    return {
        "cases": len(group),
        "faster": counts["faster"],
        "near": counts["near"],
        "slower": counts["slower"],
        "median_speedup": statistics.median(float(row["speedup"]) for row in group),
    }


def chart(groups):
    # Horizontal bars diverge from speedup = 1. Axis range is fixed and labeled.
    scale, origin = 1500, 310
    parts = ['<svg xmlns="http://www.w3.org/2000/svg" width="700" height="430" viewBox="0 0 700 430">',
             '<rect width="700" height="430" fill="white"/>',
             '<g font-family="Arial,sans-serif" fill="#222" font-size="13">',
             '<text x="24" y="26" font-size="17">Median speedup by alphabet (research cases)</text>',
             '<text x="24" y="47">Before / After; each group has 60 cases</text>']
    for tick in (0.9, 1.0, 1.1, 1.2):
        x = origin + (tick - 1) * scale
        parts.append(f'<line x1="{x:.1f}" y1="61" x2="{x:.1f}" y2="375" stroke="#bbb"/>')
        parts.append(f'<text x="{x:.1f}" y="395" text-anchor="middle">{tick:.1f}</text>')
    for index, (alphabet, group) in enumerate(groups.items()):
        y = 68 + 30 * index
        value = group["median_speedup"]
        end = origin + (value - 1) * scale
        color = "#287e70" if value >= 1 else "#b94a48"
        parts.append(f'<text x="140" y="{y+15}" text-anchor="end">{alphabet}</text>')
        parts.append(f'<rect x="{min(origin, end):.1f}" y="{y}" width="{abs(end-origin):.1f}" height="19" fill="{color}"/>')
        parts.append(f'<text x="{max(origin, end)+5:.1f}" y="{y+15}">{value:.3f}</text>')
    parts.extend(['<text x="350" y="419" text-anchor="middle">Speedup</text>', '</g></svg>'])
    return "\n".join(parts)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("directory", type=Path)
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    summary, manifest, diagnostics = (rows(args.directory, name)
                                      for name in ("summary", "manifest", "diagnostics"))
    if len(summary) != 622 or len(manifest) != 622 or len(diagnostics) != 622:
        raise ValueError("Expected a validated 622-case dataset")
    families = {family: describe([r for r in summary if r["family"] == family])
                for family in dict.fromkeys(r["family"] for r in summary)}
    alphabets = {str(a): describe([summary[i] for i in range(600) if int(manifest[i]["alphabet"]) == a])
                 for a in (2, 4, 6, 8, 10, 20, 40, 80, 160, 320)}
    before = sum(int(r["before_search_comparisons"]) for r in diagnostics)
    after = sum(int(r["after_search_comparisons"]) for r in diagnostics)
    report = {
        "overall": describe(summary),
        "families": families,
        "research_alphabets": alphabets,
        "comparisons": {"before": before, "after": after, "reduction_pct": 100 * (before-after)/before,
                        "reduced_cases": sum(int(r["after_search_comparisons"]) < int(r["before_search_comparisons"]) for r in diagnostics),
                        "unchanged_cases": sum(int(r["after_search_comparisons"]) == int(r["before_search_comparisons"]) for r in diagnostics),
                        "before_fallbacks": sum(int(r["before_failure_transitions"]) for r in diagnostics),
                        "after_fallbacks": sum(int(r["after_failure_transitions"]) for r in diagnostics)},
        "best": max(summary, key=lambda r: float(r["speedup"])),
        "worst": min(summary, key=lambda r: float(r["speedup"])),
    }
    args.output.mkdir(parents=True, exist_ok=False)
    (args.output / "analysis.json").write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    (args.output / "speedup.svg").write_text(chart(alphabets) + "\n", encoding="utf-8")
    print("PASS analysis: 622 cases; wrote analysis.json and speedup.svg")


if __name__ == "__main__":
    main()
