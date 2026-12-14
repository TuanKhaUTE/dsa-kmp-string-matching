# Week 3 plan — research reproduction and measured optimization

**Status:** Planning only; no Week 3 implementation or experiments have started.<br>
**Updated:** 14/12/2026

## 1. Reproduce the 600-case research experiment

- Retrieve the exact paper, input protocol, baseline implementations and quantitative claim to be checked.
- Record each independent variable, 10 alphabet sizes, 6 pattern lengths, 10 seeds and insertion protocol before running.
- Implement a symbol-level `uint16_t` kernel that represents symbols 0–319 directly. Do not encode a 320-symbol alphabet in bytes or UTF-8.
- Verify generator dimensions, checksums and planted positions; validate outputs against an independent oracle before timing.
- Run the planned 600 cases under the paper’s conditions as closely as possible; archive raw timings, environment metadata and validation output without replacing Week 2 artifacts.
- Compare measured counts/rates with the paper’s quantitative claim, state discrepancies and list deviations from the original protocol.

## 2. One optimization experiment

- Choose one implementation-level change and preserve a correctness baseline.
- Define the hypothesis, input families, compiler/build flags, warm-up/repetition count and metric before measuring.
- Collect before/after raw observations on identical inputs and environment; report medians and spread without deleting outliers.
- Run correctness tests before and after. Explain whether the change affects constants, asymptotic bounds, memory, or output cost.

## 3. Empirical versus theoretical analysis

- Relate measured families to the invariants and complexity derivations for KMP, Naive and Rabin–Karp.
- Discuss random early mismatch, repeated-prefix adversarial input, dense output, collision verification and DNA inputs separately.
- Keep output cost `O(occ)` distinct from Rabin–Karp verification costs `O(m*occ)` and `O(m*c)`.
- Do not extrapolate from one machine or one finite input set; record compiler, hardware, OS, seed, corpus identity and limitations.

## 4. Personal tasks before making any completion claim

- Read the source and paper independently; record actual study/work hours rather than tool execution time.
- Complete an unaided walkthrough and a live modification/bug-fix exercise; keep personal notes in the student’s own words.
- Write an individual AI reflection and confirm the portal declaration.

This plan does not authorize or claim that Week 3 has started.
