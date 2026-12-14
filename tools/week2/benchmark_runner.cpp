#include "search.h"
#include "rabin_karp_internal.h"
#include "week2_benchmark.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {

using SearchFunction = std::vector<int> (*)(const std::string&,
                                             const std::string&);

struct Algorithm {
    const char* name;
    SearchFunction search;
};

struct Config {
    std::string mode = "smoke";
    std::filesystem::path outputDirectory = "build/week2/benchmark-smoke";
    std::string compiler = "unknown";
    std::string buildFlags = "-std=c++17 -O2 -Wall -Wextra";
    std::string commitSha = "unknown";
    std::string os = "unknown";
    std::string cpu = "unknown";
    std::string powerSource = "unavailable";
};

volatile std::uint64_t gResultSink = 0;
std::uint64_t gCallCount = 0;

const std::array<Algorithm, 3> kAlgorithms = {{
    {"KMP", &KMPSearch},
    {"Naive", &NaiveSearch},
    {"Rabin-Karp", &RabinKarpSearch},
}};

Config parseArguments(int argc, char** argv) {
    Config config;
    for (int index = 1; index < argc; ++index) {
        const std::string option = argv[index];
        if (index + 1 >= argc) {
            throw std::invalid_argument("missing value for option " + option);
        }
        const std::string value = argv[++index];
        if (option == "--mode") config.mode = value;
        else if (option == "--out-dir") config.outputDirectory = value;
        else if (option == "--compiler") config.compiler = value;
        else if (option == "--build-flags") config.buildFlags = value;
        else if (option == "--commit-sha") config.commitSha = value;
        else if (option == "--os") config.os = value;
        else if (option == "--cpu") config.cpu = value;
        else if (option == "--power-source") config.powerSource = value;
        else throw std::invalid_argument("unknown option " + option);
    }
    if (config.mode != "smoke" && config.mode != "all") {
        throw std::invalid_argument("--mode must be smoke or all");
    }
    return config;
}

std::string csv(const std::vector<std::string>& fields) {
    return week2_benchmark::toCsvRecord(fields);
}

std::uint64_t consumeMatches(const std::vector<int>& matches) {
    std::uint64_t checksum = 1469598103934665603ULL;
    checksum ^= matches.size();
    checksum *= 1099511628211ULL;
    for (const int match : matches) {
        checksum ^= static_cast<std::uint64_t>(match);
        checksum *= 1099511628211ULL;
    }
    return checksum;
}

void verifyResult(const std::string& algorithm,
                  const std::vector<int>& actual,
                  const std::vector<int>& expected,
                  const week2_benchmark::BenchmarkCell& cell) {
    if (actual != expected) {
        throw std::runtime_error("output mismatch in cell " +
                                 cell.input_case_id + " for " + algorithm);
    }
    // Keep search output observable while keeping checksum work outside timing.
    gResultSink = (gResultSink * 1099511628211ULL) ^ consumeMatches(actual) ^
                  ++gCallCount;
}

std::uint64_t timeOneSearch(const Algorithm& algorithm,
                            const week2_benchmark::BenchmarkCell& cell,
                            const std::vector<int>& expected) {
    const auto start = std::chrono::steady_clock::now();
    std::vector<int> actual = algorithm.search(cell.text, cell.pattern);
    const auto stop = std::chrono::steady_clock::now();
    verifyResult(algorithm.name, actual, expected, cell);
    return static_cast<std::uint64_t>(
        std::chrono::duration_cast<std::chrono::nanoseconds>(stop - start).count());
}

std::string number(std::uint64_t value) { return std::to_string(value); }

std::string hexBytes(const std::string& value) {
    static constexpr char digits[] = "0123456789abcdef";
    std::string output;
    output.reserve(value.size() * 2);
    for (const unsigned char byte : value) {
        output.push_back(digits[byte >> 4]);
        output.push_back(digits[byte & 0x0F]);
    }
    return output;
}

std::vector<std::string> rawFields(
    const std::string& suite, const week2_benchmark::BenchmarkCell& cell,
    const Algorithm& algorithm, int runIndex, std::uint64_t elapsedNs,
    std::size_t matchCount, const Config& config) {
    const std::string hashBase =
        std::string(algorithm.name) == "Rabin-Karp" ? "257" : "";
    return {suite,
            number(cell.cell_id),
            cell.input_case_id,
            cell.family,
            algorithm.name,
            number(cell.seed),
            cell.length_unit,
            number(cell.text.size()),
            number(cell.pattern.size()),
            number(cell.alphabet_size),
            hashBase,
            std::to_string(runIndex),
            number(elapsedNs),
            number(matchCount),
            config.compiler,
            config.buildFlags,
            config.commitSha,
            cell.text_checksum_fnv1a64,
            cell.pattern_checksum_fnv1a64,
            cell.input_checksum_fnv1a64,
            cell.dna_corpus_checksum_fnv1a64,
            cell.planted_offset};
}

std::vector<std::string> summaryFields(
    const std::string& suite, const week2_benchmark::BenchmarkCell& cell,
    const Algorithm& algorithm, std::uint64_t medianNs,
    std::size_t matchCount, const Config& config) {
    const std::string hashBase =
        std::string(algorithm.name) == "Rabin-Karp" ? "257" : "";
    return {suite,
            number(cell.cell_id),
            cell.input_case_id,
            cell.family,
            algorithm.name,
            number(cell.seed),
            cell.length_unit,
            number(cell.text.size()),
            number(cell.pattern.size()),
            number(cell.alphabet_size),
            hashBase,
            "9",
            number(medianNs),
            number(matchCount),
            config.compiler,
            config.buildFlags,
            config.commitSha,
            cell.text_checksum_fnv1a64,
            cell.pattern_checksum_fnv1a64,
            cell.input_checksum_fnv1a64,
            cell.dna_corpus_checksum_fnv1a64,
            cell.planted_offset};
}

void writeCsv(const std::filesystem::path& path,
              const std::vector<std::string>& columns,
              const std::vector<std::string>& rows) {
    std::ofstream output(path, std::ios::binary);
    if (!output) throw std::runtime_error("cannot write " + path.string());
    output << csv(columns) << "\r\n";
    for (const std::string& row : rows) output << row << "\r\n";
    if (!output) throw std::runtime_error("write failed for " + path.string());
}

void writeMetadata(const Config& config, const std::string& suite,
                   const std::vector<week2_benchmark::BenchmarkCell>& cells) {
    const auto path = config.outputDirectory / "metadata.txt";
    std::ofstream output(path, std::ios::binary);
    if (!output) throw std::runtime_error("cannot write " + path.string());
    std::string dnaChecksum = "unavailable";
    std::ostringstream insertionList;
    bool firstDna = true;
    for (const auto& cell : cells) {
        if (cell.family != "dna") continue;
        dnaChecksum = cell.dna_corpus_checksum_fnv1a64;
        if (!firstDna) insertionList << ';';
        firstDna = false;
        insertionList << cell.cell_id << ':' << cell.planted_offset << ':'
                      << cell.pattern.size() << ':' << cell.seed;
    }
    output << "suite=" << suite << '\n'
           << "cells=" << cells.size() << '\n'
           << "warmups_per_algorithm_per_cell=1\n"
           << "measured_runs_per_algorithm_per_cell=9\n"
           << "median=sorted_sample_index_4_of_9\n"
           << "timer=std::chrono::steady_clock\n"
           << "compiler=" << config.compiler << '\n'
           << "build_flags=" << config.buildFlags << '\n'
           << "commit_sha=" << config.commitSha << '\n'
           << "os=" << config.os << '\n'
           << "cpu=" << config.cpu << '\n'
           << "power_source=" << config.powerSource << '\n'
           << "cell_seed_rule=0x42454E43485F3236 + cell_id; DNA uses 0x444E415F32303236 + DNA ordinal\n"
           << "prng=std::mt19937_64\n"
           << "random_symbol_mapping=std::uniform_int_distribution<unsigned int>(0, alphabet_size-1)\n"
           << "cross_toolchain_reproducibility=std::uniform_int_distribution output sequence may differ across standard-library implementations; compare the committed input_manifest.csv checksums\n"
           << "checksum=FNV-1a 64-bit, non-cryptographic input identity check\n"
           << "input_checksum=FNV-1a over 64-bit little-endian text length, 64-bit little-endian pattern length, text bytes, then pattern bytes\n"
           << "dna_corpus_seed=0x444E415F32303236\n"
           << "dna_corpus_text_fnv1a64=" << dnaChecksum
           << '\n'
           << "dna_insertions=cell_id:offset:pattern_length:seed;"
           << insertionList.str() << '\n'
           << "algorithm_order=rotating by measured run index; warm-up order KMP,Naive,Rabin-Karp\n"
           << "timed_region=complete search call including preprocessing and result vector construction\n"
           << "input_generation_and_csv_io=outside timed region\n"
           << "result_checksum=consumed after timer; sink prevents dead-code elimination\n"
           << "validation=all outputs checked against Naive before and after each timing call\n"
           << "rabin_karp_diagnostics=separate untimed pass\n";
}

void writeInputManifest(
    const Config& config,
    const std::vector<week2_benchmark::BenchmarkCell>& allCells) {
    std::vector<std::string> rows;
    rows.reserve(allCells.size());
    for (const auto& cell : allCells) {
        rows.push_back(csv({number(cell.cell_id),
                            cell.input_case_id,
                            cell.family,
                            number(cell.seed),
                            number(cell.text.size()),
                            number(cell.pattern.size()),
                            number(cell.alphabet_size),
                            cell.text_checksum_fnv1a64,
                            cell.pattern_checksum_fnv1a64,
                            cell.input_checksum_fnv1a64,
                            cell.dna_corpus_checksum_fnv1a64,
                            cell.planted_offset,
                            hexBytes(cell.pattern)}));
    }
    writeCsv(config.outputDirectory / "input_manifest.csv",
             week2_benchmark::inputManifestCsvColumns(), rows);
}

void execute(const Config& config) {
    const std::vector<week2_benchmark::BenchmarkCell> allCells =
        week2_benchmark::generateCoreCells();
    if (allCells.size() != 93) {
        throw std::runtime_error("core benchmark generator did not return 93 cells");
    }
    std::vector<week2_benchmark::BenchmarkCell> selected;
    if (config.mode == "all") {
        selected = allCells;
    } else {
        for (const std::size_t cellIndex : week2_benchmark::smokeCellIndices()) {
            if (cellIndex >= allCells.size()) {
                throw std::runtime_error("smoke cell index outside generated suite");
            }
            selected.push_back(allCells[cellIndex]);
        }
    }

    std::filesystem::create_directories(config.outputDirectory);
    const std::string suite = config.mode == "all" ? "core-93" : "core-smoke";
    std::vector<std::string> rawRows;
    std::vector<std::string> summaryRows;
    std::vector<std::string> diagnosticRows;
    rawRows.reserve(selected.size() * 3 * 9);
    summaryRows.reserve(selected.size() * 3);
    diagnosticRows.reserve(selected.size());

    for (const auto& cell : selected) {
        // The correctness oracle and input preparation are outside timing.
        const std::vector<int> expected = NaiveSearch(cell.text, cell.pattern);
        for (const Algorithm& algorithm : kAlgorithms) {
            const std::vector<int> actual = algorithm.search(cell.text, cell.pattern);
            if (actual != expected) {
                throw std::runtime_error("preflight output mismatch in " +
                                         cell.input_case_id + " for " + algorithm.name);
            }
        }

        for (const Algorithm& algorithm : kAlgorithms) {
            (void)timeOneSearch(algorithm, cell, expected);  // One warm-up.
        }

        std::array<std::vector<std::uint64_t>, 3> samples;
        for (auto& algorithmSamples : samples) algorithmSamples.reserve(9);
        for (int runIndex = 0; runIndex < 9; ++runIndex) {
            for (int slot = 0; slot < 3; ++slot) {
                const std::size_t algorithmIndex =
                    static_cast<std::size_t>((runIndex + slot) % 3);
                const Algorithm& algorithm = kAlgorithms[algorithmIndex];
                const std::uint64_t elapsed =
                    timeOneSearch(algorithm, cell, expected);
                samples[algorithmIndex].push_back(elapsed);
                rawRows.push_back(csv(rawFields(suite, cell, algorithm, runIndex + 1,
                                                elapsed, expected.size(), config)));
            }
        }

        for (std::size_t algorithmIndex = 0; algorithmIndex < kAlgorithms.size();
             ++algorithmIndex) {
            const std::uint64_t median =
                week2_benchmark::exactOddMedian(samples[algorithmIndex]);
            summaryRows.push_back(csv(summaryFields(
                suite, cell, kAlgorithms[algorithmIndex], median, expected.size(),
                config)));
            std::cout << "[PASS] " << cell.input_case_id << ' '
                      << cell.family << ' ' << kAlgorithms[algorithmIndex].name
                      << " median_ns=" << median
                      << " matches=" << expected.size() << '\n';
        }

        rabin_karp_internal::SearchStats stats;
        const std::vector<int> diagnosticMatches =
            rabin_karp_internal::searchWithBase(cell.text, cell.pattern, 257,
                                                &stats);
        if (diagnosticMatches != expected ||
            stats.hash_candidate_count !=
                expected.size() + stats.false_collision_count) {
            throw std::runtime_error("Rabin-Karp diagnostics invariant failed in " +
                                     cell.input_case_id);
        }
        diagnosticRows.push_back(csv({
            suite,
            number(cell.cell_id),
            cell.input_case_id,
            number(stats.hash_candidate_count),
            number(stats.false_collision_count),
            number(stats.verification_symbol_comparisons),
            number(diagnosticMatches.size())}));
    }

    writeCsv(config.outputDirectory / "raw.csv",
             week2_benchmark::rawCsvColumns(), rawRows);
    writeCsv(config.outputDirectory / "summary.csv",
             week2_benchmark::summaryCsvColumns(), summaryRows);
    writeCsv(config.outputDirectory / "rabin_karp_diagnostics.csv",
             week2_benchmark::diagnosticCsvColumns(), diagnosticRows);
    writeMetadata(config, suite, selected);
    writeInputManifest(config, selected);
    std::cout << "Benchmark " << suite << " PASS: cells=" << selected.size()
              << " raw_rows=" << rawRows.size()
              << " summary_rows=" << summaryRows.size()
              << " diagnostics_rows=" << diagnosticRows.size()
              << " sink=" << gResultSink << '\n';
}

}  // namespace

int main(int argc, char** argv) {
    try {
        const Config config = parseArguments(argc, argv);
        execute(config);
    } catch (const std::exception& error) {
        std::cerr << "[FAIL] " << error.what() << '\n';
        return 1;
    }
    return 0;
}
