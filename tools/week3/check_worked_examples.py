"""Check the teaching examples against the source-level KMP control flows."""
import json


def lps_of(pattern):
    lps = [0] * len(pattern)
    steps = []
    border = 0
    for i in range(1, len(pattern)):
        old = border
        while border and pattern[i] != pattern[border]:
            border = lps[border - 1]
        if pattern[i] == pattern[border]:
            border += 1
        lps[i] = border
        steps.append([i, old, border])
    return lps, steps


def search(text, pattern, after):
    if not pattern or len(pattern) > len(text):
        return [], []
    lps, _ = lps_of(pattern)
    j = 0
    matches, rows = [], []
    for i, symbol in enumerate(text):
        attempts = []

        def equal():
            result = symbol == pattern[j]
            attempts.append([j, result])
            return result

        if after:
            while True:
                if equal():
                    j += 1
                    break
                if not j:
                    break
                j = lps[j - 1]
        else:
            while j and not equal():
                j = lps[j - 1]
            if equal():
                j += 1
        hit = None
        if j == len(pattern):
            hit = i + 1 - j
            matches.append(hit)
            j = lps[j - 1]
        rows.append({"i": i, "symbol": symbol, "attempts": attempts,
                     "matched": j, "hit": hit})
    return matches, rows


def main():
    pattern, text = "ababaca", "abababxababaca"
    lps, steps = lps_of(pattern)
    assert lps == [0, 0, 1, 2, 3, 0, 1]
    before, b = search(text, pattern, False)
    after, a = search(text, pattern, True)
    assert before == after == [7]
    assert [x["matched"] for x in b] == [x["matched"] for x in a]
    assert [j for j, _ in a[6]["attempts"]] == [4, 2, 0]
    assert search("aaaaa", "aaa", True)[0] == [0, 1, 2]
    assert lps_of("abacab")[0] == [0, 0, 1, 0, 1, 2]
    assert search("abacababcabacab", "abacab", True)[0] == [0, 9]
    assert search("abc", "", True)[0] == []
    # Separate practice exercise and answer key in TEACHBACK_GUIDE.md.
    practice_lps, _ = lps_of("aabaa")
    practice_matches, practice_rows = search("aababaabaa", "aabaa", True)
    assert practice_lps == [0, 1, 0, 1, 2]
    assert practice_matches == [5]
    assert [j for j, _ in practice_rows[4]["attempts"]] == [4, 1, 0]
    print("Practice exercise PASS")
    print(json.dumps({"pattern": pattern, "text": text, "lps": lps,
                      "lps_steps": steps, "matches": after,
                      "before_comparisons": sum(len(x["attempts"]) for x in b),
                      "after_comparisons": sum(len(x["attempts"]) for x in a),
                      "before": b, "after": a}, indent=2))
    print("Worked examples PASS")


if __name__ == "__main__":
    main()
