#include "research_data.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {
using namespace research;
using namespace symbol_search;
using Search = Positions (*)(const Sequence&, const Sequence&);
constexpr std::array<Search, 3> searches{kmpSearch, naiveSearch, rabinKarpSearch};
constexpr std::array<const char*, 3> names{"kmp", "naive", "rabin_karp"};
volatile std::uint64_t sink = 0;

void require(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

void writeManifest(std::ostream& out, const Input& input, const Positions& matches) {
    out << input.id << ',' << kTextLength << ',' << input.patternLength << ','
        << input.alphabet << ',' << input.replicate << ',' << input.seed << ','
        << symbolChecksum(input.text) << ',' << symbolChecksum(input.pattern) << ','
        << matches.size() << ',' << positionChecksum(matches) << ',';
    for (std::size_t i = 0; i < input.planted.size(); ++i) {
        if (i) out << ';';
        out << input.planted[i];
    }
    out << '\n';
}

void runCase(int id, std::ostream& manifest, std::ostream* raw, std::ostream* diagnostics) {
    const Input input = generate(id);
    require(input.text.size() == kTextLength, "text length");
    require(input.planted.size() == kPlantCount, "plant count");
    for (std::size_t start : input.planted) {
        require(start + input.pattern.size() <= input.text.size() &&
                std::equal(input.pattern.begin(), input.pattern.end(), input.text.begin() + start),
                "invalid planted match");
    }
    const Positions expected = oracle(input);
    require(expected.size() >= kPlantCount, "missing planted matches");
    writeManifest(manifest, input, expected);
    if (!raw) return;

    const Diagnostics diag = diagnose(input);
    require(diag.matches == expected, "diagnostics disagree with oracle");
    *diagnostics << id << ',' << diag.candidates << ',' << diag.falseCollisions << ','
                 << diag.comparisons << ',' << expected.size() << '\n';

    // Validate all three implementations before recording any timings.
    for (Search search : searches) {
        require(search(input.text, input.pattern) == expected, "search disagrees with oracle");
    }
    // One warm-up per algorithm, followed by nine measured rounds.
    for (int round = -1; round < 9; ++round) {
        const int first = (id + round + 1) % 3;
        for (int step = 0; step < 3; ++step) {
            const int algorithm = (first + step) % 3;
            const auto start = std::chrono::steady_clock::now();
            Positions result = searches[algorithm](input.text, input.pattern);
            const auto stop = std::chrono::steady_clock::now();
            require(result == expected, "timed result disagrees with oracle");
            sink = sink ^ positionChecksum(result);
            if (round >= 0) {
                const auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(stop - start).count();
                require(ns > 0, "nonpositive timing");
                *raw << id << ',' << names[algorithm] << ',' << round << ',' << ns << ','
                     << result.size() << ',' << positionChecksum(result) << '\n';
            }
        }
    }
}
}  // namespace

int main(int argc, char** argv) {
    try {
        if (argc < 2 || argc > 4) {
            std::cerr << "Usage: research-runner NEW_DIRECTORY [case_count] [manifest-only]\n";
            return 2;
        }
        const std::filesystem::path directory(argv[1]);
        const int count = argc >= 3 ? std::stoi(argv[2]) : kCaseCount;
        const bool manifestOnly = argc == 4 && std::string(argv[3]) == "manifest-only";
        require(count > 0 && count <= kCaseCount, "invalid case count");
        require(argc < 4 || manifestOnly, "invalid mode");
        require(!std::filesystem::exists(directory), "output directory already exists");
        std::filesystem::create_directories(directory);
        std::ofstream manifest(directory / "manifest.csv");
        std::ofstream raw, diagnostics;
        if (!manifestOnly) {
            raw.open(directory / "raw.csv");
            diagnostics.open(directory / "diagnostics.csv");
            raw << "case_id,algorithm,run_index,elapsed_ns,match_count,match_checksum\n";
            diagnostics << "case_id,hash_candidates,false_collisions,verification_comparisons,match_count\n";
        }
        require(manifest.good() && (manifestOnly || (raw.good() && diagnostics.good())), "open output");
        manifest << "case_id,text_length,pattern_length,alphabet,replicate,seed,text_checksum,"
                    "pattern_checksum,match_count,match_checksum,planted_offsets\n";
        for (int id = 0; id < count; ++id) {
            runCase(id, manifest, manifestOnly ? nullptr : &raw,
                    manifestOnly ? nullptr : &diagnostics);
            if ((id + 1) % 25 == 0) {
                manifest.flush();
                if (!manifestOnly) { raw.flush(); diagnostics.flush(); }
                std::cout << "Completed " << id + 1 << "/" << count << std::endl;
            }
        }
        manifest.flush();
        if (!manifestOnly) { raw.flush(); diagnostics.flush(); }
        require(manifest.good() && (manifestOnly || (raw.good() && diagnostics.good())), "write output");
        std::cout << "Research cases completed=" << count << " sink=" << sink << '\n';
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Research runner failed: " << error.what() << '\n';
        return 1;
    }
}
