#include "week2_benchmark.h"

#include <algorithm>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

using Fields = std::vector<std::string>;

std::vector<Fields> readCsv(const std::string& path) {
    std::ifstream input(path, std::ios::binary);
    if (!input) throw std::runtime_error("cannot read " + path);
    std::vector<Fields> rows;
    std::string line;
    while (std::getline(input, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        rows.push_back(week2_benchmark::parseCsvRecord(line));
    }
    return rows;
}

std::uint64_t toNumber(const std::string& value) {
    std::size_t consumed = 0;
    const std::uint64_t parsed = std::stoull(value, &consumed);
    if (consumed != value.size()) throw std::runtime_error("invalid CSV number");
    return parsed;
}

struct Group {
    std::vector<std::uint64_t> times;
    std::set<std::uint64_t> runIndices;
    std::string matchCount;
};

void run(const std::string& directory) {
    const std::string prefix = directory + "/";
    const auto raw = readCsv(prefix + "raw.csv");
    const auto summary = readCsv(prefix + "summary.csv");
    const auto diagnostics = readCsv(prefix + "rabin_karp_diagnostics.csv");

    const auto& rawColumns = week2_benchmark::rawCsvColumns();
    const auto& summaryColumns = week2_benchmark::summaryCsvColumns();
    const auto& diagnosticColumns = week2_benchmark::diagnosticCsvColumns();
    if (raw.empty() || summary.empty() || diagnostics.empty()) {
        throw std::runtime_error("one or more CSV files are empty");
    }
    if (raw.front() != rawColumns || summary.front() != summaryColumns ||
        diagnostics.front() != diagnosticColumns) {
        throw std::runtime_error("CSV header does not match declared schema");
    }
    if (raw.size() != 1 + 5 * 3 * 9 || summary.size() != 1 + 5 * 3 ||
        diagnostics.size() != 1 + 5) {
        throw std::runtime_error("CSV row counts are inconsistent with five smoke cells");
    }

    std::map<std::string, Group> groups;
    std::set<std::string> cells;
    std::map<std::string, std::string> cellMatchCounts;
    for (std::size_t index = 1; index < raw.size(); ++index) {
        const Fields& row = raw[index];
        if (row.size() != rawColumns.size()) {
            throw std::runtime_error("raw CSV data row has wrong field count");
        }
        const std::string cell = row[1];
        const std::string algorithm = row[4];
        const std::string key = cell + "/" + algorithm;
        Group& group = groups[key];
        group.times.push_back(toNumber(row[12]));
        group.runIndices.insert(toNumber(row[11]));
        if (group.matchCount.empty()) group.matchCount = row[13];
        if (group.matchCount != row[13]) {
            throw std::runtime_error("match count differs between raw runs");
        }
        cells.insert(cell);
        cellMatchCounts[cell] = row[13];
        if (toNumber(row[11]) < 1 || toNumber(row[11]) > 9) {
            throw std::runtime_error("raw run index is outside 1..9");
        }
    }
    const std::set<std::string> expectedCellIds = {"0", "48", "60", "72", "88"};
    if (cells != expectedCellIds || groups.size() != 15) {
        throw std::runtime_error("raw CSV does not cover five cells and three algorithms");
    }

    std::set<std::string> summaryKeys;
    for (std::size_t index = 1; index < summary.size(); ++index) {
        const Fields& row = summary[index];
        if (row.size() != summaryColumns.size()) {
            throw std::runtime_error("summary CSV data row has wrong field count");
        }
        const std::string key = row[1] + "/" + row[4];
        const auto found = groups.find(key);
        if (found == groups.end() || found->second.times.size() != 9 ||
            found->second.runIndices.size() != 9) {
            throw std::runtime_error("summary row has no nine-run raw group");
        }
        std::vector<std::uint64_t> ordered = found->second.times;
        std::sort(ordered.begin(), ordered.end());
        if (toNumber(row[11]) != 9 ||
            toNumber(row[12]) != ordered[4] ||
            row[13] != found->second.matchCount) {
            throw std::runtime_error("summary median/count differs from raw CSV");
        }
        summaryKeys.insert(key);
    }
    if (summaryKeys.size() != 15) {
        throw std::runtime_error("summary CSV has missing or duplicate cell/algorithm rows");
    }

    std::set<std::string> diagnosticCells;
    for (std::size_t index = 1; index < diagnostics.size(); ++index) {
        const Fields& row = diagnostics[index];
        if (row.size() != diagnosticColumns.size()) {
            throw std::runtime_error("diagnostic CSV data row has wrong field count");
        }
        const std::uint64_t candidates = toNumber(row[3]);
        const std::uint64_t collisions = toNumber(row[4]);
        const std::uint64_t matches = toNumber(row[6]);
        if (candidates != collisions + matches) {
            throw std::runtime_error("candidate count != true matches + false collisions");
        }
        const auto rawMatchCount = cellMatchCounts.find(row[1]);
        if (rawMatchCount == cellMatchCounts.end() ||
            toNumber(rawMatchCount->second) != matches) {
            throw std::runtime_error("diagnostic match count differs from timing rows");
        }
        diagnosticCells.insert(row[1]);
    }
    if (diagnosticCells.size() != 5) {
        throw std::runtime_error("diagnostic CSV does not cover five cells");
    }

    std::cout << "[PASS] Smoke CSV consistency: cells=5 raw_rows=135 summary_rows=15"
              << " diagnostic_rows=5 medians match raw run 5-of-9\n";
}

}  // namespace

int main(int argc, char** argv) {
    try {
        if (argc != 2) throw std::invalid_argument("expected smoke output directory");
        run(argv[1]);
    } catch (const std::exception& error) {
        std::cerr << "[FAIL] " << error.what() << '\n';
        return 1;
    }
    return 0;
}
