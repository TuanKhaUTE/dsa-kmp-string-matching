#pragma once

#include "research_data.h"

#include <algorithm>
#include <array>
#include <random>
#include <stdexcept>
#include <string>
#include <utility>

namespace optimization {

constexpr int kCaseCount = 622;
constexpr std::uint64_t kExtraSeed = 0x4F50545F574B3300ULL;

struct Case {
    int id;
    std::string family;
    std::uint64_t seed;
    int alphabet;
    symbol_search::Sequence text;
    symbol_search::Sequence pattern;
};

inline Case generate(int id) {
    using namespace symbol_search;
    if (id < 0 || id >= kCaseCount) throw std::out_of_range("optimization case id");
    if (id < 600) {
        auto input = research::generate(id);
        return {id, "research", input.seed, input.alphabet,
                std::move(input.text), std::move(input.pattern)};
    }
    const std::uint64_t seed = kExtraSeed + static_cast<unsigned>(id);
    if (id >= 616) {
        switch (id) {
            case 616: return {id, "edge", seed, 0, {}, {}};
            case 617: return {id, "edge", seed, 320, {319}, {}};
            case 618: return {id, "edge", seed, 320, {}, {319}};
            case 619: return {id, "edge", seed, 320, {0}, {0, 319}};
            case 620: return {id, "edge", seed, 65536, {65535, 0, 65535, 0, 65535},
                               {65535, 0, 65535}};
            default: return {id, "edge", seed, 320, {319, 319, 256, 319, 319, 256, 319},
                             {319, 319, 256, 319}};
        }
    }
    constexpr std::array<std::size_t, 4> sizes{1000, 16000, 64000, 256000};
    constexpr std::array<std::size_t, 4> lengths{32, 64, 128, 256};
    const int family = (id - 600) / 4;
    const int level = (id - 600) % 4;
    const std::size_t n = sizes[level], m = lengths[level];
    Case result{id, "", seed, 320, Sequence(n, 319), Sequence(m, 319)};
    if (family == 0) {
        result.family = "random";
        std::mt19937_64 random(seed);
        for (auto& value : result.text) value = static_cast<Symbol>(random() % 320);
        for (auto& value : result.pattern) value = static_cast<Symbol>(random() % 320);
        std::copy(result.pattern.begin(), result.pattern.end(), result.text.end() - m);
    } else if (family == 1) {
        result.family = "adversarial";
        result.text.back() = result.pattern.back() = 256;
    } else if (family == 2) {
        result.family = "repeated_prefix";
        for (std::size_t i = 0; i < n; ++i) result.text[i] = i % 2 ? 256 : 319;
        for (std::size_t i = 0; i < m; ++i) result.pattern[i] = i % 2 ? 256 : 319;
        result.pattern.back() = 65535;
        result.alphabet = 65536;
    } else {
        result.family = "dense";
    }
    return result;
}

inline symbol_search::Positions oracle(const Case& input) {
    symbol_search::Positions result;
    if (input.pattern.empty()) return result;
    auto start = input.text.begin();
    while (start != input.text.end()) {
        const auto found = std::search(start, input.text.end(),
                                       input.pattern.begin(), input.pattern.end());
        if (found == input.text.end()) break;
        result.push_back(static_cast<std::size_t>(found - input.text.begin()));
        start = found + 1;
    }
    return result;
}

}  // namespace optimization
