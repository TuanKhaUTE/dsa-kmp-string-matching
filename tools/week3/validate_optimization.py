"""Validate paired KMP results. No benchmark values are produced without an After kernel."""

import argparse
import csv
import statistics
from pathlib import Path

HEADERS = {
    "manifest": "case_id,family,text_length,pattern_length,alphabet,seed,text_checksum,pattern_checksum,match_count,match_checksum",
    "raw": "case_id,version,run_index,elapsed_ns,batch,match_count,match_checksum",
    "diagnostics": "case_id,before_search_comparisons,before_failure_transitions,after_search_comparisons,after_failure_transitions",
    "summary": "case_id,family,before_median_ns,after_median_ns,speedup,improvement_pct,status",
}


def require(condition, message):
    if not condition:
        raise ValueError(message)


def number(value):
    require(value.isascii() and value.isdecimal(), f"invalid integer {value!r}")
    return int(value)


def read_rows(directory, name):
    with (directory / f"{name}.csv").open(encoding="utf-8", newline="") as stream:
        reader = csv.DictReader(stream)
        require(reader.fieldnames == HEADERS[name].split(","), f"{name} header")
        rows = list(reader)
    require(all(None not in row and None not in row.values() for row in rows), "malformed row")
    return rows


def validate(manifest, raw, diagnostics, count=622):
    require(len(manifest) == count, "manifest count")
    cases = {}
    for row in manifest:
        case = number(row["case_id"])
        require(case < count and case not in cases, "manifest id")
        family = ("research" if case < 600 else "random" if case < 604 else
                  "adversarial" if case < 608 else "repeated_prefix" if case < 612 else
                  "dense" if case < 616 else "edge")
        require(row["family"] == family, "family")
        for field in ("text_length", "pattern_length", "alphabet", "seed", "text_checksum",
                      "pattern_checksum", "match_count", "match_checksum"):
            require(number(row[field]) < 2**64, f"{field} range")
        if case < 600:
            require(number(row["text_length"]) == 1000000 and number(row["match_count"]) >= 100,
                    "research dimensions")
        cases[case] = row
    require(set(cases) == set(range(count)), "missing case")
    times = {}
    for row in raw:
        case, run = number(row["case_id"]), number(row["run_index"])
        version = row["version"]
        require(case in cases and version in ("before", "after") and run < 9, "raw key")
        key = case, version, run
        require(key not in times, "duplicate raw")
        elapsed, batch = number(row["elapsed_ns"]), number(row["batch"])
        expected_batch = 1000 if number(cases[case]["text_length"]) < 32 else 1
        require(elapsed > 0 and batch == expected_batch, "timing or batch")
        require(all(row[k] == cases[case][k] for k in ("match_count", "match_checksum")),
                "result mismatch")
        times[key] = elapsed / batch
    require(len(times) == count * 18, "missing raw")
    seen = set()
    for row in diagnostics:
        case = number(row["case_id"])
        require(case in cases and case not in seen, "diagnostic key")
        seen.add(case)
        n, m = number(cases[case]["text_length"]), number(cases[case]["pattern_length"])
        comparisons = number(row["before_search_comparisons"])
        fallbacks = number(row["before_failure_transitions"])
        after = number(row["after_search_comparisons"])
        after_fallbacks = number(row["after_failure_transitions"])
        require((n <= comparisons <= 3*n and fallbacks <= n) if 0 < m <= n else
                comparisons == fallbacks == 0, "diagnostic bounds")
        require(after == (n + after_fallbacks if 0 < m <= n else 0) and
                after_fallbacks == fallbacks and after <= comparisons, "After diagnostic bounds")
    require(len(seen) == count, "missing diagnostics")
    summary = []
    for case in range(count):
        before, after = (statistics.median(times[case, version, run] for run in range(9))
                         for version in ("before", "after"))
        improvement = 100 * (before - after) / before
        status = "faster" if improvement > 2 else "slower" if improvement < -2 else "near"
        summary.append(dict(zip(HEADERS["summary"].split(","), map(str, (
            case, cases[case]["family"], f"{before:.6f}", f"{after:.6f}",
            f"{before/after:.6f}", f"{improvement:.6f}", status)))))
    return summary


def check_research_manifest(manifest, research):
    original = {row["case_id"]: row for row in research}
    require(len(original) == 600, "research manifest count")
    for row in manifest[:600]:
        prior = original.get(row["case_id"])
        require(prior is not None, "research case missing")
        for field in ("text_length", "pattern_length", "alphabet", "seed", "text_checksum",
                      "pattern_checksum", "match_count", "match_checksum"):
            require(row[field] == prior[field], f"research {field} mismatch")


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("directory", type=Path)
    parser.add_argument("--research-manifest", type=Path, required=True)
    parser.add_argument("--summarize", action="store_true")
    args = parser.parse_args()
    manifest, raw, diagnostics = (read_rows(args.directory, name)
                                   for name in ("manifest", "raw", "diagnostics"))
    summary = validate(manifest, raw, diagnostics)
    with args.research_manifest.open(encoding="utf-8-sig", newline="") as stream:
        check_research_manifest(manifest, list(csv.DictReader(stream)))
    if args.summarize:
        with (args.directory / "summary.csv").open("x", encoding="utf-8", newline="") as stream:
            writer = csv.DictWriter(stream, fieldnames=HEADERS["summary"].split(","))
            writer.writeheader()
            writer.writerows(summary)
    require(read_rows(args.directory, "summary") == summary, "summary mismatch")
    print(f"PASS paired cases={len(manifest)} raw={len(raw)} summary={len(summary)}")


if __name__ == "__main__":
    main()
