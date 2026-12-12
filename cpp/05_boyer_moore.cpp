// Lab 3: Boyer-Moore (Bad-Character) vs. Brute-Force Pattern Matching (C++17)
// Author: Ankit Kumar | Roll No. 631 | USN: 01FE25BCS386 | 3rd Semester

#include <algorithm>
#include <array>
#include <cassert>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

std::vector<int> bruteForceSearch(const std::string& text, const std::string& pat) {
    std::vector<int> matches;
    if (pat.empty() || pat.size() > text.size()) return matches;
    size_t n = text.size(), m = pat.size();
    for (size_t s = 0; s <= n - m; ++s) {
        size_t j = 0;
        while (j < m && text[s + j] == pat[j]) ++j;
        if (j == m) matches.push_back(static_cast<int>(s));
    }
    return matches;
}

std::vector<int> boyerMooreSearch(const std::string& text, const std::string& pat) {
    std::vector<int> matches;
    if (pat.empty() || pat.size() > text.size()) return matches;

    std::array<int, 256> last;
    last.fill(-1);
    for (int i = 0; i < static_cast<int>(pat.size()); ++i) {
        last[static_cast<unsigned char>(pat[i])] = i;
    }

    int n = static_cast<int>(text.size());
    int m = static_cast<int>(pat.size());
    int s = 0;
    while (s <= n - m) {
        int j = m - 1;
        while (j >= 0 && pat[j] == text[s + j]) --j;
        if (j < 0) {
            matches.push_back(s);
            s += (s + m < n) ? m - last[static_cast<unsigned char>(text[s + m])] : 1;
        } else {
            s += std::max(1, j - last[static_cast<unsigned char>(text[s + j])]);
        }
    }
    return matches;
}

int main() {
    // Test 1 (Normal): multiple matches
    assert((boyerMooreSearch("ABAAABCDABAA", "ABAA") == std::vector<int>{0, 8}));
    // Test 2 (Boundary): pattern longer than text
    assert(boyerMooreSearch("SHORT", "LONGER_PATTERN").empty());
    // Test 3 (Special): overlapping matches
    assert((boyerMooreSearch("AAAAAA", "AAA") == std::vector<int>{0, 1, 2, 3}));

    std::cout << "All 3 test cases PASSED.\n";
    auto demo = boyerMooreSearch("DESIGN_AND_ANALYSIS_OF_ALGORITHMS", "ALGO");
    std::cout << "Pattern 'ALGO' found at index: " << demo[0] << "\n\n";

    std::mt19937 rng(123);
    std::string pat = "QUANTUM_SEARCH";
    std::cout << "TextLen,BruteForce_ms,BoyerMoore_ms\n";
    for (int len : {200000, 500000, 1000000, 1500000, 2000000}) {
        std::string txt(len, 'A');
        for (int i = 0; i < len; ++i) txt[i] = static_cast<char>('A' + (rng() % 26));
        txt.replace(len / 2, pat.size(), pat);

        auto t1 = std::chrono::steady_clock::now();
        for (int r = 0; r < 10; ++r) {
            volatile size_t c = bruteForceSearch(txt, pat).size();
            (void)c;
        }
        auto t2 = std::chrono::steady_clock::now();
        for (int r = 0; r < 10; ++r) {
            volatile size_t c = boyerMooreSearch(txt, pat).size();
            (void)c;
        }
        auto t3 = std::chrono::steady_clock::now();

        assert(bruteForceSearch(txt, pat) == boyerMooreSearch(txt, pat));
        double msBF = std::chrono::duration<double, std::milli>(t2 - t1).count() / 10.0;
        double msBM = std::chrono::duration<double, std::milli>(t3 - t2).count() / 10.0;
        std::cout << len << "," << std::fixed << std::setprecision(3) << msBF << "," << msBM << "\n";
    }
    return 0;
}
