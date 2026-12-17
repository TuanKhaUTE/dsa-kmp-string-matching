#include "symbol_search.h"

#include <cstdint>

namespace symbol_search {
namespace {

constexpr std::uint64_t kHashBase = 65537;

std::uint64_t symbolCode(Symbol symbol) {
    return static_cast<std::uint64_t>(symbol) + 1;
}

}  // namespace

std::vector<std::size_t> buildLPS(const Sequence& pattern) {
    std::vector<std::size_t> lps(pattern.size(), 0);
    std::size_t border = 0;
    for (std::size_t index = 1; index < pattern.size(); ++index) {
        while (border > 0 && pattern[index] != pattern[border]) {
            border = lps[border - 1];
        }
        if (pattern[index] == pattern[border]) {
            ++border;
        }
        lps[index] = border;
    }
    return lps;
}

Positions kmpSearch(const Sequence& text, const Sequence& pattern) {
    Positions matches;
    if (pattern.empty() || pattern.size() > text.size()) {
        return matches;
    }

    const auto lps = buildLPS(pattern);
    std::size_t matched = 0;
    for (std::size_t index = 0; index < text.size(); ++index) {
        while (matched > 0 && text[index] != pattern[matched]) {
            matched = lps[matched - 1];
        }
        if (text[index] == pattern[matched]) {
            ++matched;
        }
        if (matched == pattern.size()) {
            matches.push_back(index + 1 - matched);
            matched = lps[matched - 1];  // Keep overlaps.
        }
    }
    return matches;
}

Positions naiveSearch(const Sequence& text, const Sequence& pattern) {
    Positions matches;
    if (pattern.empty() || pattern.size() > text.size()) {
        return matches;
    }
    const std::size_t lastStart = text.size() - pattern.size();
    for (std::size_t start = 0; start <= lastStart; ++start) {
        std::size_t offset = 0;
        while (offset < pattern.size() && text[start + offset] == pattern[offset]) {
            ++offset;
        }
        if (offset == pattern.size()) {
            matches.push_back(start);
        }
    }
    return matches;
}

Positions rabinKarpSearch(const Sequence& text, const Sequence& pattern) {
    Positions matches;
    const std::size_t m = pattern.size();
    if (m == 0 || m > text.size()) {
        return matches;
    }

    std::uint64_t patternHash = 0;
    std::uint64_t windowHash = 0;
    std::uint64_t highestPower = 1;
    for (std::size_t index = 0; index < m; ++index) {
        patternHash = patternHash * kHashBase + symbolCode(pattern[index]);
        windowHash = windowHash * kHashBase + symbolCode(text[index]);
        if (index > 0) {
            highestPower *= kHashBase;
        }
    }

    const std::size_t lastStart = text.size() - m;
    for (std::size_t start = 0; start <= lastStart; ++start) {
        if (windowHash == patternHash) {
            // Hash arithmetic is modulo 2^64. Verify full symbols on collision.
            std::size_t offset = 0;
            while (offset < m && text[start + offset] == pattern[offset]) {
                ++offset;
            }
            if (offset == m) {
                matches.push_back(start);
            }
        }
        if (start < lastStart) {
            windowHash = (windowHash - symbolCode(text[start]) * highestPower) *
                             kHashBase +
                         symbolCode(text[start + m]);
        }
    }
    return matches;
}

}  // namespace symbol_search
