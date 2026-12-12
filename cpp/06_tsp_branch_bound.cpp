// Lab 4: Traveling Salesperson Problem — Branch & Bound vs. Brute Force (C++17)
// Author: Ankit Kumar | Roll No. 631 | USN: 01FE25BCS386 | 3rd Semester

#include <algorithm>
#include <cassert>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <limits>
#include <numeric>
#include <queue>
#include <random>
#include <vector>

static constexpr int INF = 1e9;

int reduceMatrix(std::vector<std::vector<int>>& m) {
    int n = static_cast<int>(m.size());
    int cost = 0;
    for (int i = 0; i < n; ++i) {
        int rMin = INF;
        for (int j = 0; j < n; ++j) rMin = std::min(rMin, m[i][j]);
        if (rMin < INF && rMin > 0) {
            cost += rMin;
            for (int j = 0; j < n; ++j)
                if (m[i][j] < INF) m[i][j] -= rMin;
        }
    }
    for (int j = 0; j < n; ++j) {
        int cMin = INF;
        for (int i = 0; i < n; ++i) cMin = std::min(cMin, m[i][j]);
        if (cMin < INF && cMin > 0) {
            cost += cMin;
            for (int i = 0; i < n; ++i)
                if (m[i][j] < INF) m[i][j] -= cMin;
        }
    }
    return cost;
}

struct BBNode {
    std::vector<std::vector<int>> mat;
    std::vector<int> path;
    int lb;
    int level;
    bool operator>(const BBNode& o) const { return lb > o.lb; }
};

std::pair<int, std::vector<int>> tspBranchAndBound(const std::vector<std::vector<int>>& dist, size_t& expanded) {
    int n = static_cast<int>(dist.size());
    expanded = 0;
    if (n <= 1) return {0, {0}};

    BBNode root;
    root.mat = dist;
    root.path = {0};
    root.level = 0;
    root.lb = reduceMatrix(root.mat);

    std::priority_queue<BBNode, std::vector<BBNode>, std::greater<BBNode>> pq;
    pq.push(std::move(root));

    int bestCost = INF;
    std::vector<int> bestPath;

    while (!pq.empty()) {
        BBNode cur = pq.top();
        pq.pop();
        if (cur.lb >= bestCost) continue;
        ++expanded;

        int u = cur.path.back();
        if (cur.level == n - 1) {
            if (dist[u][0] < INF) {
                int tourCost = cur.lb; // Remaining reduced edges to 0 are already accounted for via reduction
                int exact = 0;
                for (size_t i = 0; i + 1 < cur.path.size(); ++i)
                    exact += dist[cur.path[i]][cur.path[i + 1]];
                exact += dist[u][0];
                (void)tourCost;
                if (exact < bestCost) {
                    bestCost = exact;
                    bestPath = cur.path;
                    bestPath.push_back(0);
                }
            }
            continue;
        }

        for (int v = 0; v < n; ++v) {
            if (cur.mat[u][v] < INF &&
                std::find(cur.path.begin(), cur.path.end(), v) == cur.path.end()) {
                BBNode child;
                child.mat = cur.mat;
                for (int k = 0; k < n; ++k) {
                    child.mat[u][k] = INF;
                    child.mat[k][v] = INF;
                }
                if (cur.level + 1 < n - 1) child.mat[v][0] = INF;
                int delta = reduceMatrix(child.mat);
                child.lb = cur.lb + cur.mat[u][v] + delta;
                if (child.lb < bestCost) {
                    child.path = cur.path;
                    child.path.push_back(v);
                    child.level = cur.level + 1;
                    pq.push(std::move(child));
                }
            }
        }
    }
    return {bestCost, bestPath};
}

int tspBruteForce(const std::vector<std::vector<int>>& dist) {
    int n = static_cast<int>(dist.size());
    if (n <= 1) return 0;
    std::vector<int> perm(n - 1);
    std::iota(perm.begin(), perm.end(), 1);
    int best = INF;
    do {
        int cur = dist[0][perm[0]];
        for (int i = 0; i + 1 < n - 1; ++i) cur += dist[perm[i]][perm[i + 1]];
        cur += dist[perm.back()][0];
        best = std::min(best, cur);
    } while (std::next_permutation(perm.begin(), perm.end()));
    return best;
}

int main() {
    // Test 1 (Normal): 4-city symmetric TSP (optimal = 80)
    std::vector<std::vector<int>> d4 = {
        {INF, 10, 15, 20},
        {10, INF, 35, 25},
        {15, 35, INF, 30},
        {20, 25, 30, INF}
    };
    size_t exp4 = 0;
    auto res4 = tspBranchAndBound(d4, exp4);
    assert(res4.first == 80 && tspBruteForce(d4) == 80);

    // Test 2 (Boundary): 1-city graph
    size_t exp1 = 0;
    assert(tspBranchAndBound({{INF}}, exp1).first == 0);

    // Test 3 (Special): asymmetric 4-city cost matrix
    std::vector<std::vector<int>> da = {
        {INF, 5, 20, 18},
        {12, INF, 6, 15},
        {9, 14, INF, 4},
        {3, 17, 11, INF}
    };
    size_t expA = 0;
    assert(tspBranchAndBound(da, expA).first == tspBruteForce(da));

    std::cout << "All 3 test cases PASSED.\n";
    std::cout << "4-city optimal tour cost: " << res4.first << " | Path: ";
    for (int c : res4.second) std::cout << c << " ";
    std::cout << "\n\n";

    std::mt19937 rng(2026);
    std::cout << "Cities,BruteForce_ms,BranchAndBound_ms,NodesExpanded\n";
    for (int n : {7, 8, 9, 10, 11}) {
        std::vector<std::vector<int>> g(n, std::vector<int>(n, INF));
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                if (i != j) g[i][j] = 5 + static_cast<int>(rng() % 45);

        auto t1 = std::chrono::steady_clock::now();
        int bfCost = tspBruteForce(g);
        auto t2 = std::chrono::steady_clock::now();
        size_t nodes = 0;
        auto bbRes = tspBranchAndBound(g, nodes);
        auto t3 = std::chrono::steady_clock::now();

        assert(bfCost == bbRes.first);
        double msBF = std::chrono::duration<double, std::milli>(t2 - t1).count();
        double msBB = std::chrono::duration<double, std::milli>(t3 - t2).count();
        std::cout << n << "," << std::fixed << std::setprecision(3) << msBF << "," << msBB << "," << nodes << "\n";
    }
    return 0;
}
