#include "rabin_karp_internal.h"
#include "research_data.h"

#include <iostream>
#include <limits>
#include <stdexcept>

int main() {
    const auto maximum = static_cast<std::size_t>(std::numeric_limits<int>::max());
    if (rabin_karp_internal::checkedByteOffset(maximum) != std::numeric_limits<int>::max()) return 1;
    bool rejected = false;
    try { (void)rabin_karp_internal::checkedByteOffset(maximum + 1); }
    catch (const std::overflow_error&) { rejected = true; }
    if (!rejected) return 1;
    research::Input input{};
    input.text = {1, 1, 1};
    if (!research::oracle(input).empty()) return 1;
    input.pattern = {1, 1};
    if (research::oracle(input) != symbol_search::Positions{0, 1}) return 1;
    std::cout << "PASS checked byte offsets and research oracle edge cases\n";
}
