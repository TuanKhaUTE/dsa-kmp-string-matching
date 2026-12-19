"""Recalculate saved measurements and compare independently computed input fingerprints.

The C++ helper reuses input generators only. It computes FNV, reference matches,
source comparison counts and rolling-hash diagnostics separately from the runners.
"""

import argparse
import csv
import json
import statistics
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
EVIDENCE = ROOT / "docs/evidence"


def read(path):
    with path.open(encoding="utf-8-sig", newline="") as stream:
        return list(csv.DictReader(stream))


def fnv_bytes(data):
    value = 14695981039346656037
    for byte in data:
        value = ((value ^ byte) * 1099511628211) & ((1 << 64) - 1)
    return f"{value:016x}"


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--fingerprints", type=Path, required=True)
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    errors = []

    def check(condition, message):
        if not condition:
            errors.append(message)

    fingerprints = {}
    for row in read(args.fingerprints):
        key = row["suite"], int(row["id"])
        check(key not in fingerprints, f"duplicate fingerprint {key}")
        fingerprints[key] = row

    def indexed(rows, key, label):
        result = {}
        for row in rows:
            k = key(row)
            check(k not in result, f"{label} duplicate {k}")
            result[k] = row
        return result

    def check_fingerprint(suite, case, row):
        fp = fingerprints.get((suite, case))
        check(fp is not None, f"{suite} missing fingerprint {case}")
        if fp is None:
            return None
        if suite == "week2":
            pairs = {"text_checksum_fnv1a64": fp["text_hash"],
                     "pattern_checksum_fnv1a64": fp["pattern_hash"],
                     "input_checksum_fnv1a64": fp["framed_hash"],
                     "dna_corpus_checksum_fnv1a64": fp["dna_hash"]}
        else:
            pairs = {"text_checksum": str(int(fp["text_hash"], 16)),
                     "pattern_checksum": str(int(fp["pattern_hash"], 16)),
                     "match_count": fp["matches"], "match_checksum": fp["position_hash"]}
        for field, value in pairs.items():
            check(row[field] == value, f"{suite} {case} fingerprint {field}")
        return fp

    def timed_suite(name, directory, manifest_name, algorithms, cases, first_run):
        manifest = indexed(read(directory / manifest_name), lambda r: int(r["cell_id" if name == "week2" else "case_id"]), name + " manifest")
        check(set(manifest) == set(range(cases)), f"{name} manifest ids")
        raw = read(directory / "raw.csv")
        summary = indexed(read(directory / "summary.csv"),
                          lambda r: (int(r["cell_id" if name == "week2" else "case_id"]), r["algorithm"]), name + " summary")
        times = defaultdict(dict)
        for row in raw:
            case = int(row["cell_id" if name == "week2" else "case_id"])
            alg, run = row["algorithm"], int(row["run_index"])
            key = case, alg
            check(case in manifest and alg in algorithms and first_run <= run < first_run + 9, f"{name} raw key {key}/{run}")
            check(run not in times[key], f"{name} duplicate run {key}/{run}")
            ns = int(row["elapsed_ns"])
            check(ns > 0, f"{name} nonpositive timing {key}/{run}")
            times[key][run] = ns
            fp = fingerprints.get((name, case))
            if fp:
                check(row["match_count"] == fp["matches"], f"{name} raw matches {key}")
                if name != "week2":
                    check(row["match_checksum"] == fp["position_hash"], f"{name} raw positions {key}")
            if name == "week2" and case in manifest:
                for field in ("input_case_id", "family", "seed", "text_length", "pattern_length",
                              "alphabet_size", "text_checksum_fnv1a64", "pattern_checksum_fnv1a64",
                              "input_checksum_fnv1a64", "dna_corpus_checksum_fnv1a64", "planted_offset"):
                    check(row[field] == manifest[case][field], f"{name} raw manifest {case}/{field}")
        expected_keys = {(i, alg) for i in range(cases) for alg in algorithms}
        check(set(times) == expected_keys and set(summary) == expected_keys, f"{name} key matrix")
        medians, means = {}, {}
        for key in expected_keys:
            samples = times[key]
            check(set(samples) == set(range(first_run, first_run + 9)), f"{name} runs {key}")
            if not samples or key not in summary:
                continue
            values = list(samples.values())
            median, mean = statistics.median(values), statistics.mean(values)
            medians[key], means[key] = median, mean
            row = summary[key]
            check(float(row["median_ns"]) == median, f"{name} median {key}")
            check(row["match_count"] == manifest[key[0]]["match_count"] if name != "week2" else
                  row["match_count"] == fingerprints["week2", key[0]]["matches"], f"{name} summary matches {key}")
            if name != "week2":
                check(abs(float(row["mean_ns"]) - mean) <= 0.000001, f"{name} mean {key}")
                check(int(row["min_ns"]) == min(values) and int(row["max_ns"]) == max(values), f"{name} range {key}")
        for case, row in manifest.items():
            fp = check_fingerprint(name, case, row)
            if name == "week2" and fp:
                check(int(summary[case, "KMP"]["match_count"]) == int(fp["matches"]), f"week2 summary matches {case}")
                pattern = bytes.fromhex(row["pattern_hex"])
                check(len(pattern) == int(row["pattern_length"]), f"week2 pattern length {case}")
                check(fnv_bytes(pattern) == row["pattern_checksum_fnv1a64"], f"week2 pattern hex {case}")
        return manifest, medians, means, len(raw)

    w2, w2med, _, w2raw = timed_suite("week2", EVIDENCE / "week-2/benchmark-full", "input_manifest.csv", ("KMP", "Naive", "Rabin-Karp"), 93, 1)
    research, rmed, rmean, rraw = timed_suite("research", EVIDENCE / "week-3/research-full", "manifest.csv", ("kmp", "naive", "rabin_karp"), 600, 0)
    for suite, directory, filename, count in (
        ("week2", EVIDENCE / "week-2/benchmark-full", "rabin_karp_diagnostics.csv", 93),
        ("research", EVIDENCE / "week-3/research-full", "diagnostics.csv", 600)):
        diag = indexed(read(directory / filename), lambda r: int(r["cell_id" if suite == "week2" else "case_id"]), suite + " diagnostics")
        check(set(diag) == set(range(count)), f"{suite} diagnostic ids")
        fields = (("hash_candidate_count", "false_collision_count", "verification_symbol_comparisons")
                  if suite == "week2" else ("hash_candidates", "false_collisions", "verification_comparisons"))
        for case, row in diag.items():
            fp = fingerprints.get((suite, case))
            if fp:
                for field, source in zip(fields, ("candidates", "collisions", "verification")):
                    check(row[field] == fp[source], f"{suite} diagnostic {case}/{field}")
                check(row["match_count"] == fp["matches"], f"{suite} diagnostic matches {case}")

    directory = EVIDENCE / "week-3/optimization-full"
    manifest = indexed(read(directory / "manifest.csv"), lambda r: int(r["case_id"]), "optimization manifest")
    diagnostics = indexed(read(directory / "diagnostics.csv"), lambda r: int(r["case_id"]), "optimization diagnostics")
    summary = indexed(read(directory / "summary.csv"), lambda r: int(r["case_id"]), "optimization summary")
    raw = read(directory / "raw.csv")
    times = defaultdict(dict)
    for row in raw:
        case, version, run = int(row["case_id"]), row["version"], int(row["run_index"])
        key = case, version
        check(case in manifest and version in ("before", "after") and 0 <= run < 9, f"optimization raw key {key}/{run}")
        check(run not in times[key], f"optimization duplicate {key}/{run}")
        batch = int(row["batch"])
        check(batch == (1000 if int(manifest[case]["text_length"]) < 32 else 1), f"optimization batch {case}")
        check(int(row["elapsed_ns"]) > 0, f"optimization duration {key}")
        times[key][run] = int(row["elapsed_ns"]) / batch
        check(all(row[f] == manifest[case][f] for f in ("match_count", "match_checksum")), f"optimization result {key}")
    check(set(manifest) == set(diagnostics) == set(summary) == set(range(622)), "optimization ids")
    groups = defaultdict(list)
    cmp_before = cmp_after = fallbacks = 0
    for case, row in manifest.items():
        suite = "research" if case < 600 else "extra"
        fp = check_fingerprint(suite, case, row)
        if case < 600:
            for field in ("text_length", "pattern_length", "alphabet", "seed", "text_checksum", "pattern_checksum", "match_count", "match_checksum"):
                check(row[field] == research[case][field], f"optimization research manifest {case}/{field}")
        d = diagnostics[case]
        if fp:
            for field, source in (("before_search_comparisons", "before_comparisons"),
                                  ("after_search_comparisons", "after_comparisons"),
                                  ("before_failure_transitions", "fallbacks"),
                                  ("after_failure_transitions", "fallbacks")):
                check(d[field] == fp[source], f"optimization diagnostic {case}/{field}")
        cmp_before += int(d["before_search_comparisons"])
        cmp_after += int(d["after_search_comparisons"])
        fallbacks += int(d["after_failure_transitions"])
        for version in ("before", "after"):
            check(set(times[case, version]) == set(range(9)), f"optimization runs {case}/{version}")
        b, a = (statistics.median(times[case, v].values()) for v in ("before", "after"))
        pct, speed = 100 * (b - a) / b, b / a
        status = "faster" if pct > 2 else "slower" if pct < -2 else "near"
        saved = summary[case]
        for field, value in (("before_median_ns", b), ("after_median_ns", a), ("speedup", speed), ("improvement_pct", pct)):
            check(abs(float(saved[field]) - value) <= 0.00000051, f"optimization {case}/{field}")
        check(saved["status"] == status and saved["family"] == row["family"], f"optimization status {case}")
        groups[row["family"]].append((status, speed))
    group_stats = {name: {"cases": len(values), "status": dict(Counter(v[0] for v in values)),
                          "median_speedup": statistics.median(v[1] for v in values)}
                   for name, values in groups.items()}
    all_speeds = [v[1] for group in groups.values() for v in group]
    w2wins = Counter()
    rwins = Counter()
    for i in range(93):
        k, n = w2med[i, "KMP"], w2med[i, "Naive"]
        w2wins["kmp" if k < n else "naive" if n < k else "tie"] += 1
        algs = ("KMP", "Naive", "Rabin-Karp")
        best = min(w2med[i, alg] for alg in algs)
        winners = [alg for alg in algs if w2med[i, alg] == best]
        w2wins["best_" + (winners[0] if len(winners) == 1 else "tie")] += 1
    for i in range(600):
        k, n = rmed[i, "kmp"], rmed[i, "naive"]
        rwins["kmp_vs_naive" if k < n else "naive_vs_kmp" if n < k else "tie_k_n"] += 1
        algs = ("kmp", "naive", "rabin_karp")
        best = min(rmed[i, alg] for alg in algs)
        winners = [alg for alg in algs if rmed[i, alg] == best]
        rwins["best_" + (winners[0] if len(winners) == 1 else "tie")] += 1
    rwins["kmp_vs_naive_mean"] = sum(rmean[i, "kmp"] < rmean[i, "naive"] for i in range(600))
    rwins["kmp_vs_naive_group_mean"] = sum(
        sum(rmean[i, "kmp"] for i in range(j, j + 10)) < sum(rmean[i, "naive"] for i in range(j, j + 10))
        for j in range(0, 600, 10))
    week2_groups = {}
    for family in sorted({r["family"] for r in w2.values()}):
        ids = [i for i, r in w2.items() if r["family"] == family]
        week2_groups[family] = {
            "cases": len(ids),
            "kmp_faster_than_naive": sum(w2med[i, "KMP"] < w2med[i, "Naive"] for i in ids),
            "naive_faster_than_kmp": sum(w2med[i, "Naive"] < w2med[i, "KMP"] for i in ids),
            "median_of_medians_ns": {alg: statistics.median(w2med[i, alg] for i in ids)
                                     for alg in ("KMP", "Naive", "Rabin-Karp")}}
    research_groups = {}
    for alphabet in sorted({int(r["alphabet"]) for r in research.values()}):
        ids = [i for i, r in research.items() if int(r["alphabet"]) == alphabet]
        research_groups[str(alphabet)] = {
            "cases": len(ids),
            "kmp_faster_than_naive": sum(rmed[i, "kmp"] < rmed[i, "naive"] for i in ids),
            "median_naive_over_kmp": statistics.median(rmed[i, "naive"] / rmed[i, "kmp"] for i in ids)}
    dna = [r for r in w2.values() if r["family"] == "dna"]
    check(len(dna) == 5 and len({r["dna_corpus_checksum_fnv1a64"] for r in dna}) == 1, "DNA corpus identity")
    check(len({r["text_checksum_fnv1a64"] for r in dna}) == 1, "DNA text identity")
    check(len({(r["alphabet"], r["pattern_length"]) for r in research.values()}) == 60, "research grid")
    result = {"status": "PASS" if not errors else "FAIL", "errors": errors[:100], "error_count": len(errors),
              "fingerprints": len(fingerprints),
              "week2": {"cases": len(w2), "raw": w2raw, "medians": len(w2med), "wins": dict(w2wins), "groups": week2_groups},
              "research": {"cases": len(research), "raw": rraw, "medians": len(rmed), "wins": dict(rwins), "alphabets": research_groups},
              "optimization": {"cases": len(manifest), "raw": len(raw), "summary": len(summary),
                               "groups": group_stats, "median_speedup": statistics.median(all_speeds),
                               "comparisons_before": cmp_before, "comparisons_after": cmp_after,
                               "fallbacks": fallbacks, "comparison_reduction_pct": 100 * (cmp_before-cmp_after)/cmp_before}}
    with args.output.open("x", encoding="utf-8") as stream:
        json.dump(result, stream, ensure_ascii=False, indent=2)
        stream.write("\n")
    print(json.dumps(result, ensure_ascii=False))
    if errors:
        raise SystemExit(1)


if __name__ == "__main__":
    main()
