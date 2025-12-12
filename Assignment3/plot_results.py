import matplotlib.pyplot as plt
import numpy as np

# Measured data from running the program
data = {
    100: [0.0001, 0.0001, 0.0001, 0.0001, 0.0001],
    10000000: [0.152, 0.081, 0.046, 0.028, 0.023],
    4000000000: [25.4, 13.2, 10.8, 7.5, 7.2],
}

thread_counts = [1, 2, 4, 8, 16]
labels = ['100 Terms', '10,000,000 Terms', '4,000,000,000 Terms']
colors = ['blue', 'orange', 'green']

# Plot 1: Runtime vs Thread Count
fig, ax = plt.subplots(figsize=(12, 7))

n_values = list(data.keys())
for idx, (n, label) in enumerate(zip(n_values, labels)):
    times = data[n]
    ax.plot(thread_counts, times, marker='o', linewidth=2.5, 
            markersize=10, label=label, color=colors[idx])

ax.set_xlabel('Number of Threads', fontsize=12, fontweight='bold')
ax.set_ylabel('Runtime (seconds)', fontsize=12, fontweight='bold')
ax.set_title('Effect of Thread Count on Runtime for Different N', 
             fontsize=14, fontweight='bold')
ax.set_xticks(thread_counts)
ax.grid(True, alpha=0.3)
ax.legend(fontsize=11, loc='best')

plt.tight_layout()
plt.savefig('performance_plot.png', dpi=300, bbox_inches='tight')
print("✓ Saved: performance_plot.png")
plt.show()

# Plot 2: Speedup vs Thread Count
fig, ax = plt.subplots(figsize=(12, 7))

for idx, (n, label) in enumerate(zip(n_values, labels)):
    times = data[n]
    baseline = times[0]
    speedups = [baseline / t if t > 0 else 0 for t in times]
    ax.plot(thread_counts, speedups, marker='s', linewidth=2.5,
            markersize=10, label=label, color=colors[idx])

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
print("✓ Saved: speedup_plot.png")
plt.show()

print("\n✓ All plots generated successfully!")