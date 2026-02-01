/**
 * Brute Force Maximum Matching
 *
 * NAIVE IMPLEMENTATION (for benchmarking comparison)
 *
 * This is a straightforward O(V! * V^2) implementation that:
 * 1. Generates all possible pairings using recursion
 * 2. Validates each pairing against edge constraints
 * 3. Tracks the maximum valid matching found
 *
 * This serves as a baseline to demonstrate why Edmonds' Blossom
 * algorithm (O(V^3)) is critical for practical graph matching.
 *
 * WARNING: Only usable for N <= 20 vertices due to exponential complexity
 */

#include <algorithm>
#include <climits>
#include <iostream>
#include <vector>

using namespace std;

int n;
vector<vector<bool>> has_edge;
vector<int> match_to;
int best_matching = 0;

// Recursive brute force: try matching vertex u with any unmatched vertex
void brute_force_match(int matched_count, int start_vertex) {
  // Update best if this is a valid state
  best_matching = max(best_matching, matched_count);

  // Find first unmatched vertex from start_vertex
  int u = -1;
  for (int i = start_vertex; i < n; i++) {
    if (match_to[i] == -1) {
      u = i;
      break;
    }
  }

  if (u == -1)
    return; // All vertices processed

  // Option 1: Leave u unmatched
  brute_force_match(matched_count, u + 1);

  // Option 2: Try matching u with each valid unmatched vertex
  for (int v = u + 1; v < n; v++) {
    if (match_to[v] == -1 && has_edge[u][v]) {
      match_to[u] = v;
      match_to[v] = u;
      brute_force_match(matched_count + 1, u + 1);
      match_to[u] = -1;
      match_to[v] = -1;
    }
  }
}

int naive_max_matching(int num_vertices, const vector<pair<int, int>> &edges) {
  n = num_vertices;
  has_edge.assign(n, vector<bool>(n, false));
  match_to.assign(n, -1);
  best_matching = 0;

  for (auto &[u, v] : edges) {
    has_edge[u][v] = true;
    has_edge[v][u] = true;
  }

  brute_force_match(0, 0);
  return best_matching;
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int num_vertices, num_edges;
  cin >> num_vertices >> num_edges;

  vector<pair<int, int>> edges(num_edges);
  for (int i = 0; i < num_edges; i++) {
    cin >> edges[i].first >> edges[i].second;
  }

  cout << "Maximum Matching Size: " << naive_max_matching(num_vertices, edges)
       << "\n";

  return 0;
}
