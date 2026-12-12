#pragma once

#include <string>
#include <vector>

// The original implementations remain in baseline/src and use this contract.
std::vector<int> NaiveSearch(const std::string& text,
                             const std::string& pattern);

std::vector<int> buildLPS(const std::string& pattern);

std::vector<int> KMPSearch(const std::string& text,
                           const std::string& pattern);

// Return every matching byte offset in increasing order, including overlaps.
// An empty pattern follows the baseline contract and returns an empty vector.
std::vector<int> RabinKarpSearch(const std::string& text,
                                const std::string& pattern);
