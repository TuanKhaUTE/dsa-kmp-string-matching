#include "search.h"
#include "rabin_karp_internal.h"

#include <algorithm>
#include <cstdint>
#include <iomanip>
#include <initializer_list>
#include <iostream>
#include <random>
#include <sstream>
#include <string>
#include <vector>

namespace {

constexpr std::uint64_t kDifferentialSeed = 0x4B4D505F32303236ULL;
constexpr std::uint64_t kLpsSeed = 0x50495F50524F5031ULL;

struct SearchCase {
    std::string name;
    std::string text;
    std::string pattern;
    std::vector<int> expected;
};

std::string fromBytes(std::initializer_list<unsigned int> bytes) {
    std::string value;
    value.reserve(bytes.size());
    for (const unsigned int byte : bytes) {
        value.push_back(static_cast<char>(byte));
    }
    return value;
}

std::vector<int> consecutivePositions(int first, int last) {
    std::vector<int> positions;
    for (int position = first; position <= last; ++position) {
        positions.push_back(position);
    }
    return positions;
}

std::string formatPositions(const std::vector<int>& positions) {
    std::ostringstream output;
    output << '[';
    for (std::size_t index = 0; index < positions.size(); ++index) {
        if (index != 0) {
            output << ',';
        }
        output << positions[index];
    }
    output << ']';
    return output.str();
}

bool runSearchCase(const SearchCase& test) {
    const std::vector<int> naive = NaiveSearch(test.text, test.pattern);
    const std::vector<int> kmp = KMPSearch(test.text, test.pattern);
    const std::vector<int> rabinKarp = RabinKarpSearch(test.text, test.pattern);
    const bool passed = naive == test.expected && kmp == test.expected &&
                        rabinKarp == test.expected;
    std::cout << (passed ? "[PASS] " : "[FAIL] ") << test.name << '\n';
    if (!passed) {
        std::cout << "  Expected: " << formatPositions(test.expected)
                  << ", Naive: " << formatPositions(naive)
                  << ", KMP: " << formatPositions(kmp)
                  << ", Rabin-Karp: " << formatPositions(rabinKarp) << '\n';
    }
    return passed;
}

bool runCollisionSeamTests() {
    using rabin_karp_internal::SearchStats;
    using rabin_karp_internal::searchWithBase;

    SearchStats trueStats;
    const std::vector<int> trueMatches = searchWithBase("ab", "ab", 1, &trueStats);
    const bool truePassed = trueMatches == std::vector<int>{0} &&
                            trueStats.hash_candidate_count == 1 &&
                            trueStats.false_collision_count == 0 &&
                            trueStats.verification_symbol_comparisons == 2;
    std::cout << (truePassed ? "[PASS] " : "[FAIL] ")
              << "True hash candidate is verified and returned\n";

    SearchStats collisionStats;
    const std::vector<int> falseMatches =
        searchWithBase("ab", "ba", 1, &collisionStats);
    const bool collisionPassed = falseMatches.empty() &&
                                 collisionStats.hash_candidate_count == 1 &&
                                 collisionStats.false_collision_count == 1 &&
                                 collisionStats.verification_symbol_comparisons == 1;
    std::cout << (collisionPassed ? "[PASS] " : "[FAIL] ")
              << "Forced false collision is rejected by production verifier\n";
    return truePassed && collisionPassed;
}

bool runDifferentialTests() {
    std::mt19937_64 generator(kDifferentialSeed);
    std::uniform_int_distribution<int> textLength(0, 500);
    std::uniform_int_distribution<int> patternLength(0, 200);
    std::uniform_int_distribution<int> symbol(0, 3);

    for (int caseIndex = 0; caseIndex < 10000; ++caseIndex) {
        std::string text(static_cast<std::size_t>(textLength(generator)), 'a');
        std::string pattern(static_cast<std::size_t>(patternLength(generator)), 'a');
        for (char& value : text) {
            value = static_cast<char>('a' + symbol(generator));
        }
        for (char& value : pattern) {
            value = static_cast<char>('a' + symbol(generator));
        }

        const std::vector<int> expected = NaiveSearch(text, pattern);
        if (KMPSearch(text, pattern) != expected ||
            RabinKarpSearch(text, pattern) != expected) {
            std::cout << "[FAIL] Differential case " << caseIndex
                      << " seed=0x" << std::hex << kDifferentialSeed << std::dec
                      << " text=" << std::quoted(text)
                      << " pattern=" << std::quoted(pattern)
                      << " expected=" << formatPositions(expected)
                      << " KMP=" << formatPositions(KMPSearch(text, pattern))
                      << " Rabin-Karp="
                      << formatPositions(RabinKarpSearch(text, pattern)) << '\n';
            return false;
        }
    }

    std::cout << "[PASS] Random differential: 10000 cases seed=0x"
              << std::hex << kDifferentialSeed << std::dec << '\n';
    return true;
}

std::size_t bruteForceLongestBorder(const std::string& pattern,
                                   std::size_t endIndex) {
    for (std::size_t length = endIndex; length > 0; --length) {
        const std::size_t suffixStart = endIndex + 1 - length;
        if (std::equal(pattern.begin(), pattern.begin() + length,
                       pattern.begin() + suffixStart)) {
            return length;
        }
    }
    return 0;
}

bool runLpsPropertyTests() {
    std::mt19937_64 generator(kLpsSeed);
    std::uniform_int_distribution<int> patternLength(0, 200);
    std::uniform_int_distribution<int> symbol(0, 3);

    for (int caseIndex = 0; caseIndex < 10000; ++caseIndex) {
        std::string pattern(static_cast<std::size_t>(patternLength(generator)), 'a');
        for (char& value : pattern) {
            value = static_cast<char>('a' + symbol(generator));
        }

        const std::vector<int> lps = buildLPS(pattern);
        if (lps.size() != pattern.size()) {
            std::cout << "[FAIL] LPS property case " << caseIndex
                      << ": result size mismatch\n";
            return false;
        }

        for (std::size_t index = 0; index < pattern.size(); ++index) {
            if (lps[index] < 0 ||
                lps[index] > static_cast<int>(index) ||
                static_cast<std::size_t>(lps[index]) !=
                    bruteForceLongestBorder(pattern, index)) {
                std::cout << "[FAIL] LPS property case " << caseIndex
                          << " at index " << index
                          << " pattern=" << std::quoted(pattern)
                          << " observed=" << lps[index] << '\n';
                return false;
            }

            int border = lps[index];
            std::size_t steps = 0;
            while (border > 0) {
                const int next = lps[static_cast<std::size_t>(border - 1)];
                if (next >= border || ++steps > pattern.size()) {
                    std::cout << "[FAIL] Failure-link property case "
                              << caseIndex << " at index " << index
                              << " pattern=" << std::quoted(pattern) << '\n';
                    return false;
                }
                border = next;
            }
        }
    }

    std::cout << "[PASS] LPS properties: 10000 patterns, length 0..200, seed=0x"
              << std::hex << kLpsSeed << std::dec << '\n';
    return true;
}

}  // namespace

int main() {
    std::vector<SearchCase> cases = {
        {"Basic match", "ABABABAC", "ABABAC", {2}},
        {"No match", "HELLO", "XYZ", {}},
        {"Exact match", "ABC", "ABC", {0}},
        {"Multiple matches", "ABCDABC", "ABC", {0, 4}},
        {"Overlapping matches", "AAAAA", "AAA", {0, 1, 2}},
        {"Empty text", "", "ABC", {}},
        {"Empty pattern", "ABC", "", {}},
        {"Both empty", "", "", {}},
        {"Pattern longer than text", "ABC", "ABCDE", {}},
        {"Single-character pattern", "AAAA", "A", {0, 1, 2, 3}},
        {"Repeated-prefix input", "ABABABAB", "ABAB", {0, 2, 4}},
        {"High-bit byte values", fromBytes({0x80, 0xff, 0x80}),
         fromBytes({0x80, 0xff}), {0}},
        {"Embedded null bytes", std::string("a\0ba\0b", 6),
         std::string("a\0b", 3), {0, 3}},
        {"Week 1 hand trace", "abacababcabacab", "abacab", {0, 9}},
        {"Week 1 overlap trace", "aaaaa", "aaa", {0, 1, 2}},
        {"Adversarial repeated-prefix mismatch",
         std::string(512, 'a') + "b", std::string(256, 'a') + "b", {256}},
        {"Adversarial dense output", std::string(512, 'a'),
         std::string(256, 'a'), consecutivePositions(0, 256)},
    };

    int passed = 0;
    for (const SearchCase& test : cases) {
        if (runSearchCase(test)) {
            ++passed;
        }
    }

    if (runCollisionSeamTests()) {
        passed += 2;
    }
    if (runDifferentialTests()) {
        ++passed;
    }
    if (runLpsPropertyTests()) {
        ++passed;
    }

    const int total = static_cast<int>(cases.size()) + 4;
    std::cout << "\nWeek 2 core checks passed: " << passed << "/" << total
              << " groups; differential=10000 cases; LPS=10000 patterns\n";
    return passed == total ? 0 : 1;
}
