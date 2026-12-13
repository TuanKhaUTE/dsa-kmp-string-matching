#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace week2_benchmark {

struct BenchmarkCell {
    std::size_t cell_id = 0;
    std::string input_case_id;
    std::string family;
    std::uint64_t seed = 0;
    std::string length_unit = "byte";
    std::size_t alphabet_size = 0;
    std::string text;
    std::string pattern;
};

std::vector<BenchmarkCell> generateCoreCells();
std::vector<std::size_t> smokeCellIndices();
std::uint64_t exactOddMedian(std::vector<std::uint64_t> values);

const std::vector<std::string>& rawCsvColumns();
const std::vector<std::string>& summaryCsvColumns();
const std::vector<std::string>& diagnosticCsvColumns();
std::string toCsvRecord(const std::vector<std::string>& fields);
std::vector<std::string> parseCsvRecord(const std::string& record);

}  // namespace week2_benchmark
