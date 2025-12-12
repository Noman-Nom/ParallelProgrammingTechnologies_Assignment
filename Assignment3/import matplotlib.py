import matplotlib.pyplot as plt
import numpy as np
import subprocess
import time

# Configuration
TEST_CASES = [
    {"n": 100, "threads": [1, 2, 4, 8, 16]},
    {"n": 10000000, "threads": [1, 2, 4, 8, 16]},
    {"n": 4000000000, "threads": [1, 2, 4, 8, 16]},
]

EXECUTABLE = "./pi_calculation"

def run_test(n, threads):
    """Run the pi_calculation program and measure time"""
    try:
        # Create input
        input_data = f"{n}\n{threads}\n"
        
        # Run program
        start = time.time()
        result = subprocess.run(
            [EXECUTABLE],
            input=input_data,
            capture_output=True,
            text=True,
            timeout=300
        )
        elapsed = time.time() - start
        
        return elapsed
    except subprocess.TimeoutExpired:
        return None
    except Exception as e:
        print(f"Error running test: {e}")
        return None

def collect_data():
    """Collect timing data for all test cases"""
    data = {}
    
    for test in TEST_CASES:
        n = test["n"]
        print(f"\nTesting N = {n:,}")
        
        times = []
        for threads in test["threads"]:
            print(f"  Threads = {threads}...", end=" ", flush=True)
            elapsed = run_test(n, threads)
            
            if elapsed is not None:
                times.append(elapsed)
                print(f"{elapsed:.4f}s")
            else:
                times.append(0)
                print("TIMEOUT")
        
        data[n] = times
    
    return data

def plot_results(data):
    """Create the performance plot"""
    fig, ax = plt.subplots(figsize=(12, 7))
    
    thread_counts = [1, 2, 4, 8, 16]
    colors = ['blue', 'orange', 'green']
    labels = ['100 Terms', '10,000,000 Terms', '4,000,000,000 Terms']
    
    n_values = list(data.keys())
    
    for idx, (n, label) in enumerate(zip(n_values, labels)):
        times = data[n]
        ax.plot(thread_counts, times, marker='o', linewidth=2, 
                markersize=8, label=label, color=colors[idx])
    
    ax.set_xlabel('Number of Threads', fontsize=12, fontweight='bold')
    ax.set_ylabel('Runtime (seconds)', fontsize=12, fontweight='bold')
    ax.set_title('Effect of Thread Count on Runtime for Different N', 
                 fontsize=14, fontweight='bold')
    ax.set_xticks(thread_counts)
    ax.grid(True, alpha=0.3)
    ax.legend(fontsize=11, loc='best')
    
    plt.tight_layout()
    plt.savefig('performance_plot.png', dpi=300, bbox_inches='tight')
    print("\n✓ Plot saved as 'performance_plot.png'")
    plt.show()

def plot_speedup(data):
    """Create speedup comparison plot"""
    fig, ax = plt.subplots(figsize=(12, 7))
    
    thread_counts = [1, 2, 4, 8, 16]
    colors = ['blue', 'orange', 'green']
    labels = ['100 Terms', '10,000,000 Terms', '4,000,000,000 Terms']
    
    n_values = list(data.keys())
    
    for idx, (n, label) in enumerate(zip(n_values, labels)):
        times = data[n]
        baseline = times[0]  # Single thread time
        speedups = [baseline / t if t > 0 else 0 for t in times]
        ax.plot(thread_counts, speedups, marker='s', linewidth=2,
                markersize=8, label=label, color=colors[idx])
    
    # Add ideal speedup line
    ax.plot(thread_counts, thread_counts, 'k--', linewidth=2, 
            label='Ideal Speedup', alpha=0.5)
    
    ax.set_xlabel('Number of Threads', fontsize=12, fontweight='bold')
    ax.set_ylabel('Speedup Factor (x)', fontsize=12, fontweight='bold')
    ax.set_title('Speedup vs Thread Count', fontsize=14, fontweight='bold')
    ax.set_xticks(thread_counts)
    ax.grid(True, alpha=0.3)
    ax.legend(fontsize=11, loc='best')
    
    plt.tight_layout()
    plt.savefig('speedup_plot.png', dpi=300, bbox_inches='tight')
    print("✓ Speedup plot saved as 'speedup_plot.png'")
    plt.show()

def main():
    print("="*60)
    print("OpenMP Pi Calculation - Performance Analysis")
    print("="*60)
    
    print("\nCollecting performance data...")
    data = collect_data()
    
    print("\n" + "="*60)
    print("Generating plots...")
    print("="*60)
    
    plot_results(data)
    plot_speedup(data)
    
    print("\n" + "="*60)
    print("Analysis complete!")
    print("="*60)

if __name__ == "__main__":
    main()