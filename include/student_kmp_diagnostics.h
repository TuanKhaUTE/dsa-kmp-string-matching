#pragma once

#include "symbol_search.h"

namespace student_kmp {
// Search-loop counters only. LPS construction is excluded.
struct SearchCounters {
    std::size_t comparisons = 0;
    std::size_t fallbacks = 0;
};

symbol_search::Positions searchWithDiagnostics(const symbol_search::Sequence& text,
                                              const symbol_search::Sequence& pattern,
                                              SearchCounters& counters);
}
