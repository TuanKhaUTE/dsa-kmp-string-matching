#include "search.h"
#include "week2_benchmark.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {

void require(bool condition, const std::string& message) {
    if (!condition) throw std::runtime_error(message);
}

bool sameCell(const week2_benchmark::BenchmarkCell& left,
              const week2_benchmark::BenchmarkCell& right) {
    return left.cell_id == right.cell_id &&
           left.input_case_id == right.input_case_id &&
           left.family == right.family && left.seed == right.seed &&
           left.length_unit == right.length_unit &&
           left.alphabet_size == right.alphabet_size && left.text == right.text &&
           left.pattern == right.pattern;
}

void testGeneratorAndAlgorithmAgreement() {
    const auto cells = week2_benchmark::generateCoreCells();
    require(cells.size() == 93, "generator must create 93 core cells");

    std::map<std::string, std::size_t> familyCounts;
    const std::array<std::size_t, 4> expectedLengths = {1000, 16000, 256000,
                                                        1000000};
    const std::array<std::size_t, 4> expectedRandomPatterns = {8, 32, 128, 512};
    const std::array<unsigned int, 3> expectedAlphabets = {4, 26, 256};
    for (std::size_t index = 0; index < cells.size(); ++index) {
        const auto& cell = cells[index];
        require(cell.cell_id == index, "cell IDs must be contiguous and ordered");
        require(cell.input_case_id.size() == 8,
                "input_case_id must have a stable zero-padded shape");
        require(cell.text.size() >= cell.pattern.size(),
                "generated pattern cannot exceed text length");
        require(cell.length_unit == "byte", "core cells must use byte units");
        ++familyCounts[cell.family];
        if (index < 48) {
            const std::size_t textIndex = index / 12;
            const std::size_t patternIndex = (index / 3) % 4;
            const std::size_t alphabetIndex = index % 3;
            require(cell.family == "random" &&
                        cell.text.size() == expectedLengths[textIndex] &&
                        cell.pattern.size() == expectedRandomPatterns[patternIndex] &&
                        cell.alphabet_size == expectedAlphabets[alphabetIndex] &&
                        cell.seed == 0x42454E43485F3236ULL + index,
                    "random cell order/seed/parameters differ from documented plan");
        }
    }
    require(familyCounts["random"] == 48, "random family count must be 48");
    require(familyCounts["near_worst_case"] == 12,
            "near-worst-case family count must be 12");
    require(familyCounts["repeated_prefix_no_match"] == 12,
            "repeated-prefix family count must be 12");
    require(familyCounts["dense_output"] == 16,
            "dense-output family count must be 16");
    require(familyCounts["dna"] == 5, "DNA family count must be 5");

    const auto again = week2_benchmark::generateCoreCells();
    require(again.size() == cells.size(), "repeated generation count changed");
    for (std::size_t index = 0; index < cells.size(); ++index) {
        require(sameCell(cells[index], again[index]),
                "cell generation must be deterministic");
    }

    const std::vector<std::size_t> expectedSmoke = {0, 48, 60, 72, 88};
    require(week2_benchmark::smokeCellIndices() == expectedSmoke,
            "smoke suite must cover random, adversarial, dense, and DNA families");
    for (const std::size_t index : expectedSmoke) {
        const auto& cell = cells.at(index);
        const auto expected = NaiveSearch(cell.text, cell.pattern);
        require(KMPSearch(cell.text, cell.pattern) == expected,
                "KMP output differs from oracle for smoke cell " +
                    cell.input_case_id);
        require(RabinKarpSearch(cell.text, cell.pattern) == expected,
                "Rabin-Karp output differs from oracle for smoke cell " +
                    cell.input_case_id);
    }
    require(cells[88].text.size() == 1024 * 1024,
            "DNA smoke input must use the planned one MiB corpus");
    const std::array<std::size_t, 5> dnaOffsets = {1000, 100000, 250000,
                                                  500000, 900000};
    for (std::size_t index = 0; index < dnaOffsets.size(); ++index) {
        const auto& cell = cells[88 + index];
        require(cell.alphabet_size == 4 &&
                    cell.text.find_first_not_of("ACGT") == std::string::npos &&
                    cell.pattern.find_first_not_of("ACGT") == std::string::npos,
                "DNA cells must contain only A/C/G/T byte symbols");
        require(cell.text.compare(dnaOffsets[index], cell.pattern.size(),
                                  cell.pattern) == 0,
                "DNA pattern is not planted at its documented offset");
    }
}

void testMedianAndCsvSchema() {
    const std::uint64_t median = week2_benchmark::exactOddMedian(
        {9, 1, 8, 2, 7, 3, 6, 4, 5});
    require(median == 5, "median must select the exact middle of nine values");
    bool rejectedEven = false;
    try {
        (void)week2_benchmark::exactOddMedian({1, 2});
    } catch (const std::invalid_argument&) {
        rejectedEven = true;
    }
    require(rejectedEven, "exactOddMedian must reject even-sized samples");

    const auto& raw = week2_benchmark::rawCsvColumns();
    const auto& summary = week2_benchmark::summaryCsvColumns();
    const auto& diagnostics = week2_benchmark::diagnosticCsvColumns();
    require(raw.size() == 17 && raw[12] == "elapsed_ns" &&
                raw.back() == "commit_sha",
            "raw CSV schema mismatch");
    require(summary.size() == 17 && summary[11] == "measured_runs" &&
                summary[12] == "median_ns",
            "summary CSV schema mismatch");
    require(diagnostics.size() == 7 &&
                diagnostics[4] == "false_collision_count",
            "diagnostic CSV schema mismatch");

    const std::vector<std::string> escaped = {"plain", "comma,value",
                                               "a\"quote", "line\nbreak", ""};
    const std::string record = week2_benchmark::toCsvRecord(escaped);
    require(week2_benchmark::parseCsvRecord(record) == escaped,
            "CSV quoting/escaping round-trip failed");
    require(week2_benchmark::parseCsvRecord(
                week2_benchmark::toCsvRecord(raw)) == raw,
            "raw CSV header does not round-trip");
    require(week2_benchmark::parseCsvRecord(
                week2_benchmark::toCsvRecord(summary)) == summary,
            "summary CSV header does not round-trip");
}

}  // namespace

int main() {
    try {
        testGeneratorAndAlgorithmAgreement();
        std::cout << "[PASS] Generator creates 93 deterministic cells (48/12/12/16/5)"
                  << " and smoke-cell outputs agree across all algorithms\n";
        testMedianAndCsvSchema();
        std::cout << "[PASS] Exact median, raw/summary/diagnostic CSV schemas, and escaping\n";
        std::cout << "Week 2 benchmark unit checks passed: 2/2 groups\n";
    } catch (const std::exception& error) {
        std::cerr << "[FAIL] " << error.what() << '\n';
        return 1;
    }
    return 0;
}
