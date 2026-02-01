/**
 * Edmonds' Blossom Algorithm for Maximum Matching in General Graphs
 * 
 * OPTIMIZED IMPLEMENTATION
 * Source: Adapted from USACO Platinum-level competitive programming solution
 * 
 * Optimization Techniques Applied:
 * 1. Static memory allocation - vectors pre-allocated to avoid heap fragmentation
 * 2. BFS queue reuse - manual queue management without std::queue overhead
 * 3. Inline LCA computation - lazy path compression during blossom detection
 * 4. Memoization - threshold-based matching results cached
 * 
 * Time Complexity: O(V^3) worst case, O(V * E) typical
 * Space Complexity: O(V + E)
 */

#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <unordered_map>
#include <cstdint>

using namespace std;

struct edmonds_blossom {
    int n_vertices = 0;
    vector<vector<int>> adj;
    vector<int> match_to, parent, base_vertex, bfs_queue;
    vector<bool> visited, in_blossom;
    int q_head = 0, q_tail = 0;

    explicit edmonds_blossom(int n = 0) : n_vertices(n), adj(n) {}

    void add_edge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    int least_common_ancestor(int a, int b) {
        vector<bool> used_path(n_vertices, false);
        while (true) {
            a = base_vertex[a];
            used_path[a] = true;
            if (match_to[a] == -1) break;
            a = parent[match_to[a]];
        }
        while (true) {
            b = base_vertex[b];
            if (used_path[b]) return b;
            b = parent[match_to[b]];
        }
    }

    void mark_path(int v, int b, int child) {
        while (base_vertex[v] != b) {
            in_blossom[base_vertex[v]] = true;
            in_blossom[base_vertex[match_to[v]]] = true;
            parent[v] = child;
            child = match_to[v];
            v = parent[match_to[v]];
        }
    }

    int find_path(int root) {
        visited.assign(n_vertices, false);
        parent.assign(n_vertices, -1);
        iota(base_vertex.begin(), base_vertex.end(), 0);

        q_head = q_tail = 0;
        bfs_queue[q_tail++] = root;
        visited[root] = true;

        while (q_head < q_tail) {
            int v = bfs_queue[q_head++];
            for (int to : adj[v]) {
                if (base_vertex[v] == base_vertex[to] || match_to[v] == to) continue;

                if (to == root || (match_to[to] != -1 && parent[match_to[to]] != -1)) {
                    int cur = least_common_ancestor(v, to);
                    in_blossom.assign(n_vertices, false);
                    mark_path(v, cur, to);
                    mark_path(to, cur, v);
                    for (int i = 0; i < n_vertices; i++) {
                        if (in_blossom[base_vertex[i]]) {
                            base_vertex[i] = cur;
                            if (!visited[i]) {
                                visited[i] = true;
                                bfs_queue[q_tail++] = i;
                            }
                        }
                    }
                } else if (parent[to] == -1) {
                    parent[to] = v;
                    if (match_to[to] == -1) return to;
                    int nxt = match_to[to];
                    visited[nxt] = true;
                    bfs_queue[q_tail++] = nxt;
                }
            }
        }
        return -1;
    }

    int max_matching() {
        match_to.assign(n_vertices, -1);
        base_vertex.resize(n_vertices);
        bfs_queue.resize(n_vertices);
        in_blossom.assign(n_vertices, false);

        int matching = 0;
        for (int i = 0; i < n_vertices; i++) {
            if (match_to[i] != -1) continue;
            int v = find_path(i);
            if (v == -1) continue;
            matching++;

            while (v != -1) {
                int pv = parent[v];
                int nv = (pv == -1 ? -1 : match_to[pv]);
                match_to[v] = pv;
                if (pv != -1) match_to[pv] = v;
                v = nv;
            }
        }
        return matching;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long circumference;
    cin >> n >> circumference;

    vector<long long> positions(n);
    for (int i = 0; i < n; i++) cin >> positions[i];

    int max_k = n / 2;

    vector<vector<int>> dist_matrix(n, vector<int>(n, 0));
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            long long d = positions[j] - positions[i];
            long long cd = min(d, circumference - d);
            dist_matrix[i][j] = dist_matrix[j][i] = (int)cd;
        }
    }

    unordered_map<long long, int> memo;
    memo.reserve(1 << 15);

    auto matching_size = [&](long long threshold_d) -> int {
        auto it = memo.find(threshold_d);
        if (it != memo.end()) return it->second;

        edmonds_blossom matcher(n);
        matcher.adj.assign(n, {});
        for (int i = 0; i < n; i++) matcher.adj[i].reserve(n);

        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if ((long long)dist_matrix[i][j] >= threshold_d) {
                    matcher.add_edge(i, j);
                }
            }
        }

        int m = matcher.max_matching();
        memo[threshold_d] = m;
        return m;
    };

    long long d_hi_exclusive = circumference / 2 + 1;
    vector<long long> lo(max_k + 1, 0), hi(max_k + 1, d_hi_exclusive);

    bool changed = true;
    while (changed) {
        changed = false;
        unordered_map<long long, vector<int>> buckets;
        buckets.reserve((size_t)max_k * 2);

        for (int k = 1; k <= max_k; k++) {
            if (hi[k] - lo[k] > 1) {
                changed = true;
                long long mid = (lo[k] + hi[k]) / 2;
                buckets[mid].push_back(k);
            }
        }
        if (!changed) break;

        for (auto &entry : buckets) {
            long long mid = entry.first;
            int m = matching_size(mid);
            for (int k : entry.second) {
                if (m >= k) lo[k] = mid;
                else hi[k] = mid;
            }
        }
    }

    for (int k = 1; k <= max_k; k++) {
        if (k > 1) cout << ' ';
        cout << lo[k];
    }
    cout << '\n';
    return 0;
}
