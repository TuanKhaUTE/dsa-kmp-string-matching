#include "optimization_cases.h"
#include "student_kmp.h"
#include "student_kmp_diagnostics.h"

#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {
using namespace symbol_search;
using Search = Positions (*)(const Sequence&, const Sequence&);
constexpr Search before = kmpSearch;
volatile std::size_t sink = 0;

void require(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

struct Counters {
    std::size_t comparisons = 0;
    std::size_t fallbacks = 0;
};

// Untimed diagnostic mirror of the Before search loop. LPS comparisons are
// excluded. Check its returned positions against the actual kernel.
Positions beforeDiagnostic(const Sequence& text, const Sequence& pattern, Counters& counters) {
    Positions matches;
    if (pattern.empty() || pattern.size() > text.size()) return matches;
    const auto lps = buildLPS(pattern);
    std::size_t matched = 0;
    for (std::size_t index = 0; index < text.size(); ++index) {
        while (matched > 0) {
            ++counters.comparisons;
            if (text[index] == pattern[matched]) break;
            matched = lps[matched - 1];
            ++counters.fallbacks;
        }
        ++counters.comparisons;
        if (text[index] == pattern[matched]) ++matched;
        if (matched == pattern.size()) {
            matches.push_back(index + 1 - matched);
            matched = lps[matched - 1];
        }
    }
    return matches;
}

#ifdef STUDENT_KMP_READY
constexpr Search after = student_kmp::search;

void runCase(int id, std::ostream& manifest, std::ostream& raw, std::ostream& diagnostics) {
    const auto input = optimization::generate(id);
    const auto expected = optimization::oracle(input);
    require(before(input.text, input.pattern) == expected, "Before disagrees with oracle");
    require(after(input.text, input.pattern) == expected, "After disagrees with oracle");
    Counters counters;
    require(beforeDiagnostic(input.text, input.pattern, counters) == expected,
            "diagnostic disagrees with Before");
    student_kmp::SearchCounters afterCounters;
    require(student_kmp::searchWithDiagnostics(input.text, input.pattern, afterCounters) == expected,
            "diagnostic disagrees with After");
    require(afterCounters.comparisons <= counters.comparisons &&
            afterCounters.fallbacks == counters.fallbacks, "comparison accounting mismatch");
    const auto checksum = research::positionChecksum(expected);
    manifest << id << ',' << input.family << ',' << input.text.size() << ','
             << input.pattern.size() << ',' << input.alphabet << ',' << input.seed << ','
             << research::symbolChecksum(input.text) << ',' << research::symbolChecksum(input.pattern)
             << ',' << expected.size() << ',' << checksum << '\n';
    diagnostics << id << ',' << counters.comparisons << ',' << counters.fallbacks << ','
                << afterCounters.comparisons << ',' << afterCounters.fallbacks << '\n';
    const Search searches[] = {before, after};
    const char* names[] = {"before", "after"};
    // Batch very small inputs to avoid zero-duration clock samples.
    const std::size_t batch = input.text.size() < 32 ? 1000 : 1;
    for (int round = -1; round < 9; ++round) {
        const int first = (id + round + 1) % 2;
        for (int step = 0; step < 2; ++step) {
            const int version = (first + step) % 2;
            Positions result;
            const auto start = std::chrono::steady_clock::now();
            for (std::size_t repeat = 0; repeat < batch; ++repeat) {
                result = searches[version](input.text, input.pattern);
                if (batch > 1) sink = sink ^ result.size();
            }
            const auto end = std::chrono::steady_clock::now();
            require(result == expected, "timed output disagrees with oracle");
            sink = sink ^ result.size();
            if (round >= 0) {
                const auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();
                require(elapsed > 0, "nonpositive elapsed time");
                raw << id << ',' << names[version] << ',' << round << ',' << elapsed << ','
                    << batch << ',' << expected.size() << ',' << checksum << '\n';
            }
        }
    }
}
#endif

void selfTest() {
    for (int id : {0, 99, 100, 599, 600, 601, 602, 603, 604, 605, 606, 607,
                   608, 609, 610, 611, 612, 613, 614, 615, 616, 617, 618, 619, 620, 621}) {
        const auto input = optimization::generate(id);
        const auto expected = optimization::oracle(input);
        Counters counters;
        require(before(input.text, input.pattern) == expected, "Before self-test");
        require(beforeDiagnostic(input.text, input.pattern, counters) == expected, "diagnostic self-test");
#ifdef STUDENT_KMP_READY
        require(after(input.text, input.pattern) == expected, "After self-test");
        student_kmp::SearchCounters afterCounters;
        require(student_kmp::searchWithDiagnostics(input.text, input.pattern, afterCounters) == expected,
                "After diagnostic self-test");
        require(afterCounters.comparisons <= counters.comparisons &&
                afterCounters.fallbacks == counters.fallbacks, "counter self-test");
#endif
    }
    std::cout << "PASS representative inputs and Before diagnostics";
#ifdef STUDENT_KMP_READY
    std::cout << "; After checked";
#else
    std::cout << "; After unavailable";
#endif
    std::cout << '\n';
}
}  // namespace

int main(int argc, char** argv) {
    try {
        if (argc == 2 && std::string(argv[1]) == "--self-test") {
            selfTest();
            return 0;
        }
#ifdef STUDENT_KMP_READY
        require(argc == 3 && std::string(argv[1]) == "--run", "usage: --run NEW_DIRECTORY");
        const std::filesystem::path directory(argv[2]);
        require(!std::filesystem::exists(directory), "output directory exists");
        std::filesystem::create_directories(directory);
        std::ofstream manifest(directory / "manifest.csv"), raw(directory / "raw.csv"),
                      diagnostics(directory / "diagnostics.csv");
        require(manifest.good() && raw.good() && diagnostics.good(), "open output");
        manifest << "case_id,family,text_length,pattern_length,alphabet,seed,text_checksum,pattern_checksum,match_count,match_checksum\n";
        raw << "case_id,version,run_index,elapsed_ns,batch,match_count,match_checksum\n";
        diagnostics << "case_id,before_search_comparisons,before_failure_transitions,after_search_comparisons,after_failure_transitions\n";
        for (int id = 0; id < optimization::kCaseCount; ++id) runCase(id, manifest, raw, diagnostics);
        manifest.flush(); raw.flush(); diagnostics.flush();
        require(manifest.good() && raw.good() && diagnostics.good(), "write output");
        std::cout << "Completed 622 paired cases\n";
        return 0;
#else
        std::cerr << "After kernel not linked. Build with STUDENT_KMP_READY after implementing it.\n";
        return 2;
#endif
    } catch (const std::exception& error) {
        std::cerr << "Optimization harness failed: " << error.what() << '\n';
        return 1;
    }
}
