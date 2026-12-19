#include "research_data.h"

#include <algorithm>
#include <set>
#include <stdexcept>

namespace research {
namespace {

// SplitMix64 and rejection sampling make the input independent of the
// standard library's distribution implementation.
class Random {
    std::uint64_t state;
public:
    explicit Random(std::uint64_t seed) : state(seed) {}
    std::uint64_t next() {
        std::uint64_t z = (state += 0x9e3779b97f4a7c15ULL);
        z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
        z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
        return z ^ (z >> 31);
    }
    std::uint64_t bounded(std::uint64_t bound) {
        const std::uint64_t threshold = -bound % bound;
        std::uint64_t value;
        do { value = next(); } while (value < threshold);
        return value % bound;
    }
};

void hashByte(std::uint64_t& hash, std::uint8_t byte) {
    hash = (hash ^ byte) * 1099511628211ULL;
}

}  // namespace

Input generate(int id) {
    constexpr int lengths[] = {32, 64, 128, 256, 512, 1024};
    constexpr int alphabets[] = {2, 4, 6, 8, 10, 20, 40, 80, 160, 320};
    if (id < 0 || id >= kCaseCount) throw std::out_of_range("case id");
    Input input{id, alphabets[(id / 10) % 10], lengths[id / 100],
                id % 10, kSeedBase + static_cast<std::uint64_t>(id), {}, {}, {}};
    Random random(input.seed);
    const auto m = static_cast<std::size_t>(input.patternLength);
    input.pattern.resize(m);
    for (auto& value : input.pattern) {
        value = static_cast<symbol_search::Symbol>(random.bounded(input.alphabet));
    }
    const std::size_t baseLength = kTextLength - kPlantCount * m;
    symbol_search::Sequence base(baseLength);
    for (auto& value : base) {
        value = static_cast<symbol_search::Symbol>(random.bounded(input.alphabet));
    }
    std::set<std::size_t> indices;
    while (indices.size() < kPlantCount) {
        indices.insert(1 + static_cast<std::size_t>(random.bounded(baseLength)));
    }
    input.text.reserve(kTextLength);
    std::size_t previous = 0;
    for (std::size_t index : indices) {
        input.text.insert(input.text.end(), base.begin() + previous, base.begin() + index);
        input.planted.push_back(input.text.size());
        input.text.insert(input.text.end(), input.pattern.begin(), input.pattern.end());
        previous = index;
    }
    input.text.insert(input.text.end(), base.begin() + previous, base.end());
    return input;
}

std::uint64_t symbolChecksum(const symbol_search::Sequence& values) {
    std::uint64_t hash = 14695981039346656037ULL;
    for (auto value : values) {
        hashByte(hash, static_cast<std::uint8_t>(value));
        hashByte(hash, static_cast<std::uint8_t>(value >> 8));
    }
    return hash;
}

std::uint64_t positionChecksum(const symbol_search::Positions& values) {
    std::uint64_t hash = 14695981039346656037ULL;
    for (std::size_t value : values) {
        const auto number = static_cast<std::uint64_t>(value);
        for (unsigned int shift = 0; shift < 64; shift += 8) {
            hashByte(hash, static_cast<std::uint8_t>(number >> shift));
        }
    }
    return hash;
}

symbol_search::Positions oracle(const Input& input) {
    symbol_search::Positions matches;
    if (input.pattern.empty() || input.pattern.size() > input.text.size()) return matches;
    auto begin = input.text.begin();
    while (begin != input.text.end()) {
        auto found = std::search(begin, input.text.end(),
                                 input.pattern.begin(), input.pattern.end());
        if (found == input.text.end()) break;
        matches.push_back(static_cast<std::size_t>(found - input.text.begin()));
        begin = found + 1;
    }
    return matches;
}

Diagnostics diagnose(const Input& input) {
    Diagnostics result;
    const auto m = input.pattern.size();
    if (m == 0 || m > input.text.size()) return result;
    std::uint64_t patternHash = 0, windowHash = 0, power = 1;
    for (std::size_t i = 0; i < m; ++i) {
        patternHash = patternHash * kHashBase + input.pattern[i] + 1;
        windowHash = windowHash * kHashBase + input.text[i] + 1;
        if (i > 0) power *= kHashBase;
    }
    const auto last = input.text.size() - m;
    for (std::size_t start = 0; start <= last; ++start) {
        if (windowHash == patternHash) {
            ++result.candidates;
            std::size_t offset = 0;
            while (offset < m) {
                ++result.comparisons;
                if (input.text[start + offset] != input.pattern[offset]) break;
                ++offset;
            }
            if (offset == m) result.matches.push_back(start);
            else ++result.falseCollisions;
        }
        if (start < last) {
            windowHash = (windowHash - (static_cast<std::uint64_t>(input.text[start]) + 1) * power)
                             * kHashBase + input.text[start + m] + 1;
        }
    }
    return result;
}

}  // namespace research
