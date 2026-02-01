#!/usr/bin/env python3
"""
Visualization Generator for Benchmark Results

Creates performance comparison graphs from benchmark data.
"""

import json
from pathlib import Path
import matplotlib.pyplot as plt
import matplotlib
matplotlib.use('Agg')  # Non-interactive backend

RESULTS_DIR = Path(__file__).parent.parent / "results"

def load_results():
    """Load benchmark results from JSON."""
    json_path = RESULTS_DIR / "benchmark_results.json"
    if not json_path.exists():
        print("[ERROR] No benchmark results found. Run benchmark.py first.")
        return None
    
    with open(json_path, 'r') as f:
        return json.load(f)

def plot_matching_comparison(results):
    """Create matching algorithm comparison plot."""
    matching = [r for r in results if r['algorithm'] == 'matching' and r['success']]
    
    opt = sorted([r for r in matching if r['variant'] == 'optimized'], 
                 key=lambda x: x['input_size'])
    naive = sorted([r for r in matching if r['variant'] == 'naive'], 
                   key=lambda x: x['input_size'])
    
    if not opt:
        print("[SKIP] No matching results to plot")
        return
    
    fig, ax = plt.subplots(figsize=(10, 6))
    
    ax.plot([r['input_size'] for r in opt], 
            [r['time_seconds'] for r in opt],
            'o-', label="Edmonds' Blossom (Optimized)", color='#2ecc71', linewidth=2)
    
    if naive:
        ax.plot([r['input_size'] for r in naive], 
                [r['time_seconds'] for r in naive],
                's--', label='Brute Force (Naive)', color='#e74c3c', linewidth=2)
    
    ax.set_xlabel('Number of Vertices (N)', fontsize=12)
    ax.set_ylabel('Execution Time (seconds)', fontsize=12)
    ax.set_title('Maximum Matching: Optimized vs Naive Implementation', fontsize=14, fontweight='bold')
    ax.legend()
    ax.grid(True, alpha=0.3)
    ax.set_yscale('log')
    
    plt.tight_layout()
    plt.savefig(RESULTS_DIR / 'matching_comparison.png', dpi=150)
    print(f"[✓] Saved: matching_comparison.png")
    plt.close()

def plot_tree_comparison(results):
    """Create tree query algorithm comparison plot."""
    tree = [r for r in results if r['algorithm'] == 'tree' and r['success']]
    
    opt = sorted([r for r in tree if r['variant'] == 'optimized'], 
                 key=lambda x: x['input_size'])
    naive = sorted([r for r in tree if r['variant'] == 'naive'], 
                   key=lambda x: x['input_size'])
    
    if not opt:
        print("[SKIP] No tree results to plot")
        return
    
    fig, ax = plt.subplots(figsize=(10, 6))
    
    ax.plot([r['input_size'] for r in opt], 
            [r['time_seconds'] for r in opt],
            'o-', label='Binary Lifting (Optimized)', color='#3498db', linewidth=2)
    
    if naive:
        ax.plot([r['input_size'] for r in naive], 
                [r['time_seconds'] for r in naive],
                's--', label='DFS per Query (Naive)', color='#e74c3c', linewidth=2)
    
    ax.set_xlabel('Tree Size (N nodes)', fontsize=12)
    ax.set_ylabel('Execution Time (seconds)', fontsize=12)
    ax.set_title('Tree LCA Queries: Binary Lifting vs Naive DFS', fontsize=14, fontweight='bold')
    ax.legend()
    ax.grid(True, alpha=0.3)
    ax.set_xscale('log')
    
    plt.tight_layout()
    plt.savefig(RESULTS_DIR / 'tree_comparison.png', dpi=150)
    print(f"[✓] Saved: tree_comparison.png")
    plt.close()

def plot_speedup_summary(results):
    """Create speedup summary bar chart."""
    # Group by algorithm and find speedups
    speedups = {}
    
    for algo in ['matching', 'tree']:
        algo_results = [r for r in results if r['algorithm'] == algo and r['success']]
        opt = {r['input_size']: r['time_seconds'] for r in algo_results if r['variant'] == 'optimized'}
        naive = {r['input_size']: r['time_seconds'] for r in algo_results if r['variant'] == 'naive'}
        
        common = set(opt.keys()) & set(naive.keys())
        if common:
            max_size = max(common)
            speedups[algo] = naive[max_size] / opt[max_size] if opt[max_size] > 0 else 0
    
    if not speedups:
        print("[SKIP] No comparative data for speedup chart")
        return
    
    fig, ax = plt.subplots(figsize=(8, 5))
    
    colors = ['#2ecc71', '#3498db', '#9b59b6']
    bars = ax.bar(speedups.keys(), speedups.values(), color=colors[:len(speedups)])
    
    ax.set_ylabel('Speedup Factor (x)', fontsize=12)
    ax.set_title('Optimized vs Naive: Performance Improvement', fontsize=14, fontweight='bold')
    
    # Add value labels on bars
    for bar, val in zip(bars, speedups.values()):
        ax.text(bar.get_x() + bar.get_width()/2, bar.get_height() + 0.5,
                f'{val:.1f}x', ha='center', fontsize=11, fontweight='bold')
    
    plt.tight_layout()
    plt.savefig(RESULTS_DIR / 'speedup_summary.png', dpi=150)
    print(f"[✓] Saved: speedup_summary.png")
    plt.close()

def main():
    print("="*50)
    print("Generating Benchmark Visualizations")
    print("="*50)
    
    results = load_results()
    if results is None:
        return
    
    plot_matching_comparison(results)
    plot_tree_comparison(results)
    plot_speedup_summary(results)
    
    print("="*50)
    print("Done! Check the results/ folder for graphs.")

if __name__ == "__main__":
    main()
