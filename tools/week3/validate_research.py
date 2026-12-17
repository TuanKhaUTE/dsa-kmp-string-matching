"""Validate research CSVs, optionally regenerate inputs and create summary."""

import argparse
import csv
import subprocess
import tempfile
from pathlib import Path

LENGTHS = (32, 64, 128, 256, 512, 1024)
ALPHABETS = (2, 4, 6, 8, 10, 20, 40, 80, 160, 320)
ALGORITHMS = ("kmp", "naive", "rabin_karp")
SEED_BASE = 0x4B4D505F50415045
HEADERS = {
    "manifest": "case_id,text_length,pattern_length,alphabet,replicate,seed,text_checksum,pattern_checksum,match_count,match_checksum,planted_offsets",
    "raw": "case_id,algorithm,run_index,elapsed_ns,match_count,match_checksum",
    "diagnostics": "case_id,hash_candidates,false_collisions,verification_comparisons,match_count",
    "summary": "case_id,algorithm,median_ns,mean_ns,min_ns,max_ns,match_count",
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
        require(reader.fieldnames == HEADERS[name].split(","), f"{name}: header")
        rows = list(reader)
    require(all(None not in row and None not in row.values() for row in rows),
            f"{name}: malformed row")
    return rows


def validate(manifest, raw, diagnostics, count):
    require(len(manifest) == count, "manifest count")
    cases = {}
    for row in manifest:
        case = number(row["case_id"])
        require(case < count and case not in cases, "manifest duplicate or invalid id")
        m, alphabet, replicate = LENGTHS[case // 100], ALPHABETS[(case // 10) % 10], case % 10
        actual = (number(row["text_length"]), number(row["pattern_length"]),
                  number(row["alphabet"]), number(row["replicate"]), number(row["seed"]))
        require(actual == (1000000, m, alphabet, replicate, SEED_BASE + case), "matrix or seed")
        for key in ("text_checksum", "pattern_checksum", "match_checksum"):
            require(number(row[key]) < 2**64, f"{key} range")
        require(number(row["match_count"]) >= 100, "too few matches")
        offsets = [number(x) for x in row["planted_offsets"].split(";")]
        require(len(offsets) == 100 and offsets[-1] + m <= 1000000 and
                all(b >= a + m for a, b in zip(offsets, offsets[1:])), "planted offsets")
        cases[case] = row
    require(set(cases) == set(range(count)), "missing cases")
    groups = {}
    for row in raw:
        case, run = number(row["case_id"]), number(row["run_index"])
        algorithm = row["algorithm"]
        require(case in cases and algorithm in ALGORITHMS and run < 9, "raw key")
        key = (case, algorithm, run)
        require(key not in groups, "duplicate raw row")
        ns = number(row["elapsed_ns"])
        require(ns > 0, "nonpositive timing")
        require(all(row[k] == cases[case][k] for k in ("match_count", "match_checksum")),
                "raw match disagreement")
        groups[key] = ns
    require(len(groups) == count * 27, "missing raw rows")
    seen = set()
    for row in diagnostics:
        case = number(row["case_id"])
        require(case in cases and case not in seen, "diagnostic key")
        seen.add(case)
        matches = number(row["match_count"])
        candidates = number(row["hash_candidates"])
        false = number(row["false_collisions"])
        comparisons = number(row["verification_comparisons"])
        m = number(cases[case]["pattern_length"])
        require(matches == number(cases[case]["match_count"]) and candidates == matches + false
                and m * matches + false <= comparisons <= m * candidates, "diagnostic counts")
    require(len(seen) == count, "missing diagnostics")
    summary = []
    for case in range(count):
        for algorithm in ALGORITHMS:
            times = sorted(groups[case, algorithm, run] for run in range(9))
            summary.append(dict(zip(HEADERS["summary"].split(","),
                map(str, (case, algorithm, times[4], f"{sum(times)/9:.6f}",
                          times[0], times[-1], cases[case]["match_count"])))))
    return summary


def validate_summary(actual, expected):
    require(actual == expected, "summary mismatch")


def negative_tests(manifest, raw, diagnostics, count, summary):
    mutations = [
        (manifest[:-1], raw, diagnostics),
        (manifest + [manifest[0]], raw, diagnostics),
        ([dict(manifest[0], alphabet="256")] + manifest[1:], raw, diagnostics),
        (manifest, raw[:-1], diagnostics),
        (manifest, raw + [raw[0]], diagnostics),
        (manifest, [dict(raw[0], elapsed_ns="-1")] + raw[1:], diagnostics),
        (manifest, [dict(raw[0], match_count="0")] + raw[1:], diagnostics),
        (manifest, raw, diagnostics[:-1]),
        (manifest, raw, [dict(diagnostics[0], false_collisions="999999")] + diagnostics[1:]),
    ]
    for args in mutations:
        try:
            validate(*args, count)
        except ValueError:
            continue
        raise ValueError("negative mutation accepted")
    altered = [dict(summary[0], median_ns="0")] + summary[1:]
    try:
        validate_summary(altered, summary)
    except ValueError:
        return len(mutations) + 1
    raise ValueError("summary mutation accepted")


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("directory", type=Path)
    parser.add_argument("--count", type=int, default=600)
    parser.add_argument("--summarize", action="store_true")
    parser.add_argument("--runner", type=Path)
    args = parser.parse_args()
    require(0 < args.count <= 600, "count range")
    manifest, raw, diagnostics = (read_rows(args.directory, x)
                                  for x in ("manifest", "raw", "diagnostics"))
    summary = validate(manifest, raw, diagnostics, args.count)
    if args.summarize:
        with (args.directory / "summary.csv").open("x", encoding="utf-8", newline="") as stream:
            writer = csv.DictWriter(stream, fieldnames=HEADERS["summary"].split(","))
            writer.writeheader()
            writer.writerows(summary)
    validate_summary(read_rows(args.directory, "summary"), summary)
    negatives = negative_tests(manifest, raw, diagnostics, args.count, summary)
    if args.runner:
        with tempfile.TemporaryDirectory() as temp:
            target = Path(temp) / "regenerated"
            subprocess.run([str(args.runner.resolve()), str(target), str(args.count),
                            "manifest-only"], check=True)
            require(read_rows(target, "manifest") == manifest, "regeneration mismatch")
    print(f"PASS cases={len(manifest)} raw={len(raw)} summary={len(summary)} "
          f"diagnostics={len(diagnostics)} negative_tests={negatives} "
          f"regenerated={bool(args.runner)}")


if __name__ == "__main__":
    main()
