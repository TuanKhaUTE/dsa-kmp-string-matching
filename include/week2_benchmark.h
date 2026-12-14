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
    std::string text_checksum_fnv1a64;
    std::string pattern_checksum_fnv1a64;
    std::string input_checksum_fnv1a64;
    std::string dna_corpus_checksum_fnv1a64;
    std::string planted_offset;
};

std::vector<BenchmarkCell> generateCoreCells();
std::vector<std::size_t> smokeCellIndices();
std::uint64_t exactOddMedian(std::vector<std::uint64_t> values);
std::string fnv1a64Hex(const std::string& bytes);

const std::vector<std::string>& rawCsvColumns();
const std::vector<std::string>& summaryCsvColumns();
const std::vector<std::string>& diagnosticCsvColumns();
const std::vector<std::string>& inputManifestCsvColumns();
std::string toCsvRecord(const std::vector<std::string>& fields);
std::vector<std::string> parseCsvRecord(const std::string& record);

}  // namespace week2_benchmark
