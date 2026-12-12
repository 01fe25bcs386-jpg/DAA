// Lab 1.c: Topological Sorting — DFS-Based vs. Kahn's BFS Algorithm (C++17)
// Author: Ankit Kumar | Roll No. 631 | USN: 01FE25BCS386 | 3rd Semester

#include <algorithm>
#include <cassert>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <queue>
#include <random>
#include <vector>

bool dfsVisit(int u, const std::vector<std::vector<int>>& adj,
              std::vector<int>& state, std::vector<int>& order) {
    state[u] = 1; // Visiting
    for (int v : adj[u]) {
        if (state[v] == 1) return false; // Back-edge => cycle
        if (state[v] == 0 && !dfsVisit(v, adj, state, order)) return false;
    }
    state[u] = 2; // Finished
    order.push_back(u);
    return true;
}

bool topoSortDFS(int V, const std::vector<std::vector<int>>& adj, std::vector<int>& out) {
    out.clear();
    std::vector<int> state(V, 0);
    for (int i = 0; i < V; ++i) {
        if (state[i] == 0 && !dfsVisit(i, adj, state, out)) return false;
    }
    std::reverse(out.begin(), out.end());
    return true;
}

bool topoSortKahn(int V, const std::vector<std::vector<int>>& adj, std::vector<int>& out) {
    out.clear();
    std::vector<int> indeg(V, 0);
    for (int u = 0; u < V; ++u)
        for (int v : adj[u]) ++indeg[v];

    std::queue<int> q;
    for (int i = 0; i < V; ++i)
        if (indeg[i] == 0) q.push(i);

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        out.push_back(u);
        for (int v : adj[u]) {
            if (--indeg[v] == 0) q.push(v);
        }
    }
    return static_cast<int>(out.size()) == V;
}

bool isValidTopoOrder(int V, const std::vector<std::vector<int>>& adj, const std::vector<int>& order) {
    if (static_cast<int>(order.size()) != V) return false;
    std::vector<int> pos(V);
    for (int i = 0; i < V; ++i) pos[order[i]] = i;
    for (int u = 0; u < V; ++u)
        for (int v : adj[u])
            if (pos[u] >= pos[v]) return false;
    return true;
}

int main() {
    // Test 1 (Normal): 6-vertex DAG
    std::vector<std::vector<int>> g1(6);
    g1[5] = {2, 0}; g1[4] = {0, 1}; g1[2] = {3}; g1[3] = {1};
    std::vector<int> d1, k1;
    assert(topoSortDFS(6, g1, d1) && isValidTopoOrder(6, g1, d1));
    assert(topoSortKahn(6, g1, k1) && isValidTopoOrder(6, g1, k1));

    // Test 2 (Boundary): Single isolated vertex
    std::vector<std::vector<int>> g2(1);
    std::vector<int> d2, k2;
    assert(topoSortDFS(1, g2, d2) && d2 == std::vector<int>{0});
    assert(topoSortKahn(1, g2, k2) && k2 == std::vector<int>{0});

    // Test 3 (Special): Graph with a directed cycle
    std::vector<std::vector<int>> g3 = {{1}, {2}, {0}};
    std::vector<int> d3, k3;
    assert(!topoSortDFS(3, g3, d3));
    assert(!topoSortKahn(3, g3, k3));

    std::cout << "All 3 test cases PASSED.\n";
    std::cout << "Sample DFS order for 6-vertex DAG: ";
    for (int x : d1) std::cout << x << " ";
    std::cout << "\n\n";

    std::mt19937 rng(7);
    std::cout << "Vertices,DFS_ms,Kahn_ms\n";
    for (int V : {20000, 50000, 100000, 150000, 200000}) {
        std::vector<std::vector<int>> adj(V);
        for (int u = 0; u < V - 1; ++u) {
            for (int e = 0; e < 4; ++e) {
                int v = u + 1 + static_cast<int>(rng() % std::min(50, V - 1 - u));
                adj[u].push_back(v);
            }
        }
        std::vector<int> oD, oK;
        auto t1 = std::chrono::steady_clock::now();
        for (int r = 0; r < 5; ++r) assert(topoSortDFS(V, adj, oD));
        auto t2 = std::chrono::steady_clock::now();
        for (int r = 0; r < 5; ++r) assert(topoSortKahn(V, adj, oK));
        auto t3 = std::chrono::steady_clock::now();

        double msD = std::chrono::duration<double, std::milli>(t2 - t1).count() / 5.0;
        double msK = std::chrono::duration<double, std::milli>(t3 - t2).count() / 5.0;
        std::cout << V << "," << std::fixed << std::setprecision(3) << msD << "," << msK << "\n";
    }
    return 0;
}
