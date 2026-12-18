#include "optimization_cases.h"
#include "student_kmp.h"
#include "student_kmp_diagnostics.h"

#include <iostream>
#include <random>
#include <stdexcept>

namespace {
using namespace symbol_search;

void check(const Sequence& text, const Sequence& pattern) {
    const optimization::Case input{0, "test", 0, 0, text, pattern};
    const auto expected = optimization::oracle(input);
    if (kmpSearch(text, pattern) != expected) throw std::runtime_error("Before mismatch");
#ifdef STUDENT_KMP_READY
    if (student_kmp::search(text, pattern) != expected) throw std::runtime_error("After mismatch");
    student_kmp::SearchCounters counters;
    if (student_kmp::searchWithDiagnostics(text, pattern, counters) != expected)
        throw std::runtime_error("After diagnostic mismatch");
    const bool valid = !pattern.empty() && pattern.size() <= text.size();
    if (valid ? counters.comparisons != text.size() + counters.fallbacks ||
                counters.fallbacks > text.size()
              : counters.comparisons != 0 || counters.fallbacks != 0)
        throw std::runtime_error("After counter bound mismatch");
#endif
}
}  // namespace

int main() {
    try {
        check({}, {});
        check({319}, {});
        check({}, {319});
        check({0}, {0, 319});
        check({65535, 0, 65535, 0, 65535}, {65535, 0, 65535});
        check({319, 256, 319, 256, 319, 319, 256, 319}, {319, 256, 319});
        check({1, 1, 1, 2, 1, 1, 2}, {1, 1, 2});
        check(Sequence(4096, 319), Sequence(200, 319));
        Sequence repeated(4096, 319), pattern(200, 319);
        repeated.back() = pattern.back() = 256;
        check(repeated, pattern);

        constexpr std::uint64_t seed = 0x4F50545F54455354ULL;
        std::mt19937_64 random(seed);
        constexpr std::uint64_t alphabets[] = {1, 2, 4, 256, 320, 65536};
        for (int trial = 0; trial < 20000; ++trial) {
            const auto alphabet = alphabets[trial % 6];
            Sequence text(random() % 401), query(random() % 201);
            for (auto& value : text) value = static_cast<Symbol>(random() % alphabet);
            for (auto& value : query) value = static_cast<Symbol>(random() % alphabet);
            if (trial % 2 == 0 && !text.empty()) {
                const auto start = static_cast<std::size_t>(random() % text.size());
                const auto length = 1 + static_cast<std::size_t>(random() % (text.size() - start));
                query.assign(text.begin() + start, text.begin() + start + length);
            }
            check(text, query);
        }
        std::cout << "PASS edge/adversarial and 20000 differential cases; seed=0x"
                  << std::hex << seed;
#ifdef STUDENT_KMP_READY
        std::cout << "; After checked\n";
#else
        std::cout << "; After unavailable\n";
#endif
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "FAIL " << error.what() << '\n';
        return 1;
    }
}
