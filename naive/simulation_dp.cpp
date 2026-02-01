/**
 * Monte Carlo Simulation for Probabilistic DP
 *
 * NAIVE IMPLEMENTATION (for benchmarking comparison)
 *
 * Instead of algebraic/polynomial DP, this:
 * 1. Runs millions of random simulations
 * 2. Tracks collision counts at each position
 * 3. Estimates probabilities empirically
 *
 * Time Complexity: O(N * num_simulations)
 * Accuracy: Depends on simulation count (typically needs 10^6+ for convergence)
 *
 * This demonstrates why analytical DP solutions are preferred for
 * competitive programming where both speed and precision matter.
 */

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <random>
#include <vector>

using namespace std;

const int NUM_SIMULATIONS = 100000; // Much slower than analytical solution

struct Cow {
  long long x;    // Starting position
  double prob_cw; // Probability of moving clockwise
};

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;

  random_device rd;
  mt19937_64 gen(rd());
  uniform_real_distribution<double> dist(0.0, 1.0);

  while (t--) {
    int n;
    long long m, k;
    cin >> n >> m >> k;

    vector<Cow> cows(n);
    for (int i = 0; i < n; i++) {
      cin >> cows[i].prob_cw;
      cows[i].prob_cw /= 1e9; // Normalize probability
    }
    for (int i = 0; i < n; i++) {
      cin >> cows[i].x;
    }

    // Count collisions at each position
    vector<long long> collision_count(m, 0);

    for (int sim = 0; sim < NUM_SIMULATIONS; sim++) {
      vector<long long> positions(n);

      // Simulate each cow's movement
      for (int i = 0; i < n; i++) {
        double roll = dist(gen);
        if (roll < cows[i].prob_cw) {
          // Move clockwise by k
          positions[i] = (cows[i].x + k) % m;
        } else {
          // Move counter-clockwise by k
          positions[i] = ((cows[i].x - k) % m + m) % m;
        }
      }

      // Check for collisions
      sort(positions.begin(), positions.end());
      for (int i = 0; i < n - 1; i++) {
        if (positions[i] == positions[i + 1]) {
          collision_count[positions[i]]++;
          break; // Only count first collision per sim
        }
      }
    }

    // Output estimated probabilities (scaled to match MOD format)
    const long long MOD = 1000000007;
    for (long long i = 0; i < m; i++) {
      // Convert proportion to modular fraction
      double proportion = (double)collision_count[i] / NUM_SIMULATIONS;
      // Note: This is an approximation - true modular arithmetic would be
      // complex
      long long approx_mod = (long long)(proportion * MOD) % MOD;
      cout << approx_mod << (i + 1 == m ? '\n' : ' ');
    }
  }

  return 0;
}
