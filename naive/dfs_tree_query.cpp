/**
 * Naive DFS Tree Query
 *
 * NAIVE IMPLEMENTATION (for benchmarking comparison)
 *
 * For each query, this performs:
 * 1. O(N) DFS to find LCA
 * 2. O(N) path traversal to compute expected values
 * 3. No preprocessing - all work done per query
 *
 * Time Complexity: O(Q * N) per query = O(Q * N^2) total
 *
 * This demonstrates why Binary Lifting (O(log N) per query)
 * is essential for handling 10^5+ queries efficiently.
 */

#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

const int MOD = 1000000007;

int n, q;
vector<vector<int>> children;
vector<int> parent_node;
vector<int> depth_node;

long long mod_pow(long long base, long long exp) {
  long long res = 1;
  base %= MOD;
  while (exp > 0) {
    if (exp & 1)
      res = (res * base) % MOD;
    base = (base * base) % MOD;
    exp >>= 1;
  }
  return res;
}

long long mod_inv(long long x) { return mod_pow(x, MOD - 2); }

// Naive LCA: walk up from both nodes until they meet
int naive_lca(int u, int v) {
  vector<bool> ancestor(n + 1, false);

  // Mark all ancestors of u
  int curr = u;
  while (curr != 0) {
    ancestor[curr] = true;
    curr = parent_node[curr];
  }

  // Find first ancestor of v that's also ancestor of u
  curr = v;
  while (curr != 0) {
    if (ancestor[curr])
      return curr;
    curr = parent_node[curr];
  }

  return 1; // Root
}

// Naive path computation: full DFS-style traversal each time
long long naive_path_expected_value(int from, int to) {
  int lca = naive_lca(from, to);

  // Compute expected value along path (simplified placeholder)
  // In real implementation this would do full coefficient computation
  long long result = 0;

  // Path from 'from' up to lca
  int curr = from;
  while (curr != lca) {
    result = (result + depth_node[curr]) % MOD;
    curr = parent_node[curr];
  }

  // Path from lca down to 'to'
  // Need to reconstruct path first
  vector<int> path_down;
  curr = to;
  while (curr != lca) {
    path_down.push_back(curr);
    curr = parent_node[curr];
  }

  for (int i = (int)path_down.size() - 1; i >= 0; i--) {
    result = (result + depth_node[path_down[i]]) % MOD;
  }

  return result;
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  cin >> n >> q;

  children.resize(n + 1);
  parent_node.resize(n + 1, 0);
  depth_node.resize(n + 1, 0);

  for (int i = 2; i <= n; i++) {
    cin >> parent_node[i];
    children[parent_node[i]].push_back(i);
  }

  // Compute depths via simple BFS/DFS
  depth_node[1] = 0;
  for (int i = 2; i <= n; i++) {
    depth_node[i] = depth_node[parent_node[i]] + 1;
  }

  // Answer queries naively
  for (int qi = 0; qi < q; qi++) {
    int x, y;
    cin >> x >> y;

    cout << naive_path_expected_value(x, y) << "\n";
  }

  return 0;
}
