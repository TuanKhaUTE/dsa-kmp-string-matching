#pragma once

#include "symbol_search.h"

// Implement this function in src/student_kmp.cpp for the Phase 3 experiment.
// Keep symbol_search::kmpSearch unchanged as the Before implementation.
namespace student_kmp {
symbol_search::Positions search(const symbol_search::Sequence& text,
                                const symbol_search::Sequence& pattern);
}
