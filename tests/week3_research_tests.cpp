#include "research_data.h"

#include <algorithm>
#include <iostream>
#include <stdexcept>

int main() {
    using namespace research;
    using namespace symbol_search;
    try {
        Input empty{};
        empty.text = {1, 2, 3};
        if (!oracle(empty).empty()) throw std::runtime_error("empty pattern oracle");
        empty.pattern = {1, 2, 3, 4};
        if (!oracle(empty).empty()) throw std::runtime_error("long pattern oracle");
        empty.text = {1, 1, 1};
        empty.pattern = {1, 1};
        if (oracle(empty) != Positions{0, 1}) throw std::runtime_error("overlap oracle");
        constexpr int ids[] = {0, 9, 10, 99, 100, 599};
        constexpr int lengths[] = {32, 32, 32, 32, 64, 1024};
        constexpr int alphabets[] = {2, 2, 4, 320, 2, 320};
        for (int i = 0; i < 6; ++i) {
            const auto a = generate(ids[i]);
            const auto b = generate(ids[i]);
            if (a.text != b.text || a.pattern != b.pattern || a.planted != b.planted ||
                a.text.size() != kTextLength || a.pattern.size() != static_cast<std::size_t>(lengths[i]) ||
                a.alphabet != alphabets[i] || a.planted.size() != kPlantCount ||
                *std::max_element(a.text.begin(), a.text.end()) >= a.alphabet) {
                throw std::runtime_error("generator boundary");
            }
            for (std::size_t j = 0; j < a.planted.size(); ++j) {
                const auto start = a.planted[j];
                if (start + a.pattern.size() > a.text.size() ||
                    (j && start < a.planted[j - 1] + a.pattern.size()) ||
                    !std::equal(a.pattern.begin(), a.pattern.end(), a.text.begin() + start)) {
                    throw std::runtime_error("plant position");
                }
            }
        }
        for (int id : {-1, 600}) {
            bool rejected = false;
            try { (void)generate(id); } catch (const std::out_of_range&) { rejected = true; }
            if (!rejected) throw std::runtime_error("invalid id accepted");
        }
        Input collision{};
        collision.text = {5, 0, 10, 0, 5, 4, 4, 4, 4, 4};
        collision.pattern = {4, 4, 4, 4, 4};
        const auto diag = diagnose(collision);
        if (diag.candidates != 2 || diag.falseCollisions != 1 ||
            diag.matches != Positions{5} || diag.matches != rabinKarpSearch(collision.text, collision.pattern)) {
            throw std::runtime_error("collision diagnostics");
        }
        std::cout << "[PASS] generator boundaries, determinism, plants, invalid ids, collision diagnostics\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "[FAIL] " << error.what() << '\n';
        return 1;
    }
}
