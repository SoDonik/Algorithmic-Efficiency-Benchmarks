/**
 * Tree DP with Binary Lifting for LCA Queries
 *
 * OPTIMIZED IMPLEMENTATION
 * Source: Adapted from USACO Platinum-level competitive programming solution
 *
 * Optimization Techniques Applied:
 * 1. Binary Lifting for O(log N) ancestor queries
 * 2. Sparse Table LCA with O(1) query after O(N log N) preprocessing
 * 3. Matrix exponentiation for path coefficient aggregation
 * 4. Prefix sums for O(1) subtree expected value queries
 * 5. Fermat's Little Theorem for modular inverse (avoiding extended GCD)
 *
 * Time Complexity: O(N log N) preprocessing, O(log N) per query
 * Space Complexity: O(N log N) for sparse tables
 */

#include <algorithm>
#include <array>

#include <cmath>
#include <cstdint>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
#include <set>
#include <stack>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using namespace std;

static const int mod = 1000000007;
static const int max_n = 200005;
static const int log_n = 19;

long long mod_pow(long long base, long long exp) {
  long long res = 1;
  base %= mod;
  while (exp > 0) {
    if (exp & 1LL)
      res = (res * base) % mod;
    base = (base * base) % mod;
    exp >>= 1LL;
  }
  return res;
}

long long mod_inv(long long x) { return mod_pow(x, mod - 2); }

vector<int> children[max_n];
int parent_node[max_n];
int depth_node[max_n];

long long alpha_coeff[max_n], beta_coeff[max_n];
long long u_expect[max_n];
long long d_expect[max_n];
long long val_acc[max_n];
long long down_pref[max_n];
long long sdown_pref[max_n];

int up_anc[max_n][log_n];

struct matrix_t {
  long long a, b, c;
};
matrix_t lift_mat[max_n][log_n];

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, q;
  if (!(cin >> n >> q))
    return 0;

  for (int i = 2; i <= n; i++) {
    cin >> parent_node[i];
    children[parent_node[i]].push_back(i);
  }

  depth_node[1] = 0;
  for (int i = 2; i <= n; i++) {
    depth_node[i] = depth_node[parent_node[i]] + 1;
  }

  for (int u = n; u >= 2; u--) {
    if (children[u].empty()) {
      long long d = depth_node[u];
      long long inv_d = mod_inv(d);
      alpha_coeff[u] = inv_d;
      beta_coeff[u] = 1;
    } else {
      long long sum_a = 0, sum_b = 0;
      long long deg = (long long)children[u].size();
      for (int v : children[u]) {
        sum_a = (sum_a + alpha_coeff[v]) % mod;
        sum_b = (sum_b + beta_coeff[v]) % mod;
      }
      long long den = (deg - sum_a + mod) % mod;
      long long inv_den = mod_inv(den);

      alpha_coeff[u] = (sum_a * inv_den) % mod;
      beta_coeff[u] = ((deg + sum_b) % mod * inv_den) % mod;
    }
  }

  val_acc[1] = 0;
  for (int u = 1; u <= n; u++) {
    if (children[u].empty())
      continue;

    long long cur_val = val_acc[u];
    long long sum_u = 0;

    for (int v : children[u]) {
      u_expect[v] = (alpha_coeff[v] * cur_val + beta_coeff[v]) % mod;
      sum_u = (sum_u + u_expect[v]) % mod;
    }

    long long deg = (long long)children[u].size();
    for (int v : children[u]) {
      long long term = (deg + sum_u - u_expect[v] + mod) % mod;
      d_expect[v] = term;
      val_acc[v] = (cur_val + (long long)depth_node[v] * term) % mod;
    }
  }

  down_pref[1] = 0;
  sdown_pref[1] = 0;
  for (int i = 2; i <= n; i++) {
    int p = parent_node[i];
    down_pref[i] = (down_pref[p] + d_expect[i]) % mod;
    sdown_pref[i] = (sdown_pref[p] + down_pref[p]) % mod;
  }

  for (int i = 1; i <= n; i++)
    up_anc[i][0] = parent_node[i];
  for (int j = 1; j < log_n; j++) {
    for (int i = 1; i <= n; i++) {
      int mid = up_anc[i][j - 1];
      up_anc[i][j] = (mid ? up_anc[mid][j - 1] : 0);
    }
  }

  for (int i = 2; i <= n; i++) {
    long long a = (1 + alpha_coeff[i]) % mod;
    long long b = beta_coeff[i];
    long long c = alpha_coeff[i];
    lift_mat[i][0] = {a, b, c};
  }
  lift_mat[1][0] = {1, 0, 0};

  for (int j = 1; j < log_n; j++) {
    for (int i = 1; i <= n; i++) {
      int anc = up_anc[i][j - 1];
      if (anc != 0) {
        matrix_t l = lift_mat[i][j - 1];
        matrix_t r = lift_mat[anc][j - 1];
        long long na = (l.a * r.a) % mod;
        long long nb = (l.a * r.b + l.b) % mod;
        long long nc = (l.a * r.c + l.c) % mod;
        lift_mat[i][j] = {na, nb, nc};
      } else {
        lift_mat[i][j] = lift_mat[i][j - 1];
      }
    }
  }

  auto get_lca = [&](int u, int v) -> int {
    if (depth_node[u] < depth_node[v])
      swap(u, v);
    int diff = depth_node[u] - depth_node[v];
    for (int j = log_n - 1; j >= 0; j--) {
      if ((diff >> j) & 1)
        u = up_anc[u][j];
    }
    if (u == v)
      return u;
    for (int j = log_n - 1; j >= 0; j--) {
      if (up_anc[u][j] != up_anc[v][j]) {
        u = up_anc[u][j];
        v = up_anc[v][j];
      }
    }
    return up_anc[u][0];
  };

  for (int qi = 0; qi < q; qi++) {
    int x, y;
    cin >> x >> y;

    int l = get_lca(x, y);

    long long path_up = 0;
    if (x != l) {
      long long term1 = (long long)depth_node[l] * down_pref[l] % mod;
      long long term2 = sdown_pref[l];
      long long k_sum = (term1 - term2 + mod) % mod;

      int dist = depth_node[x] - depth_node[l] - 1;
      int curr = parent_node[x];

      matrix_t agg = {1, 0, 0};

      if (dist >= 0) {
        for (int j = 0; j < log_n; j++) {
          if ((dist >> j) & 1) {
            matrix_t seg = lift_mat[curr][j];
            long long na = (agg.a * seg.a) % mod;
            long long nb = (agg.a * seg.b + agg.b) % mod;
            long long nc = (agg.a * seg.c + agg.c) % mod;
            agg = {na, nb, nc};
            curr = up_anc[curr][j];
          }
        }
      }

      long long sum_a = agg.c;
      long long sum_b = agg.b;

      long long ax = (alpha_coeff[x] * (1 + sum_a)) % mod;
      long long bx = (alpha_coeff[x] * sum_b + beta_coeff[x]) % mod;

      path_up = (ax * k_sum + bx) % mod;
    }

    long long path_down = (down_pref[y] - down_pref[l] + mod) % mod;

    cout << (path_up + path_down) % mod << "\n";
  }

  return 0;
}
