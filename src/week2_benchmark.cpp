#include "week2_benchmark.h"

#include <algorithm>
#include <array>
#include <iomanip>
#include <random>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace week2_benchmark {
namespace {

constexpr std::uint64_t kCoreSeed = 0x42454E43485F3236ULL;
constexpr std::uint64_t kDnaSeed = 0x444E415F32303236ULL;
constexpr std::size_t kMiB = 1024 * 1024;

std::string randomBytes(std::mt19937_64& generator, std::size_t length,
                        unsigned int alphabetSize) {
    std::uniform_int_distribution<unsigned int> symbol(0, alphabetSize - 1);
    std::string value(length, '\0');
    for (char& byte : value) {
        byte = static_cast<char>(symbol(generator));
    }
    return value;
}

std::string randomDna(std::mt19937_64& generator, std::size_t length) {
    constexpr char bases[] = {'A', 'C', 'G', 'T'};
    std::uniform_int_distribution<unsigned int> symbol(0, 3);
    std::string value(length, 'A');
    for (char& base : value) base = bases[symbol(generator)];
    return value;
}

BenchmarkCell makeCell(std::size_t id, std::string family,
                       std::uint64_t seed, unsigned int alphabetSize,
                       std::string text, std::string pattern,
                       std::string dnaCorpusChecksum = {},
                       std::string plantedOffset = {}) {
    BenchmarkCell cell;
    cell.cell_id = id;
    std::ostringstream inputId;
    inputId << "core-" << std::setw(3) << std::setfill('0') << id;
    cell.input_case_id = inputId.str();
    cell.family = std::move(family);
    cell.seed = seed;
    cell.alphabet_size = alphabetSize;
    cell.text = std::move(text);
    cell.pattern = std::move(pattern);
    cell.text_checksum_fnv1a64 = fnv1a64Hex(cell.text);
    cell.pattern_checksum_fnv1a64 = fnv1a64Hex(cell.pattern);
    std::string framedInput;
    for (const std::uint64_t size : {
             static_cast<std::uint64_t>(cell.text.size()),
             static_cast<std::uint64_t>(cell.pattern.size())}) {
        for (unsigned int shift = 0; shift < 64; shift += 8) {
            framedInput.push_back(static_cast<char>((size >> shift) & 0xFFU));
        }
    }
    framedInput.append(cell.text);
    framedInput.append(cell.pattern);
    cell.input_checksum_fnv1a64 = fnv1a64Hex(framedInput);
    cell.dna_corpus_checksum_fnv1a64 = std::move(dnaCorpusChecksum);
    cell.planted_offset = std::move(plantedOffset);
    return cell;
}

const std::vector<std::string> kRawColumns = {
    "suite", "cell_id", "input_case_id", "family", "algorithm", "seed",
    "length_unit", "text_length", "pattern_length", "alphabet_size",
    "hash_base", "run_index", "elapsed_ns", "match_count", "compiler",
    "build_flags", "commit_sha", "text_checksum_fnv1a64",
    "pattern_checksum_fnv1a64", "input_checksum_fnv1a64",
    "dna_corpus_checksum_fnv1a64", "planted_offset"};

const std::vector<std::string> kSummaryColumns = {
    "suite", "cell_id", "input_case_id", "family", "algorithm", "seed",
    "length_unit", "text_length", "pattern_length", "alphabet_size",
    "hash_base", "measured_runs", "median_ns", "match_count", "compiler",
    "build_flags", "commit_sha", "text_checksum_fnv1a64",
    "pattern_checksum_fnv1a64", "input_checksum_fnv1a64",
    "dna_corpus_checksum_fnv1a64", "planted_offset"};

const std::vector<std::string> kInputManifestColumns = {
    "cell_id", "input_case_id", "family", "seed", "text_length",
    "pattern_length", "alphabet_size", "text_checksum_fnv1a64",
    "pattern_checksum_fnv1a64", "input_checksum_fnv1a64",
    "dna_corpus_checksum_fnv1a64", "planted_offset", "pattern_hex"};

const std::vector<std::string> kDiagnosticColumns = {
    "suite", "cell_id", "input_case_id", "hash_candidate_count",
    "false_collision_count", "verification_symbol_comparisons", "match_count"};

}  // namespace

std::vector<BenchmarkCell> generateCoreCells() {
    const std::array<std::size_t, 4> textLengths = {1000, 16000, 256000,
                                                    1000000};
    const std::array<std::size_t, 4> randomPatternLengths = {8, 32, 128, 512};
    const std::array<unsigned int, 3> alphabetSizes = {4, 26, 256};
    const std::array<std::size_t, 3> adversarialPatternLengths = {32, 128, 512};
    const std::array<std::size_t, 4> densePatternLengths = {1, 8, 32, 128};
    const std::array<std::size_t, 5> dnaPatternLengths = {8, 16, 32, 64, 128};
    const std::array<std::size_t, 5> dnaOffsets = {1000, 100000, 250000,
                                                  500000, 900000};

    std::vector<BenchmarkCell> cells;
    cells.reserve(93);

    // Stable nested-loop order makes seed = base seed + cell ID reproducible.
    for (const std::size_t textLength : textLengths) {
        for (const std::size_t patternLength : randomPatternLengths) {
            for (const unsigned int alphabet : alphabetSizes) {
                const std::uint64_t seed = kCoreSeed + cells.size();
                std::mt19937_64 generator(seed);
                std::string text = randomBytes(generator, textLength, alphabet);
                std::string pattern = randomBytes(generator, patternLength, alphabet);
                cells.push_back(makeCell(cells.size(), "random", seed, alphabet,
                                         std::move(text), std::move(pattern)));
            }
        }
    }

    for (const std::size_t textLength : textLengths) {
        for (const std::size_t patternLength : adversarialPatternLengths) {
            const std::uint64_t seed = kCoreSeed + cells.size();
            std::string text(textLength - 1, 'a');
            text.push_back('b');
            std::string pattern(patternLength - 1, 'a');
            pattern.push_back('b');
            cells.push_back(makeCell(cells.size(), "near_worst_case", seed, 2,
                                     std::move(text), std::move(pattern)));
        }
    }

    for (const std::size_t textLength : textLengths) {
        for (const std::size_t patternLength : adversarialPatternLengths) {
            const std::uint64_t seed = kCoreSeed + cells.size();
            std::string text(textLength, 'a');
            std::string pattern(patternLength - 1, 'a');
            pattern.push_back('b');
            cells.push_back(makeCell(cells.size(), "repeated_prefix_no_match",
                                     seed, 2, std::move(text),
                                     std::move(pattern)));
        }
    }

    for (const std::size_t textLength : textLengths) {
        for (const std::size_t patternLength : densePatternLengths) {
            const std::uint64_t seed = kCoreSeed + cells.size();
            cells.push_back(makeCell(cells.size(), "dense_output", seed, 1,
                                     std::string(textLength, 'a'),
                                     std::string(patternLength, 'a')));
        }
    }

    std::mt19937_64 dnaGenerator(kDnaSeed);
    std::string dnaCorpus = randomDna(dnaGenerator, kMiB);
    std::array<std::string, 5> dnaPatterns;
    for (std::size_t index = 0; index < dnaPatternLengths.size(); ++index) {
        const std::size_t patternLength = dnaPatternLengths[index];
        const std::uint64_t seed = kDnaSeed + index;
        std::mt19937_64 patternGenerator(seed);
        dnaPatterns[index] = randomDna(patternGenerator, patternLength);
        dnaCorpus.replace(dnaOffsets[index], patternLength, dnaPatterns[index]);
    }
    const std::string dnaCorpusChecksum = fnv1a64Hex(dnaCorpus);
    for (std::size_t index = 0; index < dnaPatternLengths.size(); ++index) {
        const std::uint64_t seed = kDnaSeed + index;
        cells.push_back(makeCell(cells.size(), "dna", seed, 4, dnaCorpus,
                                 dnaPatterns[index], dnaCorpusChecksum,
                                 std::to_string(dnaOffsets[index])));
    }

    return cells;
}

std::string fnv1a64Hex(const std::string& bytes) {
    std::uint64_t hash = 14695981039346656037ULL;
    for (const unsigned char byte : bytes) {
        hash ^= byte;
        hash *= 1099511628211ULL;
    }
    std::ostringstream output;
    output << std::hex << std::setfill('0') << std::setw(16) << hash;
    return output.str();
}

std::vector<std::size_t> smokeCellIndices() {
    // One random, both adversarial families, dense output, and DNA.
    return {0, 48, 60, 72, 88};
}

std::uint64_t exactOddMedian(std::vector<std::uint64_t> values) {
    if (values.empty() || values.size() % 2 == 0) {
        throw std::invalid_argument("exactOddMedian requires an odd non-empty sample");
    }
    const std::size_t middle = values.size() / 2;
    std::nth_element(values.begin(), values.begin() + middle, values.end());
    return values[middle];
}

const std::vector<std::string>& rawCsvColumns() { return kRawColumns; }
const std::vector<std::string>& summaryCsvColumns() { return kSummaryColumns; }
const std::vector<std::string>& diagnosticCsvColumns() { return kDiagnosticColumns; }
const std::vector<std::string>& inputManifestCsvColumns() {
    return kInputManifestColumns;
}

std::string toCsvRecord(const std::vector<std::string>& fields) {
    std::ostringstream output;
    for (std::size_t index = 0; index < fields.size(); ++index) {
        if (index != 0) output << ',';
        const std::string& field = fields[index];
        const bool quote = field.find_first_of(",\"\r\n") != std::string::npos;
        if (quote) output << '"';
        for (const char value : field) {
            if (value == '"') output << "\"\"";
            else output << value;
        }
        if (quote) output << '"';
    }
    return output.str();
}

std::vector<std::string> parseCsvRecord(const std::string& record) {
    std::vector<std::string> fields;
    std::string field;
    bool quoted = false;
    for (std::size_t index = 0; index < record.size(); ++index) {
        const char value = record[index];
        if (quoted) {
            if (value == '"') {
                if (index + 1 < record.size() && record[index + 1] == '"') {
                    field.push_back('"');
                    ++index;
                } else {
                    quoted = false;
                }
            } else {
                field.push_back(value);
            }
        } else if (value == ',' ) {
            fields.push_back(field);
            field.clear();
        } else if (value == '"' && field.empty()) {
            quoted = true;
        } else {
            field.push_back(value);
        }
    }
    if (quoted) throw std::invalid_argument("unterminated quoted CSV field");
    fields.push_back(field);
    return fields;
}

}  // namespace week2_benchmark
