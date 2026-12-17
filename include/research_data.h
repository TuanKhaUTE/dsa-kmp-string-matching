#pragma once

#include "symbol_search.h"

#include <cstdint>
#include <vector>

namespace research {

constexpr std::size_t kTextLength = 1000000;
constexpr std::size_t kPlantCount = 100;
constexpr std::uint64_t kSeedBase = 0x4B4D505F50415045ULL;
constexpr std::uint64_t kHashBase = 65537;
constexpr int kCaseCount = 600;

struct Input {
    int id;
    int alphabet;
    int patternLength;
    int replicate;
    std::uint64_t seed;
    symbol_search::Sequence text;
    symbol_search::Sequence pattern;
    std::vector<std::size_t> planted;
};

Input generate(int id);
std::uint64_t symbolChecksum(const symbol_search::Sequence& values);
std::uint64_t positionChecksum(const symbol_search::Positions& values);
symbol_search::Positions oracle(const Input& input);

struct Diagnostics {
    std::size_t candidates = 0;
    std::size_t falseCollisions = 0;
    std::size_t comparisons = 0;
    symbol_search::Positions matches;
};

Diagnostics diagnose(const Input& input);

}  // namespace research
