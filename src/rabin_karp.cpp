#include "search.h"
#include "rabin_karp_internal.h"

#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace {

constexpr std::uint64_t kHashBase = 257;

std::uint64_t byteCode(char value) {
    return static_cast<std::uint64_t>(
               static_cast<unsigned char>(value)) +
           1ULL;
}

}  // namespace

namespace rabin_karp_internal {

int checkedByteOffset(std::size_t offset) {
    if (offset > static_cast<std::size_t>(std::numeric_limits<int>::max())) {
        throw std::overflow_error("byte match offset exceeds int range");
    }
    return static_cast<int>(offset);
}

std::vector<int> searchWithBase(const std::string& text,
                               const std::string& pattern,
                               std::uint64_t base,
                               SearchStats* stats) {
    if (stats != nullptr) {
        *stats = SearchStats{};
    }

    std::vector<int> matches;
    const std::size_t textLength = text.size();
    const std::size_t patternLength = pattern.size();
    if (patternLength == 0 || patternLength > textLength) {
        return matches;
    }

    // uint64_t arithmetic wraps modulo 2^64 by definition. The polynomial
    // hash is sum(code(s[i]) * base^(m - 1 - i)) in that ring.
    std::uint64_t patternHash = 0;
    std::uint64_t windowHash = 0;
    for (std::size_t index = 0; index < patternLength; ++index) {
        patternHash = patternHash * base + byteCode(pattern[index]);
        windowHash = windowHash * base + byteCode(text[index]);
    }

    std::uint64_t highestPower = 1;
    for (std::size_t power = 1; power < patternLength; ++power) {
        highestPower *= base;
    }

    const std::size_t lastStart = textLength - patternLength;
    for (std::size_t start = 0; start <= lastStart; ++start) {
        if (windowHash == patternHash) {
            if (stats != nullptr) {
                ++stats->hash_candidate_count;
            }

            // A hash match is only a candidate. Compare unsigned byte values
            // before reporting it so collisions cannot create false matches.
            std::size_t offset = 0;
            while (offset < patternLength) {
                if (stats != nullptr) {
                    ++stats->verification_symbol_comparisons;
                }
                if (static_cast<unsigned char>(text[start + offset]) !=
                    static_cast<unsigned char>(pattern[offset])) {
                    break;
                }
                ++offset;
            }

            if (offset == patternLength) {
                matches.push_back(checkedByteOffset(start));
            } else if (stats != nullptr) {
                ++stats->false_collision_count;
            }
        }

        if (start < lastStart) {
            const std::uint64_t outgoing = byteCode(text[start]);
            const std::uint64_t incoming = byteCode(text[start + patternLength]);
            // Remove the leading term, shift the remaining polynomial, then
            // append the incoming byte. Unsigned overflow is intentional.
            windowHash = (windowHash - outgoing * highestPower) * base + incoming;
        }
    }

    return matches;
}

}  // namespace rabin_karp_internal

std::vector<int> RabinKarpSearch(const std::string& text,
                                const std::string& pattern) {
    return rabin_karp_internal::searchWithBase(text, pattern, kHashBase);
}
