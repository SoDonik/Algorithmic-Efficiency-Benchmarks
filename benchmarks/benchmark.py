#!/usr/bin/env python3
"""
Benchmark Runner for Algorithm Efficiency Analysis

Compiles and runs both optimized and naive implementations,
measures execution time, and generates comparison reports.
"""

import subprocess
import time
import os
import json
from pathlib import Path
from dataclasses import dataclass
from typing import List, Dict, Optional
import statistics

# Paths
BASE_DIR = Path(__file__).parent.parent
OPTIMIZED_DIR = BASE_DIR / "optimized"
NAIVE_DIR = BASE_DIR / "naive"
DATA_DIR = BASE_DIR / "data"
RESULTS_DIR = BASE_DIR / "results"
RESULTS_DIR.mkdir(exist_ok=True)

@dataclass
class BenchmarkResult:
    algorithm: str
    variant: str  # "optimized" or "naive"
    input_file: str
    input_size: int
    time_seconds: float
    success: bool
    error: Optional[str] = None

class Benchmark:
    def __init__(self):
        self.results: List[BenchmarkResult] = []
        
    def compile_cpp(self, source: Path, output: Path) -> bool:
        """Compile C++ source file with optimization flags."""
        cmd = [
            "g++", "-std=c++17", "-O3", "-march=native",
            "-o", str(output), str(source)
        ]
        try:
            subprocess.run(cmd, check=True, capture_output=True, timeout=60)
            return True
        except subprocess.CalledProcessError as e:
            print(f"    [ERROR] Compilation failed: {e.stderr.decode()[:200]}")
            return False
        except subprocess.TimeoutExpired:
            print(f"    [ERROR] Compilation timed out")
            return False
    
    def run_benchmark(self, executable: Path, input_file: Path, timeout: float = 30.0) -> tuple:
        """Run executable with input file, return (time, success, error)."""
        try:
            with open(input_file, 'r') as f:
                start = time.perf_counter()
                result = subprocess.run(
                    [str(executable)],
                    stdin=f,
                    capture_output=True,
                    timeout=timeout
                )
                end = time.perf_counter()
                
                if result.returncode != 0:
                    return (end - start, False, result.stderr.decode()[:100])
                return (end - start, True, None)
                
        except subprocess.TimeoutExpired:
            return (timeout, False, "Timeout exceeded")
        except Exception as e:
            return (0, False, str(e))
    
    def extract_size(self, filename: str) -> int:
        """Extract problem size from filename."""
        import re
        match = re.search(r'n(\d+)', filename)
        return int(match.group(1)) if match else 0
    
    def benchmark_matching(self):
        """Benchmark maximum matching algorithms."""
        print("\n" + "="*60)
        print("BENCHMARKING: Maximum Matching Algorithms")
        print("="*60)
        
        # Compile both versions
        opt_src = OPTIMIZED_DIR / "edmonds_blossom.cpp"
        naive_src = NAIVE_DIR / "brute_matching.cpp"
        opt_bin = RESULTS_DIR / "edmonds_opt"
        naive_bin = RESULTS_DIR / "brute_naive"
        
        opt_compiled = self.compile_cpp(opt_src, opt_bin)
        naive_compiled = self.compile_cpp(naive_src, naive_bin)
        
        if not opt_compiled:
            print("  [SKIP] Could not compile optimized version")
            return
        
        # Find matching test files
        test_files = sorted(DATA_DIR.glob("matching_*.txt"))
        
        for test_file in test_files:
            size = self.extract_size(test_file.name)
            print(f"\n  Testing: {test_file.name} (n={size})")
            
            # Run optimized
            t, success, err = self.run_benchmark(opt_bin, test_file)
            self.results.append(BenchmarkResult(
                "matching", "optimized", test_file.name, size, t, success, err
            ))
            print(f"    Optimized: {t:.4f}s {'✓' if success else '✗ ' + str(err)}")
            
            # Run naive (only for small sizes)
            if naive_compiled and size <= 20:
                t, success, err = self.run_benchmark(naive_bin, test_file, timeout=60)
                self.results.append(BenchmarkResult(
                    "matching", "naive", test_file.name, size, t, success, err
                ))
                print(f"    Naive:     {t:.4f}s {'✓' if success else '✗ ' + str(err)}")
            elif size > 20:
                print(f"    Naive:     SKIPPED (n > 20 would take too long)")
    
    def benchmark_tree(self):
        """Benchmark tree query algorithms."""
        print("\n" + "="*60)
        print("BENCHMARKING: Tree Query Algorithms")
        print("="*60)
        
        # Compile both versions
        opt_src = OPTIMIZED_DIR / "tree_binary_lifting.cpp"
        naive_src = NAIVE_DIR / "dfs_tree_query.cpp"
        opt_bin = RESULTS_DIR / "tree_opt"
        naive_bin = RESULTS_DIR / "tree_naive"
        
        opt_compiled = self.compile_cpp(opt_src, opt_bin)
        naive_compiled = self.compile_cpp(naive_src, naive_bin)
        
        if not opt_compiled:
            print("  [SKIP] Could not compile optimized version")
            return
        
        # Find tree test files
        test_files = sorted(DATA_DIR.glob("tree_*.txt"))
        
        for test_file in test_files:
            size = self.extract_size(test_file.name)
            print(f"\n  Testing: {test_file.name} (n={size})")
            
            # Run optimized
            t, success, err = self.run_benchmark(opt_bin, test_file, timeout=60)
            self.results.append(BenchmarkResult(
                "tree", "optimized", test_file.name, size, t, success, err
            ))
            print(f"    Optimized (Binary Lifting): {t:.4f}s {'✓' if success else '✗ ' + str(err)}")
            
            # Run naive
            if naive_compiled:
                t, success, err = self.run_benchmark(naive_bin, test_file, timeout=60)
                self.results.append(BenchmarkResult(
                    "tree", "naive", test_file.name, size, t, success, err
                ))
                print(f"    Naive (DFS per query):      {t:.4f}s {'✓' if success else '✗ ' + str(err)}")
    
    def generate_report(self):
        """Generate benchmark report."""
        print("\n" + "="*60)
        print("BENCHMARK RESULTS SUMMARY")
        print("="*60)
        
        # Group by algorithm
        by_algo: Dict[str, List[BenchmarkResult]] = {}
        for r in self.results:
            if r.algorithm not in by_algo:
                by_algo[r.algorithm] = []
            by_algo[r.algorithm].append(r)
        
        for algo, results in by_algo.items():
            print(f"\n{algo.upper()}:")
            print("-" * 40)
            
            opt_results = [r for r in results if r.variant == "optimized" and r.success]
            naive_results = [r for r in results if r.variant == "naive" and r.success]
            
            # Find matching sizes for comparison
            opt_by_size = {r.input_size: r.time_seconds for r in opt_results}
            naive_by_size = {r.input_size: r.time_seconds for r in naive_results}
            
            common_sizes = sorted(set(opt_by_size.keys()) & set(naive_by_size.keys()))
            
            if common_sizes:
                print(f"{'Size':>10} | {'Optimized':>12} | {'Naive':>12} | {'Speedup':>10}")
                print("-" * 50)
                for size in common_sizes:
                    opt_t = opt_by_size[size]
                    naive_t = naive_by_size[size]
                    speedup = naive_t / opt_t if opt_t > 0 else float('inf')
                    print(f"{size:>10} | {opt_t:>12.4f}s | {naive_t:>12.4f}s | {speedup:>9.1f}x")
        
        # Save JSON results
        json_path = RESULTS_DIR / "benchmark_results.json"
        with open(json_path, 'w') as f:
            json.dump([{
                "algorithm": r.algorithm,
                "variant": r.variant,
                "input_file": r.input_file,
                "input_size": r.input_size,
                "time_seconds": r.time_seconds,
                "success": r.success,
                "error": r.error
            } for r in self.results], f, indent=2)
        
        print(f"\n[✓] Results saved to: {json_path}")

def main():
    print("="*60)
    print("  ALGORITHMIC EFFICIENCY BENCHMARK SUITE")
    print("="*60)
    
    bench = Benchmark()
    bench.benchmark_matching()
    bench.benchmark_tree()
    bench.generate_report()

if __name__ == "__main__":
    main()
