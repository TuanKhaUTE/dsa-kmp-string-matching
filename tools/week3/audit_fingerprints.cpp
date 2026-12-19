#include "optimization_cases.h"
#include "research_data.h"
#include "week2_benchmark.h"

#include <algorithm>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {
constexpr std::uint64_t offset = 14695981039346656037ULL;
constexpr std::uint64_t prime = 1099511628211ULL;
void byte(std::uint64_t& hash, unsigned char value) { hash = (hash ^ value) * prime; }
void word(std::uint64_t& hash, std::uint64_t value) {
    for (unsigned shift = 0; shift < 64; shift += 8) byte(hash, (value >> shift) & 255);
}
std::string hex(std::uint64_t value) {
    std::ostringstream stream;
    stream << std::hex << std::setfill('0') << std::setw(16) << value;
    return stream.str();
}
template <class Sequence>
std::uint64_t fingerprint(const Sequence& values, bool wide) {
    std::uint64_t hash = offset;
    for (auto value : values) {
        const auto symbol = static_cast<std::uint16_t>(wide ? value : static_cast<unsigned char>(value));
        byte(hash, symbol & 255);
        if (wide) byte(hash, symbol >> 8);
    }
    return hash;
}
template <class Sequence>
std::vector<std::size_t> oracle(const Sequence& text, const Sequence& pattern) {
    std::vector<std::size_t> positions;
    if (pattern.empty() || pattern.size() > text.size()) return positions;
    auto cursor = text.begin();
    while (cursor != text.end()) {
        auto found = std::search(cursor, text.end(), pattern.begin(), pattern.end());
        if (found == text.end()) break;
        positions.push_back(static_cast<std::size_t>(found - text.begin()));
        cursor = found + 1;
    }
    return positions;
}
template <class Sequence>
std::uint64_t symbol(const Sequence& values, std::size_t index, bool wide) {
    return (wide ? static_cast<std::uint64_t>(values[index])
                 : static_cast<std::uint64_t>(static_cast<unsigned char>(values[index]))) + 1;
}
struct Counts {
    std::size_t before = 0, after = 0, fallbacks = 0;
    std::size_t candidates = 0, collisions = 0, verification = 0;
};
template <class Sequence>
Counts count(const Sequence& text, const Sequence& pattern, bool wide) {
    Counts result;
    const auto m = pattern.size();
    if (m == 0 || m > text.size()) return result;
    std::vector<std::size_t> prefix(m);
    for (std::size_t i = 1, j = 0; i < m; ++i) {
        while (j && pattern[i] != pattern[j]) j = prefix[j - 1];
        if (pattern[i] == pattern[j]) ++j;
        prefix[i] = j;
    }
    for (std::size_t i = 0, j = 0; i < text.size(); ++i) {
        ++result.after;
        while (j && text[i] != pattern[j]) {
            j = prefix[j - 1];
            ++result.fallbacks;
            ++result.after;
        }
        // Before checks equality again after a successful nonzero-prefix while test.
        if (j) ++result.before;
        if (text[i] == pattern[j]) ++j;
        if (j == m) j = prefix[j - 1];
    }
    result.before += result.after;
    const std::uint64_t base = wide ? 65537 : 257;
    std::uint64_t target = 0, window = 0, power = 1;
    for (std::size_t i = 0; i < m; ++i) {
        target = target * base + symbol(pattern, i, wide);
        window = window * base + symbol(text, i, wide);
        if (i) power *= base;
    }
    const auto last = text.size() - m;
    for (std::size_t start = 0; start <= last; ++start) {
        if (window == target) {
            ++result.candidates;
            std::size_t j = 0;
            while (j < m) {
                ++result.verification;
                if (text[start + j] != pattern[j]) break;
                ++j;
            }
            if (j != m) ++result.collisions;
        }
        if (start < last)
            window = (window - symbol(text, start, wide) * power) * base + symbol(text, start + m, wide);
    }
    return result;
}
template <class Sequence>
void emit(const char* suite, std::size_t id, const Sequence& text, const Sequence& pattern,
          bool wide, bool dna) {
    const auto positions = oracle(text, pattern);
    std::uint64_t positionsHash = offset, framed = offset;
    for (auto position : positions) word(positionsHash, position);
    word(framed, text.size());
    word(framed, pattern.size());
    for (auto value : text) {
        auto v = static_cast<std::uint16_t>(wide ? value : static_cast<unsigned char>(value));
        byte(framed, v & 255);
        if (wide) byte(framed, v >> 8);
    }
    for (auto value : pattern) {
        auto v = static_cast<std::uint16_t>(wide ? value : static_cast<unsigned char>(value));
        byte(framed, v & 255);
        if (wide) byte(framed, v >> 8);
    }
    const auto c = count(text, pattern, wide);
    std::cout << suite << ',' << id << ',' << hex(fingerprint(text, wide)) << ','
              << hex(fingerprint(pattern, wide)) << ',' << hex(framed) << ','
              << (dna ? hex(fingerprint(text, false)) : "") << ',' << positions.size() << ','
              << positionsHash << ',' << c.before << ',' << c.after << ',' << c.fallbacks << ','
              << c.candidates << ',' << c.collisions << ',' << c.verification << '\n';
}
}  // namespace

int main() {
    std::cout << "suite,id,text_hash,pattern_hash,framed_hash,dna_hash,matches,position_hash,"
                 "before_comparisons,after_comparisons,fallbacks,candidates,collisions,verification\n";
    for (const auto& cell : week2_benchmark::generateCoreCells())
        emit("week2", cell.cell_id, cell.text, cell.pattern, false, cell.family == "dna");
    for (int id = 0; id < 600; ++id) {
        auto input = research::generate(id);
        emit("research", id, input.text, input.pattern, true, false);
    }
    for (int id = 600; id < 622; ++id) {
        auto input = optimization::generate(id);
        emit("extra", id, input.text, input.pattern, true, false);
    }
}
