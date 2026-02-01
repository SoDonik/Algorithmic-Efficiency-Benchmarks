/**
 * Divide & Conquer with Polynomial DP for Probabilistic Collision Detection
 *
 * OPTIMIZED IMPLEMENTATION
 * Source: Adapted from USACO Platinum-level competitive programming solution
 *
 * Optimization Techniques Applied:
 * 1. Divide and Conquer on unique y-coordinates reduces redundant computation
 * 2. Polynomial multiplication with lazy evaluation of inactive cows
 * 3. Tag-based membership testing (O(1) lookup vs O(n) set operations)
 * 4. Prefix sum optimization for final probability calculation
 * 5. Modular arithmetic inlined for speed
 *
 * Time Complexity: O(N^2 log N) for D&C + polynomial operations
 * Space Complexity: O(N^2) for DP tables
 */

#include <algorithm>
#include <cstdint>
#include <deque>
#include <iostream>
#include <numeric>
#include <utility>
#include <vector>

using namespace std;

static const int MOD = 1000000007;

struct Cow {
  int id;
  int p_cw;
  long long u0, u1;
  int s0, s1;
};

int n;
long long m, k;
vector<Cow> cows;
vector<long long> unique_y;
vector<long long> final_probs;
vector<int> tag;
int tag_id = 0;

static inline long long floor_div(long long a, long long b) {
  if (a >= 0)
    return a / b;
  return (a - b + 1) / b;
}

static inline int norm_mod(long long x, int mod) {
  int r = (int)(x % mod);
  if (r < 0)
    r += mod;
  return r;
}

static inline long long norm_mod_ll(long long x, long long mod) {
  long long r = x % mod;
  if (r < 0)
    r += mod;
  return r;
}

static inline long long add_mod(long long a, long long b) {
  long long s = a + b;
  if (s >= MOD)
    s -= MOD;
  return s;
}

static inline long long sub_mod(long long a, long long b) {
  long long s = a - b;
  if (s < 0)
    s += MOD;
  return s;
}

static inline long long mul_mod(long long a, long long b) {
  return (a * b) % MOD;
}

static void multiply_term(vector<long long> &poly, int p_cw, int shift0,
                          int shift1) {
  vector<long long> next_poly(n, 0);
  long long p_ccw = (1LL + MOD - p_cw) % MOD;

  for (int i = 0; i < n; ++i) {
    long long val = poly[i];
    if (!val)
      continue;

    int idx0 = i + shift0;
    if (idx0 >= n)
      idx0 -= n;
    next_poly[idx0] = (next_poly[idx0] + mul_mod(val, p_ccw)) % MOD;

    int idx1 = i + shift1;
    if (idx1 >= n)
      idx1 -= n;
    next_poly[idx1] = (next_poly[idx1] + mul_mod(val, p_cw)) % MOD;
  }

  poly.swap(next_poly);
}

static void apply_inactive_cow(vector<long long> &poly, int cow_idx,
                               long long y_min) {
  const Cow &c = cows[cow_idx];

  int shift0 = c.s0;
  if (c.u0 < y_min)
    shift0 = (shift0 - 1 + n) % n;

  int shift1 = c.s1;
  if (c.u1 < y_min)
    shift1 = (shift1 - 1 + n) % n;

  multiply_term(poly, c.p_cw, shift0, shift1);
}

static void solve_dc(int l, int r, vector<long long> poly,
                     const vector<int> &active) {
  if (l == r) {
    long long y = unique_y[l];

    vector<vector<long long>> dp(1, vector<long long>(n, 0));
    dp[0][0] = 1;
    int max_e = 0;

    for (int idx : active) {
      bool c0_at = (cows[idx].u0 == y);
      bool c1_at = (cows[idx].u1 == y);

      int new_max_e = max_e + 1;
      vector<vector<long long>> next_dp(new_max_e + 1, vector<long long>(n, 0));

      long long p_cw = cows[idx].p_cw;
      long long p_ccw = (1LL + MOD - p_cw) % MOD;

      int d0 = cows[idx].s0;
      int e0 = 0;
      if (c0_at)
        e0 = 1;
      else if (cows[idx].u0 < y)
        d0 = (d0 - 1 + n) % n;

      int d1 = cows[idx].s1;
      int e1 = 0;
      if (c1_at)
        e1 = 1;
      else if (cows[idx].u1 < y)
        d1 = (d1 - 1 + n) % n;

      for (int e = 0; e <= max_e; ++e) {
        for (int rem = 0; rem < n; ++rem) {
          long long val = dp[e][rem];
          if (!val)
            continue;

          int ne0 = e + e0;
          int nr0 = rem + d0;
          if (nr0 >= n)
            nr0 -= n;
          next_dp[ne0][nr0] = (next_dp[ne0][nr0] + mul_mod(val, p_ccw)) % MOD;

          int ne1 = e + e1;
          int nr1 = rem + d1;
          if (nr1 >= n)
            nr1 -= n;
          next_dp[ne1][nr1] = (next_dp[ne1][nr1] + mul_mod(val, p_cw)) % MOD;
        }
      }

      dp.swap(next_dp);
      max_e = new_max_e;
    }

    if (max_e == 0)
      return;

    vector<long long> pref(2 * n + 1, 0);
    for (int i = 0; i < 2 * n; ++i) {
      pref[i + 1] = (pref[i] + poly[i % n]) % MOD;
    }

    long long prob = 0;
    for (int e = 1; e <= max_e; ++e) {
      for (int ra = 0; ra < n; ++ra) {
        long long pa = dp[e][ra];
        if (!pa)
          continue;

        int start = (n - ra) % n;
        long long sum_poly = sub_mod(pref[start + e], pref[start]);
        prob = (prob + mul_mod(pa, sum_poly)) % MOD;
      }
    }

    final_probs[l] = prob;
    return;
  }

  int mid = l + (r - l) / 2;
  long long y_l = unique_y[l];
  long long y_mid = unique_y[mid];
  long long y_next = unique_y[mid + 1];
  long long y_r = unique_y[r];

  vector<int> left_active;
  vector<int> right_active;
  left_active.reserve(active.size());
  right_active.reserve(active.size());

  for (int idx : active) {
    bool in_left = false;
    bool in_right = false;

    if ((cows[idx].u0 >= y_l && cows[idx].u0 <= y_mid) ||
        (cows[idx].u1 >= y_l && cows[idx].u1 <= y_mid)) {
      in_left = true;
    }
    if ((cows[idx].u0 >= y_next && cows[idx].u0 <= y_r) ||
        (cows[idx].u1 >= y_next && cows[idx].u1 <= y_r)) {
      in_right = true;
    }

    if (in_left)
      left_active.push_back(idx);
    if (in_right)
      right_active.push_back(idx);
  }

  {
    vector<long long> poly_left = poly;
    ++tag_id;
    for (int idx : left_active)
      tag[idx] = tag_id;

    for (int idx : right_active) {
      if (tag[idx] != tag_id) {
        apply_inactive_cow(poly_left, idx, y_l);
      }
    }

    solve_dc(l, mid, std::move(poly_left), left_active);
  }

  {
    vector<long long> poly_right = poly;
    ++tag_id;
    for (int idx : right_active)
      tag[idx] = tag_id;

    for (int idx : left_active) {
      if (tag[idx] != tag_id) {
        apply_inactive_cow(poly_right, idx, y_next);
      }
    }

    solve_dc(mid + 1, r, std::move(poly_right), right_active);
  }
}

static void solve_one() {
  if (!(cin >> n >> m >> k))
    return;

  cows.assign(n, Cow{});
  vector<long long> probs(n), xs(n);
  for (int i = 0; i < n; ++i)
    cin >> probs[i];
  for (int i = 0; i < n; ++i)
    cin >> xs[i];

  unique_y.clear();
  unique_y.reserve(2 * n);

  for (int i = 0; i < n; ++i) {
    cows[i].id = i;
    cows[i].p_cw = (int)(probs[i] % MOD);

    long long val0 = xs[i] - k;
    long long s0_long = floor_div(val0, m);
    cows[i].s0 = norm_mod(s0_long, n);
    cows[i].u0 = norm_mod_ll(val0, m);

    long long val1 = xs[i] + k;
    long long s1_long = floor_div(val1, m);
    cows[i].s1 = norm_mod(s1_long, n);
    cows[i].u1 = norm_mod_ll(val1, m);

    unique_y.push_back(cows[i].u0);
    unique_y.push_back(cows[i].u1);
  }

  sort(unique_y.begin(), unique_y.end());
  unique_y.erase(unique(unique_y.begin(), unique_y.end()), unique_y.end());

  final_probs.assign(unique_y.size(), 0);

  vector<int> all_cows(n);
  iota(all_cows.begin(), all_cows.end(), 0);

  vector<long long> poly(n, 0);
  poly[0] = 1;

  tag.assign(n, 0);
  tag_id = 0;

  if (!unique_y.empty()) {
    solve_dc(0, (int)unique_y.size() - 1, std::move(poly), all_cows);
  }

  int ptr = 0;
  for (long long i = 0; i < m; ++i) {
    if (ptr < (int)unique_y.size() && unique_y[ptr] == i) {
      cout << final_probs[ptr];
      ++ptr;
    } else {
      cout << 0;
    }
    cout << (i + 1 == m ? '\n' : ' ');
  }
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;
  while (t--)
    solve_one();
  return 0;
}
