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

std::string randomBytes(std::mt19937_64& generator, std::size_t length,
                        unsigned int alphabetSize) {
    std::uniform_int_distribution<unsigned int> byte(0, alphabetSize - 1);
    std::string value(length, '\0');
    for (char& symbol : value) {
        symbol = static_cast<char>(byte(generator));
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

int runCollisionSeamTests() {
    using rabin_karp_internal::SearchStats;
    using rabin_karp_internal::searchWithBase;
    int passed = 0;

    SearchStats trueStats;
    const std::vector<int> trueMatches = searchWithBase("ab", "ab", 1, &trueStats);
    const bool truePassed = trueMatches == std::vector<int>{0} &&
                            trueStats.hash_candidate_count == 1 &&
                            trueStats.false_collision_count == 0 &&
                            trueStats.verification_symbol_comparisons == 2;
    std::cout << (truePassed ? "[PASS] " : "[FAIL] ")
              << "True hash candidate is verified and returned\n";
    passed += truePassed ? 1 : 0;

    SearchStats collisionStats;
    const std::vector<int> falseMatches =
        searchWithBase("ab", "ba", 1, &collisionStats);
    const bool collisionPassed = falseMatches.empty() &&
                                 collisionStats.hash_candidate_count == 1 &&
                                 collisionStats.false_collision_count == 1 &&
                                 collisionStats.verification_symbol_comparisons == 1;
    std::cout << (collisionPassed ? "[PASS] " : "[FAIL] ")
              << "Forced false collision is rejected by production verifier\n";
    passed += collisionPassed ? 1 : 0;

    SearchStats rollingStats;
    const std::vector<int> rollingMatches =
        searchWithBase("xba", "ab", 1, &rollingStats);
    const bool rollingPassed = rollingMatches.empty() &&
                               rollingStats.hash_candidate_count == 1 &&
                               rollingStats.false_collision_count == 1 &&
                               rollingStats.verification_symbol_comparisons == 1;
    std::cout << (rollingPassed ? "[PASS] " : "[FAIL] ")
              << "False collision is found after a rolling-hash slide\n";
    passed += rollingPassed ? 1 : 0;

    SearchStats mixedStats;
    const std::vector<int> mixedMatches =
        searchWithBase("xbaab", "ab", 1, &mixedStats);
    const bool mixedPassed = mixedMatches == std::vector<int>{3} &&
                             mixedStats.hash_candidate_count == 2 &&
                             mixedStats.false_collision_count == 1 &&
                             mixedStats.verification_symbol_comparisons == 3;
    std::cout << (mixedPassed ? "[PASS] " : "[FAIL] ")
              << "True match and false collision share one input with exact counters\n";
    passed += mixedPassed ? 1 : 0;
    return passed;
}

bool runWeek1LpsTraceTest() {
    const std::vector<int> expected{0, 0, 1, 0, 1, 2};
    const std::vector<int> actual = buildLPS("abacab");
    const bool passed = actual == expected;
    std::cout << (passed ? "[PASS] " : "[FAIL] ")
              << "Week 1 prefix function trace abacab\n";
    if (!passed) {
        std::cout << "  Expected: " << formatPositions(expected)
                  << ", observed: " << formatPositions(actual) << '\n';
    }
    return passed;
}

bool runDifferentialTests(std::size_t& executed) {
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

        ++executed;
        const std::vector<int> expected = NaiveSearch(text, pattern);
        if (KMPSearch(text, pattern) != expected ||
            RabinKarpSearch(text, pattern) != expected) {
            std::cout << "[FAIL] Differential case " << caseIndex
                      << " seed=0x" << std::hex << kDifferentialSeed << std::dec
                      << " executed=" << executed
                      << " text=" << std::quoted(text)
                      << " pattern=" << std::quoted(pattern)
                      << " expected=" << formatPositions(expected)
                      << " KMP=" << formatPositions(KMPSearch(text, pattern))
                      << " Rabin-Karp="
                      << formatPositions(RabinKarpSearch(text, pattern)) << '\n';
            return false;
        }
    }

    std::cout << "[PASS] Random differential: executed=" << executed
              << " seed=0x" << std::hex << kDifferentialSeed << std::dec << '\n';
    return true;
}

bool runMatchRichDifferentialTests(std::size_t& executed) {
    constexpr std::uint64_t seed = 0x4D41544348524943ULL;
    std::mt19937_64 generator(seed);
    std::uniform_int_distribution<int> shortLength(1, 300);
    std::uniform_int_distribution<int> smallPatternLength(1, 32);
    const unsigned int alphabets[] = {1, 2, 4, 26, 255, 256};
    std::size_t scenarioCounts[8] = {};

    for (int caseIndex = 0; caseIndex < 10000; ++caseIndex) {
        const int scenario = caseIndex % 8;
        std::string text;
        std::string pattern;

        switch (scenario) {
            case 0: {  // Select the pattern directly from the text.
                const std::size_t textSize =
                    static_cast<std::size_t>(shortLength(generator));
                const unsigned int alphabet =
                    alphabets[(static_cast<std::size_t>(caseIndex) / 8) % 6];
                text = randomBytes(generator, textSize, alphabet);
                std::uniform_int_distribution<std::size_t> startPick(
                    0, textSize - 1);
                const std::size_t start = startPick(generator);
                std::uniform_int_distribution<std::size_t> patternPick(
                    1, std::min<std::size_t>(100, textSize - start));
                pattern = text.substr(start, patternPick(generator));
                break;
            }
            case 1: {  // Plant the same pattern at three non-overlapping starts.
                const std::size_t patternSize =
                    static_cast<std::size_t>(1 + (caseIndex % 16));
                std::uniform_int_distribution<unsigned int> alphabetPick(2, 256);
                const unsigned int alphabet = alphabetPick(generator);
                pattern = randomBytes(generator, patternSize, alphabet);
                const std::size_t extra =
                    static_cast<std::size_t>(caseIndex % 65);
                text = randomBytes(generator, 3 * patternSize + 2 + extra,
                                   alphabet);
                const std::size_t starts[] = {0, patternSize + 1,
                                              2 * patternSize + 2};
                for (const std::size_t start : starts) {
                    text.replace(start, patternSize, pattern);
                }
                break;
            }
            case 2: {  // Highly repetitive data with a guaranteed match.
                std::uniform_int_distribution<unsigned int> bytePick(0, 255);
                const char repeated = static_cast<char>(bytePick(generator));
                const std::size_t textSize =
                    static_cast<std::size_t>(shortLength(generator));
                std::uniform_int_distribution<std::size_t> sizePick(1, textSize);
                text.assign(textSize, repeated);
                pattern.assign(sizePick(generator), repeated);
                break;
            }
            case 3: {  // Exercise varying alphabet sizes.
                const unsigned int alphabet =
                    alphabets[(static_cast<std::size_t>(caseIndex) / 8) % 6];
                const std::size_t textSize =
                    static_cast<std::size_t>(shortLength(generator));
                text = randomBytes(generator, textSize, alphabet);
                std::uniform_int_distribution<std::size_t> startPick(
                    0, textSize - 1);
                const std::size_t start = startPick(generator);
                pattern = text.substr(start, 1 + (caseIndex % 24));
                if (pattern.size() > textSize - start) {
                    pattern = text.substr(start);
                }
                break;
            }
            case 4: {  // Full byte range, including high bytes and possible NUL.
                text = randomBytes(generator,
                                   static_cast<std::size_t>(shortLength(generator)),
                                   256);
                std::uniform_int_distribution<std::size_t> startPick(
                    0, text.size() - 1);
                const std::size_t start = startPick(generator);
                pattern = text.substr(start,
                                      std::min<std::size_t>(16, text.size() - start));
                break;
            }
            case 5: {  // Place an embedded NUL and select a pattern spanning it.
                text = randomBytes(generator,
                                   static_cast<std::size_t>(shortLength(generator)),
                                   8);
                const std::size_t nullAt = text.size() / 2;
                text[nullAt] = '\0';
                const std::size_t start = nullAt == 0 ? 0 : nullAt - 1;
                pattern = text.substr(start, std::min<std::size_t>(3,
                                                                  text.size() - start));
                break;
            }
            case 6: {  // Dense overlapping matches.
                const std::size_t textSize =
                    static_cast<std::size_t>(20 + (caseIndex % 281));
                const std::size_t patternSize =
                    static_cast<std::size_t>(1 + (caseIndex % std::min<int>(32,
                                                                            static_cast<int>(textSize))));
                text.assign(textSize, 'a');
                pattern.assign(patternSize, 'a');
                break;
            }
            case 7: {  // Guaranteed negative case with a byte absent from text.
                const unsigned int alphabet =
                    1 + static_cast<unsigned int>((caseIndex / 8) % 255);
                text = randomBytes(generator,
                                   static_cast<std::size_t>(shortLength(generator)),
                                   alphabet);
                pattern.resize(static_cast<std::size_t>(smallPatternLength(generator)));
                pattern[0] = static_cast<char>(alphabet);
                if (pattern.size() > 1) {
                    const std::string suffix = randomBytes(generator,
                                                           pattern.size() - 1,
                                                           alphabet);
                    pattern.replace(1, pattern.size() - 1, suffix);
                }
                break;
            }
        }

        ++executed;
        ++scenarioCounts[scenario];
        const std::vector<int> expected = NaiveSearch(text, pattern);
        const std::vector<int> kmp = KMPSearch(text, pattern);
        const std::vector<int> rabinKarp = RabinKarpSearch(text, pattern);
        if (kmp != expected || rabinKarp != expected) {
            std::cout << "[FAIL] Match-rich differential case " << caseIndex
                      << " scenario=" << scenario << " seed=0x" << std::hex
                      << seed << std::dec << " executed=" << executed
                      << " text=" << std::quoted(text)
                      << " pattern=" << std::quoted(pattern)
                      << " expected=" << formatPositions(expected)
                      << " KMP=" << formatPositions(kmp)
                      << " Rabin-Karp=" << formatPositions(rabinKarp) << '\n';
            return false;
        }
        if (scenario == 1 && expected.size() < 3) {
            std::cout << "[FAIL] Planted-match case lost an inserted occurrence; executed="
                      << executed << '\n';
            return false;
        }
        if (scenario == 7 && !expected.empty()) {
            std::cout << "[FAIL] Constructed negative case unexpectedly matched; executed="
                      << executed << '\n';
            return false;
        }
    }

    std::cout << "[PASS] Match-rich differential: executed=" << executed
              << " seed=0x" << std::hex << seed << std::dec
              << " scenarios(pattern-from-text, planted, repetitive, alphabets,"
                 " full-byte, embedded-NUL, overlap, negative)=";
    for (std::size_t index = 0; index < 8; ++index) {
        if (index != 0) std::cout << ',';
        std::cout << scenarioCounts[index];
    }
    std::cout << '\n';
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

bool runLpsPropertyTests(std::size_t& executed) {
    std::mt19937_64 generator(kLpsSeed);
    std::uniform_int_distribution<int> patternLength(0, 200);
    std::uniform_int_distribution<int> symbol(0, 3);

    for (int caseIndex = 0; caseIndex < 10000; ++caseIndex) {
        std::string pattern(static_cast<std::size_t>(patternLength(generator)), 'a');
        for (char& value : pattern) {
            value = static_cast<char>('a' + symbol(generator));
        }

        ++executed;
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

    std::cout << "[PASS] LPS properties: executed=" << executed
              << " patterns, length 0..200, seed=0x"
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
        {"Full byte range", fromBytes({0, 1, 2, 253, 254, 255}),
         fromBytes({254, 255}), {4}},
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

    if (runWeek1LpsTraceTest()) {
        ++passed;
    }
    const int collisionAssertions = runCollisionSeamTests();
    passed += collisionAssertions;
    std::size_t differentialExecuted = 0;
    if (runDifferentialTests(differentialExecuted)) {
        ++passed;
    }
    std::size_t matchRichExecuted = 0;
    if (runMatchRichDifferentialTests(matchRichExecuted)) {
        ++passed;
    }
    std::size_t lpsPatternsExecuted = 0;
    if (runLpsPropertyTests(lpsPatternsExecuted)) {
        ++passed;
    }

    const int total = static_cast<int>(cases.size()) + 1 + 4 + 3;
    std::cout << "\nWeek 2 core checks passed: " << passed << "/" << total
              << " groups; fixed_cases=" << cases.size()
              << " collision_assertions=4"
              << " differential_cases_executed=" << differentialExecuted
              << " match_rich_cases_executed=" << matchRichExecuted
              << " LPS_patterns_executed=" << lpsPatternsExecuted << '\n';
    return passed == total ? 0 : 1;
}
