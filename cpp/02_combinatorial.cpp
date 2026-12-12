// Lab 1.b: Generating Combinatorial Objects (Permutations, Subsets, k-Combinations) (C++17)
// Author: Ankit Kumar | Roll No. 631 | USN: 01FE25BCS386 | 3rd Semester

#include <algorithm>
#include <cassert>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <vector>

// Iterative lexicographic permutation generator
size_t countLexPermutations(int n, bool storeSample, std::vector<std::vector<int>>& sample) {
    if (n <= 0) return 1;
    std::vector<int> a(n);
    std::iota(a.begin(), a.end(), 1);
    size_t count = 0;
    do {
        if (storeSample) sample.push_back(a);
        ++count;
    } while (std::next_permutation(a.begin(), a.end()));
    return count;
}

// Binary Reflected Gray Code subset enumeration
size_t countGraySubsets(int n) {
    size_t total = 1ULL << n;
    size_t count = 0;
    for (size_t i = 0; i < total; ++i) {
        size_t gray = i ^ (i >> 1);
        (void)gray;
        ++count;
    }
    return count;
}

// Backtracking k-combinations C(n, k)
void combRec(int start, int n, int k, std::vector<int>& cur, size_t& count) {
    if (static_cast<int>(cur.size()) == k) {
        ++count;
        return;
    }
    for (int i = start; i <= n - (k - static_cast<int>(cur.size())) + 1; ++i) {
        cur.push_back(i);
        combRec(i + 1, n, k, cur, count);
        cur.pop_back();
    }
}

size_t countCombinations(int n, int k) {
    if (k < 0 || k > n) return 0;
    std::vector<int> cur;
    size_t count = 0;
    combRec(1, n, k, cur, count);
    return count;
}

int main() {
    // Test 1 (Normal): n = 3 permutations = 6, subsets = 8, C(4,2) = 6
    std::vector<std::vector<int>> perms3;
    assert(countLexPermutations(3, true, perms3) == 6);
    assert(countGraySubsets(3) == 8);
    assert(countCombinations(4, 2) == 6);

    // Test 2 (Boundary): n = 0 empty set has 1 subset and C(5,0) = 1
    assert(countGraySubsets(0) == 1);
    assert(countCombinations(5, 0) == 1);

    // Test 3 (Special): invalid k > n returns 0 combinations
    assert(countCombinations(3, 5) == 0);

    std::cout << "All 3 test cases PASSED.\n";
    std::cout << "Permutations of {1,2,3}: ";
    for (const auto& p : perms3) {
        std::cout << "[" << p[0] << p[1] << p[2] << "] ";
    }
    std::cout << "\n\n";

    std::cout << "N,Permutations_ms,GraySubsets_100x_ms\n";
    for (int n : {7, 8, 9, 10, 11}) {
        std::vector<std::vector<int>> dummy;
        auto t1 = std::chrono::steady_clock::now();
        volatile size_t pc = countLexPermutations(n, false, dummy);
        auto t2 = std::chrono::steady_clock::now();
        volatile size_t sc = 0;
        for (int rep = 0; rep < 100; ++rep) sc += countGraySubsets(n + 6);
        auto t3 = std::chrono::steady_clock::now();
        (void)pc;
        (void)sc;

        double msPerm = std::chrono::duration<double, std::milli>(t2 - t1).count();
        double msSub  = std::chrono::duration<double, std::milli>(t3 - t2).count();
        std::cout << n << "," << std::fixed << std::setprecision(3) << msPerm << "," << msSub << "\n";
    }
    return 0;
}
