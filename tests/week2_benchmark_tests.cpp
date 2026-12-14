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
           left.pattern == right.pattern &&
           left.text_checksum_fnv1a64 == right.text_checksum_fnv1a64 &&
           left.pattern_checksum_fnv1a64 == right.pattern_checksum_fnv1a64 &&
           left.input_checksum_fnv1a64 == right.input_checksum_fnv1a64 &&
           left.dna_corpus_checksum_fnv1a64 ==
               right.dna_corpus_checksum_fnv1a64 &&
           left.planted_offset == right.planted_offset;
}

std::string independentFvn1a64Hex(const std::string& bytes) {
    std::uint64_t hash = 14695981039346656037ULL;
    for (const unsigned char byte : bytes) {
        hash ^= byte;
        hash *= 1099511628211ULL;
    }
    static constexpr char digits[] = "0123456789abcdef";
    std::string result(16, '0');
    for (int index = 15; index >= 0; --index) {
        result[static_cast<std::size_t>(index)] = digits[hash & 0x0F];
        hash >>= 4;
    }
    return result;
}

std::string independentInputChecksum(const std::string& text,
                                     const std::string& pattern) {
    std::string framed;
    for (const std::uint64_t size : {static_cast<std::uint64_t>(text.size()),
                                     static_cast<std::uint64_t>(pattern.size())}) {
        for (unsigned int shift = 0; shift < 64; shift += 8) {
            framed.push_back(static_cast<char>((size >> shift) & 0xFFU));
        }
    }
    framed.append(text);
    framed.append(pattern);
    return independentFvn1a64Hex(framed);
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
    const std::string& sharedDnaCorpus = cells[88].text;
    const std::string sharedDnaChecksum =
        week2_benchmark::fnv1a64Hex(sharedDnaCorpus);
    for (std::size_t index = 0; index < dnaOffsets.size(); ++index) {
        const auto& cell = cells[88 + index];
        require(cell.text == sharedDnaCorpus,
                "all DNA pattern lengths must search one shared corpus");
        require(cell.text_checksum_fnv1a64 == sharedDnaChecksum &&
                    cell.dna_corpus_checksum_fnv1a64 == sharedDnaChecksum &&
                    cell.text_checksum_fnv1a64 ==
                        independentFvn1a64Hex(cell.text) &&
                    cell.pattern_checksum_fnv1a64 ==
                        independentFvn1a64Hex(cell.pattern) &&
                    cell.input_checksum_fnv1a64 ==
                        independentInputChecksum(cell.text, cell.pattern) &&
                    cell.planted_offset == std::to_string(dnaOffsets[index]),
                "DNA checksums and insertion metadata must be recorded per cell");
        require(cell.alphabet_size == 4 &&
                    cell.text.find_first_not_of("ACGT") == std::string::npos &&
                    cell.pattern.find_first_not_of("ACGT") == std::string::npos,
                "DNA cells must contain only A/C/G/T byte symbols");
        require(cell.text.compare(dnaOffsets[index], cell.pattern.size(),
                                  cell.pattern) == 0,
                "DNA pattern is not planted at its documented offset");
        for (std::size_t planted = 0; planted < dnaOffsets.size(); ++planted) {
            const auto& plantedPattern = cells[88 + planted].pattern;
            require(cell.text.compare(dnaOffsets[planted], plantedPattern.size(),
                                      plantedPattern) == 0,
                    "shared DNA corpus must contain every planted pattern");
        }
        const auto matches = NaiveSearch(cell.text, cell.pattern);
        require(std::find(matches.begin(), matches.end(),
                          static_cast<int>(dnaOffsets[index])) != matches.end(),
                "DNA oracle output must include the planned insertion offset");
        require(KMPSearch(cell.text, cell.pattern) == matches &&
                    RabinKarpSearch(cell.text, cell.pattern) == matches,
                "all algorithms must agree on every DNA pattern cell");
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
    require(raw.size() == 22 && raw[12] == "elapsed_ns" &&
                raw[17] == "text_checksum_fnv1a64" &&
                raw.back() == "planted_offset",
            "raw CSV schema mismatch");
    require(summary.size() == 22 && summary[11] == "measured_runs" &&
                summary[12] == "median_ns" &&
                summary[18] == "pattern_checksum_fnv1a64",
            "summary CSV schema mismatch");
    require(diagnostics.size() == 7 &&
                diagnostics[4] == "false_collision_count",
            "diagnostic CSV schema mismatch");
    const auto& manifest = week2_benchmark::inputManifestCsvColumns();
    require(manifest.size() == 13 && manifest.back() == "pattern_hex",
            "input manifest checksum/pattern metadata schema mismatch");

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
