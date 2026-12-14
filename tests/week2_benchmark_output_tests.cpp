#include "week2_benchmark.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

using Fields = std::vector<std::string>;
using Rows = std::vector<Fields>;

struct CsvBundle {
    Rows raw;
    Rows summary;
    Rows diagnostics;
    Rows manifest;
    std::map<std::string, std::string> metadata;
};

struct Group {
    std::vector<std::uint64_t> times;
    std::set<std::uint64_t> runIndices;
    std::string matchCount;
    Fields identity;
};

void require(bool condition, const std::string& message) {
    if (!condition) throw std::runtime_error(message);
}

Rows readCsv(const std::filesystem::path& path) {
    std::ifstream input(path, std::ios::binary);
    if (!input) throw std::runtime_error("cannot read " + path.string());
    Rows rows;
    std::string line;
    while (std::getline(input, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        rows.push_back(week2_benchmark::parseCsvRecord(line));
    }
    return rows;
}

CsvBundle readBundle(const std::filesystem::path& directory) {
    CsvBundle bundle;
    bundle.raw = readCsv(directory / "raw.csv");
    bundle.summary = readCsv(directory / "summary.csv");
    bundle.diagnostics = readCsv(directory / "rabin_karp_diagnostics.csv");
    bundle.manifest = readCsv(directory / "input_manifest.csv");

    std::ifstream metadata(directory / "metadata.txt");
    if (!metadata) throw std::runtime_error("cannot read metadata.txt");
    std::string line;
    while (std::getline(metadata, line)) {
        const std::size_t separator = line.find('=');
        if (separator == std::string::npos) continue;
        bundle.metadata[line.substr(0, separator)] = line.substr(separator + 1);
    }
    return bundle;
}

std::size_t column(const Fields& header, const std::string& name) {
    const auto found = std::find(header.begin(), header.end(), name);
    if (found == header.end()) throw std::runtime_error("missing CSV column " + name);
    return static_cast<std::size_t>(found - header.begin());
}

std::uint64_t toNumber(const std::string& value) {
    std::size_t consumed = 0;
    const std::uint64_t parsed = std::stoull(value, &consumed);
    if (consumed != value.size()) throw std::runtime_error("invalid CSV number");
    return parsed;
}

bool isHexString(const std::string& value) {
    return std::all_of(value.begin(), value.end(), [](unsigned char character) {
        return (character >= '0' && character <= '9') ||
               (character >= 'a' && character <= 'f');
    });
}

bool isHexDigest(const std::string& value) {
    return value.size() == 16 && isHexString(value);
}

bool isGitSha(const std::string& value) {
    return value.size() == 40 &&
           std::all_of(value.begin(), value.end(), [](unsigned char character) {
               return (character >= '0' && character <= '9') ||
                      (character >= 'a' && character <= 'f') ||
                      (character >= 'A' && character <= 'F');
           });
}

Fields rawIdentity(const Fields& row, const Fields& header) {
    static const std::vector<std::string> identityColumns = {
        "suite", "cell_id", "input_case_id", "family", "seed",
        "length_unit", "text_length", "pattern_length", "alphabet_size",
        "compiler", "build_flags", "commit_sha", "text_checksum_fnv1a64",
        "pattern_checksum_fnv1a64", "input_checksum_fnv1a64",
        "dna_corpus_checksum_fnv1a64", "planted_offset"};
    Fields result;
    for (const auto& name : identityColumns) result.push_back(row.at(column(header, name)));
    return result;
}

const std::vector<std::string>& identityColumns() {
    static const std::vector<std::string> names = {
        "suite", "cell_id", "input_case_id", "family", "seed",
        "length_unit", "text_length", "pattern_length", "alphabet_size",
        "compiler", "build_flags", "commit_sha", "text_checksum_fnv1a64",
        "pattern_checksum_fnv1a64", "input_checksum_fnv1a64",
        "dna_corpus_checksum_fnv1a64", "planted_offset"};
    return names;
}

std::string identityValue(const Fields& identity, const std::string& name) {
    const auto& names = identityColumns();
    const auto found = std::find(names.begin(), names.end(), name);
    if (found == names.end()) throw std::runtime_error("unknown identity field " + name);
    return identity.at(static_cast<std::size_t>(found - names.begin()));
}

void validate(const CsvBundle& bundle) {
    require(!bundle.raw.empty() && !bundle.summary.empty() &&
                !bundle.diagnostics.empty() && !bundle.manifest.empty(),
            "one or more CSV files are empty");
    const Fields& rawHeader = week2_benchmark::rawCsvColumns();
    const Fields& summaryHeader = week2_benchmark::summaryCsvColumns();
    const Fields& diagnosticHeader = week2_benchmark::diagnosticCsvColumns();
    const Fields& manifestHeader = week2_benchmark::inputManifestCsvColumns();
    require(bundle.raw.front() == rawHeader && bundle.summary.front() == summaryHeader &&
                bundle.diagnostics.front() == diagnosticHeader &&
                bundle.manifest.front() == manifestHeader,
            "CSV header does not match declared schema");

    const auto suiteValue = bundle.metadata.find("suite");
    const auto cellsValue = bundle.metadata.find("cells");
    const auto commitValue = bundle.metadata.find("commit_sha");
    require(suiteValue != bundle.metadata.end() && cellsValue != bundle.metadata.end() &&
                commitValue != bundle.metadata.end(),
            "metadata is missing suite, cells, or commit_sha");
    const std::string& suite = suiteValue->second;
    const std::size_t expectedCellCount = suite == "core-smoke" ? 5 :
                                          suite == "core-93" ? 93 : 0;
    require(expectedCellCount != 0, "unsupported benchmark suite in metadata");
    require(toNumber(cellsValue->second) == expectedCellCount,
            "metadata cell count does not match suite");
    require(isGitSha(commitValue->second),
            "metadata commit_sha must be a full Git SHA");
    require(bundle.metadata.count("compiler") && bundle.metadata.count("build_flags") &&
                bundle.metadata.count("os") && bundle.metadata.count("cpu") &&
                bundle.metadata.count("power_source") &&
                bundle.metadata.count("input_checksum") &&
                bundle.metadata.count("cross_toolchain_reproducibility"),
            "metadata is missing required toolchain/reproducibility fields");
    require(bundle.metadata.at("timer") == "std::chrono::steady_clock" &&
                bundle.metadata.at("warmups_per_algorithm_per_cell") == "1" &&
                bundle.metadata.at("measured_runs_per_algorithm_per_cell") == "9" &&
                bundle.metadata.at("median") == "sorted_sample_index_4_of_9",
            "metadata timing protocol differs from the committed plan");

    std::set<std::string> expectedCells;
    if (suite == "core-smoke") {
        expectedCells = {"0", "48", "60", "72", "88"};
    } else {
        for (std::size_t id = 0; id < 93; ++id) expectedCells.insert(std::to_string(id));
    }
    const std::set<std::string> expectedAlgorithms = {"KMP", "Naive", "Rabin-Karp"};
    require(bundle.raw.size() == 1 + expectedCellCount * 3 * 9,
            "raw CSV row count does not match cells x algorithms x nine runs");
    require(bundle.summary.size() == 1 + expectedCellCount * 3,
            "summary CSV row count does not match cells x algorithms");
    require(bundle.diagnostics.size() == 1 + expectedCellCount,
            "diagnostic CSV row count does not match cell count");
    require(bundle.manifest.size() == 1 + expectedCellCount,
            "input manifest row count does not match cell count");

    const std::size_t rawSuite = column(rawHeader, "suite");
    const std::size_t rawCell = column(rawHeader, "cell_id");
    const std::size_t rawAlgorithm = column(rawHeader, "algorithm");
    const std::size_t rawRun = column(rawHeader, "run_index");
    const std::size_t rawElapsed = column(rawHeader, "elapsed_ns");
    const std::size_t rawMatches = column(rawHeader, "match_count");
    const std::size_t rawHashBase = column(rawHeader, "hash_base");
    const std::size_t rawCommit = column(rawHeader, "commit_sha");
    const std::size_t rawTextChecksum = column(rawHeader, "text_checksum_fnv1a64");
    const std::size_t rawPatternChecksum = column(rawHeader, "pattern_checksum_fnv1a64");
    const std::size_t rawInputChecksum = column(rawHeader, "input_checksum_fnv1a64");
    const std::size_t rawDnaChecksum = column(rawHeader, "dna_corpus_checksum_fnv1a64");
    const std::size_t rawOffset = column(rawHeader, "planted_offset");

    std::map<std::string, Group> groups;
    std::map<std::string, Fields> cellIdentities;
    std::map<std::string, std::map<std::string, std::string>> matchCounts;
    for (std::size_t index = 1; index < bundle.raw.size(); ++index) {
        const Fields& row = bundle.raw[index];
        require(row.size() == rawHeader.size(), "raw data row has wrong field count");
        require(row[rawSuite] == suite, "raw suite differs from metadata");
        require(expectedCells.count(row[rawCell]) != 0, "unexpected raw cell ID");
        const std::size_t cellId = static_cast<std::size_t>(toNumber(row[rawCell]));
        const std::string expectedFamily = cellId < 48 ? "random" :
                                           cellId < 60 ? "near_worst_case" :
                                           cellId < 72 ? "repeated_prefix_no_match" :
                                           cellId < 88 ? "dense_output" : "dna";
        require(row[column(rawHeader, "family")] == expectedFamily,
                "family name does not match its documented cell ID range");
        require(expectedAlgorithms.count(row[rawAlgorithm]) != 0,
                "unexpected algorithm name in raw data");
        require(row[rawCommit] == commitValue->second,
                "raw commit SHA differs from metadata");
        require(row[column(rawHeader, "compiler")] == bundle.metadata.at("compiler") &&
                    row[column(rawHeader, "build_flags")] == bundle.metadata.at("build_flags"),
                "raw compiler/flags differ from metadata");
        const std::uint64_t runIndex = toNumber(row[rawRun]);
        require(runIndex >= 1 && runIndex <= 9, "run index is outside 1..9");
        (void)toNumber(row[rawElapsed]);
        const std::string expectedHashBase = row[rawAlgorithm] == "Rabin-Karp" ? "257" : "";
        require(row[rawHashBase] == expectedHashBase,
                "hash base is inconsistent with algorithm");
        require(isHexDigest(row[rawTextChecksum]) &&
                    isHexDigest(row[rawPatternChecksum]) &&
                    isHexDigest(row[rawInputChecksum]),
                "raw input checksums must be 16-digit FNV-1a hex strings");
        if (row[column(rawHeader, "family")] == "dna") {
            require(isHexDigest(row[rawDnaChecksum]) && !row[rawOffset].empty(),
                    "DNA rows must include corpus checksum and insertion offset");
        } else {
            require(row[rawDnaChecksum].empty() && row[rawOffset].empty(),
                    "non-DNA rows must not contain DNA-only metadata");
        }

        const Fields identity = rawIdentity(row, rawHeader);
        const auto [cellEntry, newCell] = cellIdentities.emplace(row[rawCell], identity);
        require(newCell || cellEntry->second == identity,
                "raw cell metadata changes between algorithms/runs");
        const std::string key = row[rawCell] + "/" + row[rawAlgorithm];
        Group& group = groups[key];
        if (group.times.empty()) group.identity = identity;
        require(group.identity == identity, "raw metadata differs within a run group");
        group.times.push_back(toNumber(row[rawElapsed]));
        require(group.runIndices.insert(runIndex).second,
                "duplicate run index within algorithm/cell");
        if (group.matchCount.empty()) group.matchCount = row[rawMatches];
        require(group.matchCount == row[rawMatches],
                "match count changes between raw runs");
        matchCounts[row[rawCell]][row[rawAlgorithm]] = row[rawMatches];
    }
    require(cellIdentities.size() == expectedCellCount,
            "raw data does not cover the expected cell IDs");
    require(groups.size() == expectedCellCount * expectedAlgorithms.size(),
            "raw data does not cover each algorithm/cell pair");
    for (const auto& cell : expectedCells) {
        require(matchCounts[cell].size() == expectedAlgorithms.size(),
                "cell is missing an algorithm match count");
        const std::string expected = matchCounts[cell].at("KMP");
        require(matchCounts[cell].at("Naive") == expected &&
                    matchCounts[cell].at("Rabin-Karp") == expected,
                "match count differs across the three algorithms");
    }
    for (const auto& [key, group] : groups) {
        (void)key;
        require(group.times.size() == 9 && group.runIndices.size() == 9,
                "each algorithm/cell must have exactly nine unique runs");
        for (std::uint64_t run = 1; run <= 9; ++run) {
            require(group.runIndices.count(run) == 1,
                    "algorithm/cell is missing a run index");
        }
    }

    const std::size_t summarySuite = column(summaryHeader, "suite");
    const std::size_t summaryCell = column(summaryHeader, "cell_id");
    const std::size_t summaryAlgorithm = column(summaryHeader, "algorithm");
    const std::size_t summaryRuns = column(summaryHeader, "measured_runs");
    const std::size_t summaryMedian = column(summaryHeader, "median_ns");
    const std::size_t summaryMatches = column(summaryHeader, "match_count");
    const std::size_t summaryHashBase = column(summaryHeader, "hash_base");
    std::set<std::string> summaryKeys;
    for (std::size_t index = 1; index < bundle.summary.size(); ++index) {
        const Fields& row = bundle.summary[index];
        require(row.size() == summaryHeader.size(),
                "summary data row has wrong field count");
        require(row[summarySuite] == suite && expectedCells.count(row[summaryCell]) == 1,
                "summary contains wrong suite or cell ID");
        require(expectedAlgorithms.count(row[summaryAlgorithm]) == 1,
                "summary contains unexpected algorithm");
        require(toNumber(row[summaryRuns]) == 9,
                "summary measured_runs must be 9");
        const std::string key = row[summaryCell] + "/" + row[summaryAlgorithm];
        require(summaryKeys.insert(key).second, "duplicate summary algorithm/cell row");
        const auto found = groups.find(key);
        require(found != groups.end(), "summary row has no raw run group");
        std::vector<std::uint64_t> ordered = found->second.times;
        std::sort(ordered.begin(), ordered.end());
        require(toNumber(row[summaryMedian]) == ordered[4],
                "summary median differs from all nine raw timings");
        require(row[summaryMatches] == found->second.matchCount,
                "summary match count differs from raw runs");
        require(rawIdentity(row, summaryHeader) == found->second.identity,
                "summary metadata differs from raw data");
        const std::string expectedHashBase = row[summaryAlgorithm] == "Rabin-Karp" ? "257" : "";
        require(row[summaryHashBase] == expectedHashBase,
                "summary hash base is inconsistent with algorithm");
    }
    require(summaryKeys.size() == expectedCellCount * expectedAlgorithms.size(),
            "summary is missing algorithm/cell pairs");

    const std::size_t diagnosticSuite = column(diagnosticHeader, "suite");
    const std::size_t diagnosticCell = column(diagnosticHeader, "cell_id");
    const std::size_t candidateColumn = column(diagnosticHeader, "hash_candidate_count");
    const std::size_t collisionColumn = column(diagnosticHeader, "false_collision_count");
    const std::size_t diagnosticMatches = column(diagnosticHeader, "match_count");
    std::set<std::string> diagnosticCells;
    for (std::size_t index = 1; index < bundle.diagnostics.size(); ++index) {
        const Fields& row = bundle.diagnostics[index];
        require(row.size() == diagnosticHeader.size(),
                "diagnostic row has wrong field count");
        require(row[diagnosticSuite] == suite && expectedCells.count(row[diagnosticCell]) == 1,
                "diagnostics contain wrong suite or cell ID");
        require(diagnosticCells.insert(row[diagnosticCell]).second,
                "duplicate diagnostic cell ID");
        const std::uint64_t candidates = toNumber(row[candidateColumn]);
        const std::uint64_t collisions = toNumber(row[collisionColumn]);
        const std::uint64_t matches = toNumber(row[diagnosticMatches]);
        require(candidates == collisions + matches,
                "candidate count != true matches + false collisions");
        require(toNumber(matchCounts[row[diagnosticCell]].at("KMP")) == matches,
                "diagnostic match count differs from algorithm outputs");
    }
    require(diagnosticCells == expectedCells,
            "diagnostics do not cover the exact expected cell IDs");

    const std::size_t manifestCell = column(manifestHeader, "cell_id");
    const std::size_t manifestInput = column(manifestHeader, "input_case_id");
    const std::size_t manifestFamily = column(manifestHeader, "family");
    const std::size_t manifestSeed = column(manifestHeader, "seed");
    const std::size_t manifestTextLength = column(manifestHeader, "text_length");
    const std::size_t manifestPatternLength = column(manifestHeader, "pattern_length");
    const std::size_t manifestAlphabet = column(manifestHeader, "alphabet_size");
    const std::size_t manifestTextChecksum = column(manifestHeader, "text_checksum_fnv1a64");
    const std::size_t manifestPatternChecksum = column(manifestHeader, "pattern_checksum_fnv1a64");
    const std::size_t manifestInputChecksum = column(manifestHeader, "input_checksum_fnv1a64");
    const std::size_t manifestDnaChecksum = column(manifestHeader, "dna_corpus_checksum_fnv1a64");
    const std::size_t manifestOffset = column(manifestHeader, "planted_offset");
    const std::size_t manifestPatternHex = column(manifestHeader, "pattern_hex");
    std::set<std::string> manifestCells;
    std::map<std::string, std::size_t> manifestFamilyCounts;
    std::string sharedDnaTextChecksum;
    std::string sharedDnaCorpusChecksum;
    const std::array<std::size_t, 5> expectedDnaLengths = {8, 16, 32, 64, 128};
    const std::array<std::size_t, 5> expectedDnaOffsets = {
        1000, 100000, 250000, 500000, 900000};
    const std::uint64_t dnaSeed = 0x444E415F32303236ULL;
    std::size_t dnaOrdinal = 0;
    for (std::size_t index = 1; index < bundle.manifest.size(); ++index) {
        const Fields& row = bundle.manifest[index];
        require(row.size() == manifestHeader.size(),
                "input manifest row has wrong field count");
        require(expectedCells.count(row[manifestCell]) == 1,
                "input manifest contains unexpected cell ID");
        require(manifestCells.insert(row[manifestCell]).second,
                "duplicate input manifest cell ID");
        require(isHexDigest(row[manifestTextChecksum]) &&
                    isHexDigest(row[manifestPatternChecksum]) &&
                    isHexDigest(row[manifestInputChecksum]),
                "manifest input checksums are invalid");
        require(row[manifestPatternHex].size() == toNumber(row[manifestPatternLength]) * 2,
                "manifest pattern hex length differs from pattern length");
        require(isHexString(row[manifestPatternHex]),
                "manifest pattern_hex contains non-hex digits");
        const std::string cell = row[manifestCell];
        const auto rawIdentityFound = cellIdentities.find(cell);
        require(rawIdentityFound != cellIdentities.end(),
                "manifest cell is missing raw data");
        const Fields& identity = rawIdentityFound->second;
        require(identityValue(identity, "input_case_id") == row[manifestInput] &&
                    identityValue(identity, "family") == row[manifestFamily] &&
                    identityValue(identity, "seed") == row[manifestSeed] &&
                    identityValue(identity, "text_length") == row[manifestTextLength] &&
                    identityValue(identity, "pattern_length") == row[manifestPatternLength] &&
                    identityValue(identity, "alphabet_size") == row[manifestAlphabet] &&
                    identityValue(identity, "text_checksum_fnv1a64") == row[manifestTextChecksum] &&
                    identityValue(identity, "pattern_checksum_fnv1a64") == row[manifestPatternChecksum] &&
                    identityValue(identity, "input_checksum_fnv1a64") == row[manifestInputChecksum] &&
                    identityValue(identity, "dna_corpus_checksum_fnv1a64") == row[manifestDnaChecksum] &&
                    identityValue(identity, "planted_offset") == row[manifestOffset],
                "input manifest metadata differs from raw timing rows");
        ++manifestFamilyCounts[row[manifestFamily]];
        if (row[manifestFamily] == "dna") {
            require(isHexDigest(row[manifestDnaChecksum]) && !row[manifestOffset].empty(),
                    "DNA manifest lacks corpus checksum or offset");
            if (sharedDnaTextChecksum.empty()) {
                sharedDnaTextChecksum = row[manifestTextChecksum];
                sharedDnaCorpusChecksum = row[manifestDnaChecksum];
            } else {
                require(sharedDnaTextChecksum == row[manifestTextChecksum] &&
                            sharedDnaCorpusChecksum == row[manifestDnaChecksum],
                        "DNA pattern cells do not refer to the same corpus");
            }
            const std::size_t expectedId = 88 + dnaOrdinal;
            require(dnaOrdinal < expectedDnaLengths.size() &&
                        toNumber(cell) == expectedId &&
                        toNumber(row[manifestTextLength]) == 1024 * 1024 &&
                        toNumber(row[manifestPatternLength]) == expectedDnaLengths[dnaOrdinal] &&
                        toNumber(row[manifestAlphabet]) == 4 &&
                        toNumber(row[manifestSeed]) == dnaSeed + dnaOrdinal &&
                        row[manifestOffset] == std::to_string(expectedDnaOffsets[dnaOrdinal]),
                    "DNA pattern metadata differs from the five-cell common-corpus plan");
            ++dnaOrdinal;
        } else {
            require(row[manifestDnaChecksum].empty() && row[manifestOffset].empty(),
                    "non-DNA manifest row contains DNA-specific metadata");
        }
    }
    require(manifestCells == expectedCells,
            "input manifest does not cover the exact expected cell IDs");
    require((suite == "core-93" && dnaOrdinal == 5) ||
                (suite == "core-smoke" && dnaOrdinal == 1),
            "input manifest has an unexpected DNA cell count");
    const std::map<std::string, std::size_t> expectedFamilyCounts =
        suite == "core-93"
            ? std::map<std::string, std::size_t>{{"random", 48},
                                                 {"near_worst_case", 12},
                                                 {"repeated_prefix_no_match", 12},
                                                 {"dense_output", 16}, {"dna", 5}}
            : std::map<std::string, std::size_t>{{"random", 1},
                                                 {"near_worst_case", 1},
                                                 {"repeated_prefix_no_match", 1},
                                                 {"dense_output", 1}, {"dna", 1}};
    require(manifestFamilyCounts == expectedFamilyCounts,
            "input manifest family counts differ from the selected suite");
    if (!sharedDnaCorpusChecksum.empty()) {
        const auto checksumMeta = bundle.metadata.find("dna_corpus_text_fnv1a64");
        require(checksumMeta != bundle.metadata.end() &&
                    checksumMeta->second == sharedDnaCorpusChecksum,
                "metadata DNA corpus checksum differs from input manifest");
    }
}

template <typename Mutator>
void expectRejected(const std::string& name, const CsvBundle& original,
                    Mutator mutate) {
    CsvBundle corrupted = original;
    mutate(corrupted);
    bool rejected = false;
    try {
        validate(corrupted);
    } catch (const std::exception&) {
        rejected = true;
    }
    require(rejected, "validator accepted corrupted dataset: " + name);
}

void testNegativeCases(const CsvBundle& original) {
    const Fields& rawHeader = original.raw.front();
    const Fields& summaryHeader = original.summary.front();
    const Fields& diagnosticHeader = original.diagnostics.front();
    const Fields& manifestHeader = original.manifest.front();

    expectRejected("missing raw row", original, [](CsvBundle& data) {
        data.raw.pop_back();
    });
    expectRejected("duplicate run index", original, [&](CsvBundle& data) {
        const auto cell = column(rawHeader, "cell_id");
        const auto algorithm = column(rawHeader, "algorithm");
        const auto run = column(rawHeader, "run_index");
        std::string keyCell;
        std::string keyAlgorithm;
        std::size_t first = 1;
        while (first < data.raw.size() && data.raw[first][run] != "1") ++first;
        keyCell = data.raw[first][cell];
        keyAlgorithm = data.raw[first][algorithm];
        for (std::size_t index = first + 1; index < data.raw.size(); ++index) {
            if (data.raw[index][cell] == keyCell &&
                data.raw[index][algorithm] == keyAlgorithm) {
                data.raw[index][run] = "1";
                return;
            }
        }
    });
    expectRejected("unexpected algorithm", original, [&](CsvBundle& data) {
        data.raw[1][column(rawHeader, "algorithm")] = "Bogus";
    });
    expectRejected("cross-algorithm match count disagreement", original,
                   [&](CsvBundle& data) {
        const auto cell = column(rawHeader, "cell_id");
        const auto algorithm = column(rawHeader, "algorithm");
        const auto matches = column(rawHeader, "match_count");
        const std::string targetCell = data.raw[1][cell];
        for (std::size_t index = 1; index < data.raw.size(); ++index) {
            auto& row = data.raw[index];
            if (row[cell] == targetCell && row[algorithm] == "KMP") {
                row[matches] = std::to_string(toNumber(row[matches]) + 1);
            }
        }
        for (std::size_t index = 1; index < data.summary.size(); ++index) {
            auto& row = data.summary[index];
            if (row[cell] == targetCell && row[column(summaryHeader, "algorithm")] == "KMP") {
                row[column(summaryHeader, "match_count")] =
                    std::to_string(toNumber(row[column(summaryHeader, "match_count")]) + 1);
            }
        }
    });
    expectRejected("incorrect summary median", original, [&](CsvBundle& data) {
        data.summary[1][column(summaryHeader, "median_ns")] = "18446744073709551615";
    });
    expectRejected("duplicate diagnostic cell", original, [&](CsvBundle& data) {
        data.diagnostics.back()[column(diagnosticHeader, "cell_id")] =
            data.diagnostics[1][column(diagnosticHeader, "cell_id")];
    });
    expectRejected("input manifest checksum mismatch", original, [&](CsvBundle& data) {
        data.manifest[1][column(manifestHeader, "input_checksum_fnv1a64")] =
            "0000000000000000";
    });
    expectRejected("raw/summary metadata mismatch", original, [&](CsvBundle& data) {
        data.summary[1][column(summaryHeader, "compiler")] = "different compiler";
    });
}

}  // namespace

int main(int argc, char** argv) {
    try {
        if (argc != 2) throw std::invalid_argument("expected benchmark output directory");
        const CsvBundle bundle = readBundle(argv[1]);
        validate(bundle);
        testNegativeCases(bundle);
        const std::string suite = bundle.metadata.at("suite");
        const std::uint64_t cells = toNumber(bundle.metadata.at("cells"));
        std::cout << "[PASS] " << suite << " CSV: cells=" << cells
                  << " raw_rows=" << bundle.raw.size() - 1
                  << " summary_rows=" << bundle.summary.size() - 1
                  << " diagnostic_rows=" << bundle.diagnostics.size() - 1
                  << " manifest_rows=" << bundle.manifest.size() - 1 << '\n';
        std::cout << "[PASS] 8 negative CSV corruption cases rejected\n";
    } catch (const std::exception& error) {
        std::cerr << "[FAIL] " << error.what() << '\n';
        return 1;
    }
    return 0;
}
