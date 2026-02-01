#!/usr/bin/env python3
"""
Test Data Generator for Algorithm Benchmarks

Generates test cases of varying sizes for:
1. Graph Matching (random graphs with different densities)
2. Probabilistic DP (circular arrangement problems)
3. Tree Queries (random trees with query sets)
"""

import random
import os
from pathlib import Path

DATA_DIR = Path(__file__).parent.parent / "data"
DATA_DIR.mkdir(exist_ok=True)

def generate_matching_tests():
    """Generate random graphs for maximum matching benchmarks."""
    print("[+] Generating matching test cases...")
    
    sizes = [10, 20, 50, 100, 200, 500, 1000]
    densities = [0.3, 0.5, 0.7]
    
    for n in sizes:
        for density in densities:
            edges = []
            for i in range(n):
                for j in range(i + 1, n):
                    if random.random() < density:
                        edges.append((i, j))
            
            filename = DATA_DIR / f"matching_n{n}_d{int(density*100)}.txt"
            with open(filename, 'w') as f:
                f.write(f"{n} {len(edges)}\n")
                for u, v in edges:
                    f.write(f"{u} {v}\n")
            
            print(f"    Created: {filename.name} ({len(edges)} edges)")

def generate_probabilistic_tests():
    """Generate circular arrangement test cases."""
    print("[+] Generating probabilistic DP test cases...")
    
    sizes = [5, 10, 20, 50, 100]
    
    for n in sizes:
        m = n * 10  # Circumference
        k = random.randint(1, m // 4)
        
        probs = [random.randint(0, 10**9) for _ in range(n)]
        positions = sorted(random.sample(range(m), n))
        
        filename = DATA_DIR / f"probabilistic_n{n}.txt"
        with open(filename, 'w') as f:
            f.write(f"1\n")  # Single test case
            f.write(f"{n} {m} {k}\n")
            f.write(' '.join(map(str, probs)) + '\n')
            f.write(' '.join(map(str, positions)) + '\n')
        
        print(f"    Created: {filename.name}")

def generate_tree_tests():
    """Generate random trees with query sets."""
    print("[+] Generating tree query test cases...")
    
    sizes = [100, 1000, 5000, 10000, 50000, 100000]
    
    for n in sizes:
        q = min(n, 1000)  # Number of queries
        
        # Generate random tree using random parent assignment
        parents = [0, 0]  # Parent of node 1 is 0 (root), node 2's parent is 1
        for i in range(3, n + 1):
            parents.append(random.randint(1, i - 1))
        
        # Generate random queries
        queries = [(random.randint(1, n), random.randint(1, n)) for _ in range(q)]
        
        filename = DATA_DIR / f"tree_n{n}_q{q}.txt"
        with open(filename, 'w') as f:
            f.write(f"{n} {q}\n")
            f.write(' '.join(map(str, parents[2:])) + '\n')
            for x, y in queries:
                f.write(f"{x} {y}\n")
        
        print(f"    Created: {filename.name}")

def main():
    random.seed(42)  # Reproducible results
    
    print("=" * 50)
    print("Test Data Generator")
    print("=" * 50)
    
    generate_matching_tests()
    generate_probabilistic_tests()
    generate_tree_tests()
    
    print("=" * 50)
    print(f"All test files written to: {DATA_DIR}")
    print("=" * 50)

if __name__ == "__main__":
    main()
