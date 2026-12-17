#include "symbol_search.h"

#include <algorithm>
#include <cstdint>
#include <iostream>
#include <random>
#include <string>
#include <vector>

namespace {

using namespace symbol_search;
constexpr std::uint64_t kSeed = 0x5745454b33504831ULL;

// Independent checker: std::search is used only in tests. Advance by one to
// retain overlapping matches, and handle the project empty-pattern contract.
Positions oracle(const Sequence& text, const Sequence& pattern) {
    Positions result;
    if (pattern.empty()) return result;
    auto begin = text.begin();
    while (begin != text.end()) {
        const auto found = std::search(begin, text.end(), pattern.begin(), pattern.end());
        if (found == text.end()) break;
        result.push_back(static_cast<std::size_t>(found - text.begin()));
        begin = found + 1;
    }
    return result;
}

bool checkSearch(const Sequence& text, const Sequence& pattern,
                 const Positions& expected, const std::string& label) {
    if (oracle(text, pattern) != expected || kmpSearch(text, pattern) != expected ||
        naiveSearch(text, pattern) != expected ||
        rabinKarpSearch(text, pattern) != expected) {
        std::cerr << "[FAIL] " << label << " n=" << text.size()
                  << " m=" << pattern.size() << '\n';
        return false;
    }
    return true;
}

std::uint64_t hashForCollisionCheck(const Sequence& values) {
    std::uint64_t hash = 0;
    for (Symbol value : values) hash = hash * 65537 + value + 1;
    return hash;
}

bool checkLps(const Sequence& pattern) {
    const auto lps = buildLPS(pattern);
    if (lps.size() != pattern.size()) return false;
    for (std::size_t end = 0; end < pattern.size(); ++end) {
        std::size_t expected = 0;
        for (std::size_t length = 1; length <= end; ++length) {
            if (std::equal(pattern.begin(), pattern.begin() + length,
                           pattern.begin() + end + 1 - length)) {
                expected = length;
            }
        }
        if (lps[end] != expected) return false;
    }
    return true;
}

bool fixedTests() {
    if (!checkSearch({}, {}, {}, "both empty") ||
        !checkSearch({319}, {}, {}, "empty pattern") ||
        !checkSearch({}, {319}, {}, "empty text") ||
        !checkSearch({0}, {0, 1}, {}, "long pattern") ||
        !checkSearch({0, 255, 256, 319, 65535}, {256, 319}, {2}, "wide symbols") ||
        !checkSearch({319, 319, 319, 319, 319}, {319, 319, 319}, {0, 1, 2},
                     "overlap") ||
        !checkSearch({0, 319, 0, 319, 0}, {0, 319, 0}, {0, 2}, "zero overlap") ||
        !checkSearch({319, 0, 319}, {319}, {0, 2}, "single symbol") ||
        !checkSearch({1, 2, 3}, {4}, {}, "absent") ||
        !checkLps({}) || !checkLps({0, 319, 0, 256, 0, 319}) ||
        buildLPS({0, 319, 0, 256, 0, 319}) !=
            std::vector<std::size_t>{0, 0, 1, 0, 1, 2}) return false;

    Sequence alphabet;
    for (Symbol value = 0; value < 320; ++value) alphabet.push_back(value);
    if (!checkSearch(alphabet, {318, 319}, {318}, "alphabet 320")) return false;

    // The difference is the polynomial (base - 1)^4 = 2^64, which
    // vanishes modulo 2^64. The verifier must reject the unequal window.
    const Sequence collision{5, 0, 10, 0, 5};
    const Sequence pattern{4, 4, 4, 4, 4};
    if (hashForCollisionCheck(collision) != hashForCollisionCheck(pattern)) {
        std::cerr << "[FAIL] collision construction\n";
        return false;
    }
    Sequence mixed = collision;
    mixed.insert(mixed.end(), pattern.begin(), pattern.end());
    return checkSearch(mixed, pattern, {5}, "verified hash collision");
}

bool randomizedTests(std::size_t& executed, std::size_t& lpsExecuted) {
    std::mt19937_64 random(kSeed);
    const std::uint64_t alphabets[] = {1, 2, 4, 26, 256, 320, 65536};
    for (std::size_t trial = 0; trial < 20000; ++trial) {
        const auto alphabet = alphabets[trial % 7];
        Sequence text(static_cast<std::size_t>(random() % 401));
        Sequence pattern(static_cast<std::size_t>(random() % 101));
        for (auto& value : text) value = static_cast<Symbol>(random() % alphabet);
        for (auto& value : pattern) value = static_cast<Symbol>(random() % alphabet);
        if (trial % 2 == 0 && !text.empty()) {
            const std::size_t start = static_cast<std::size_t>(random() % text.size());
            const std::size_t length = 1 + static_cast<std::size_t>(
                random() % std::min<std::size_t>(100, text.size() - start));
            pattern.assign(text.begin() + start, text.begin() + start + length);
        }
        ++executed;
        if (!checkSearch(text, pattern, oracle(text, pattern),
                         "random trial " + std::to_string(trial))) return false;
        if (trial < 10000) {
            Sequence lpsPattern(static_cast<std::size_t>(random() % 201));
            const std::uint64_t lpsAlphabet = trial % 2 == 0 ? 4 : 320;
            for (auto& value : lpsPattern) {
                value = static_cast<Symbol>(random() % lpsAlphabet);
            }
            ++lpsExecuted;
            if (!checkLps(lpsPattern)) {
                std::cerr << "[FAIL] LPS trial " << trial << '\n';
                return false;
            }
        }
    }
    return true;
}

bool adversarialTests() {
    Sequence text(4096, 319);
    Sequence pattern(200, 319);
    pattern.back() = 256;
    text.back() = 256;
    if (!checkSearch(text, pattern, {3896}, "repeated prefix")) return false;
    text.back() = 319;
    pattern.back() = 319;
    Positions expected;
    for (std::size_t i = 0; i <= text.size() - pattern.size(); ++i) {
        expected.push_back(i);
    }
    return checkSearch(text, pattern, expected, "dense overlap");
}

}  // namespace

int main() {
    std::size_t executed = 0;
    std::size_t lpsExecuted = 0;
    const bool fixed = fixedTests();
    const bool adversarial = adversarialTests();
    const bool random = randomizedTests(executed, lpsExecuted);
    std::cout << (fixed ? "[PASS]" : "[FAIL]") << " fixed, alphabet and collision tests\n"
              << (adversarial ? "[PASS]" : "[FAIL]") << " adversarial tests\n"
              << (random ? "[PASS]" : "[FAIL]") << " differential=" << executed
              << " LPS_properties=" << lpsExecuted << " seed=0x" << std::hex
              << kSeed << std::dec << '\n';
    return fixed && adversarial && random ? 0 : 1;
}
