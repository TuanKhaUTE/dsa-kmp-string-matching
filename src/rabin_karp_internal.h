#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace rabin_karp_internal {

struct SearchStats {
    std::size_t hash_candidate_count = 0;
    std::size_t false_collision_count = 0;
    std::size_t verification_symbol_comparisons = 0;
};

// The byte API returns int offsets. Reject an unrepresentable match offset.
int checkedByteOffset(std::size_t offset);

// Internal test seam. Production uses a fixed base; tests may choose base 1
// to exercise the same rolling-hash and verification path with forced clashes.
std::vector<int> searchWithBase(const std::string& text,
                               const std::string& pattern,
                               std::uint64_t base,
                               SearchStats* stats = nullptr);

}  // namespace rabin_karp_internal
