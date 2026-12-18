#include "student_kmp.h"
#include "student_kmp_diagnostics.h"

namespace student_kmp {
namespace {

template <bool Count>
symbol_search::Positions searchImpl(const symbol_search::Sequence& text,
                                   const symbol_search::Sequence& pattern,
                                   SearchCounters* counters) {
    symbol_search::Positions matches;
    if (pattern.empty() || pattern.size() > text.size()) return matches;

    const auto lps = symbol_search::buildLPS(pattern);
    std::size_t matched = 0;
    for (std::size_t index = 0; index < text.size(); ++index) {
        for (;;) {
            if constexpr (Count) ++counters->comparisons;
            if (text[index] == pattern[matched]) {
                ++matched;
                break;
            }
            if (matched == 0) break;
            matched = lps[matched - 1];
            if constexpr (Count) ++counters->fallbacks;
        }
        if (matched == pattern.size()) {
            matches.push_back(index + 1 - matched);
            matched = lps[matched - 1];
        }
    }
    return matches;
}

}  // namespace

symbol_search::Positions search(const symbol_search::Sequence& text,
                                const symbol_search::Sequence& pattern) {
    return searchImpl<false>(text, pattern, nullptr);
}

symbol_search::Positions searchWithDiagnostics(const symbol_search::Sequence& text,
                                              const symbol_search::Sequence& pattern,
                                              SearchCounters& counters) {
    counters = {};
    return searchImpl<true>(text, pattern, &counters);
}

}  // namespace student_kmp
