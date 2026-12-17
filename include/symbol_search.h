#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

// Symbol indices are independent of the byte offsets in the baseline API.
// The research alphabet is 0..319. All uint16_t values are valid symbols.
namespace symbol_search {

using Symbol = std::uint16_t;
using Sequence = std::vector<Symbol>;
using Positions = std::vector<std::size_t>;

std::vector<std::size_t> buildLPS(const Sequence& pattern);

// Return all zero-based symbol offsets, including overlaps. An empty pattern
// or a pattern longer than the text returns no positions.
Positions kmpSearch(const Sequence& text, const Sequence& pattern);
Positions naiveSearch(const Sequence& text, const Sequence& pattern);
Positions rabinKarpSearch(const Sequence& text, const Sequence& pattern);

}  // namespace symbol_search
