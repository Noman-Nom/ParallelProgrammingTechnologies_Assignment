import matplotlib.pyplot as plt
import numpy as np

# Test data from actual runs
data = {
    100: {
        'threads': [1, 2, 4, 8, 16],
        'time': [1.0689, 2.3634, 0.2717, 0.2153, 6.0372],
        'speedup': [1.00, 0.45, 3.93, 4.96, 0.18]
    },
    256: {
        'threads': [1, 2, 4, 8, 16],
        'time': [19.9235, 9.0872, 4.2590, 3.2288, 13.4158],
        'speedup': [1.00, 2.19, 4.68, 6.17, 1.49]
    },
    512: {
        'threads': [1, 2, 4, 8, 16],
        'time': [140.4367, 66.9458, 34.9495, 20.2921, 23.5143],
        'speedup': [1.00, 2.10, 4.02, 6.92, 5.97]
    },
    1024: {
        'threads': [1, 2, 4, 8, 16],
        'time': [1540.3834, 730.4553, 373.9380, 209.4114, 531.4491],
        'speedup': [1.00, 2.11, 4.12, 7.36, 2.90]
    }
}

# Set style
plt.style.use('seaborn-v0_8-darkgrid')
colors = ['#1f77b4', '#ff7f0e', '#2ca02c', '#d62728']

# ========== PLOT 1: Execution Time vs Thread Count ==========
fig, ax = plt.subplots(figsize=(12, 7))

for idx, (size, dataset) in enumerate(data.items()):
    ax.plot(dataset['threads'], dataset['time'], 
            marker='o', linewidth=2.5, markersize=10,
            label=f'{size}×{size} Matrix', color=colors[idx])

ax.set_xlabel('Number of Threads', fontsize=13, fontweight='bold')
ax.set_ylabel('Execution Time (ms)', fontsize=13, fontweight='bold')
ax.set_title('Matrix Multiplication: Execution Time vs Thread Count', 
             fontsize=15, fontweight='bold', pad=20)
ax.set_xticks([1, 2, 4, 8, 16])
ax.grid(True, alpha=0.3, linestyle='--')
ax.legend(fontsize=11, loc='best', framealpha=0.95)
ax.set_yscale('log')

plt.tight_layout()
plt.savefig('execution_time.png', dpi=300, bbox_inches='tight')
print("✓ Saved: execution_time.png")
plt.close()

# ========== PLOT 2: Speedup vs Thread Count ==========
fig, ax = plt.subplots(figsize=(12, 7))

for idx, (size, dataset) in enumerate(data.items()):
    ax.plot(dataset['threads'], dataset['speedup'], 
            marker='s', linewidth=2.5, markersize=10,
            label=f'{size}×{size} Matrix', color=colors[idx])

# Add ideal speedup line
ideal_threads = [1, 2, 4, 8, 16]
ax.plot(ideal_threads, ideal_threads, 'k--', linewidth=2.5, 
        label='Ideal Linear Speedup', alpha=0.6)

ax.set_xlabel('Number of Threads', fontsize=13, fontweight='bold')
ax.set_ylabel('Speedup Factor (x)', fontsize=13, fontweight='bold')
ax.set_title('Matrix Multiplication: Speedup vs Thread Count', 
             fontsize=15, fontweight='bold', pad=20)
ax.set_xticks([1, 2, 4, 8, 16])
ax.grid(True, alpha=0.3, linestyle='--')
ax.legend(fontsize=11, loc='best', framealpha=0.95)
ax.set_ylim([0, 16])

plt.tight_layout()
plt.savefig('speedup_comparison.png', dpi=300, bbox_inches='tight')
print("✓ Saved: speedup_comparison.png")
plt.close()

# ========== PLOT 3: Execution Time Heatmap ==========
fig, ax = plt.subplots(figsize=(12, 7))

matrix_sizes = [100, 256, 512, 1024]
thread_counts = [1, 2, 4, 8, 16]
time_matrix = np.array([
    [1.0689, 2.3634, 0.2717, 0.2153, 6.0372],
    [19.9235, 9.0872, 4.2590, 3.2288, 13.4158],
    [140.4367, 66.9458, 34.9495, 20.2921, 23.5143],
    [1540.3834, 730.4553, 373.9380, 209.4114, 531.4491]
])

im = ax.imshow(time_matrix, cmap='YlOrRd', aspect='auto')

ax.set_xticks(range(len(thread_counts)))
ax.set_yticks(range(len(matrix_sizes)))
ax.set_xticklabels(thread_counts)
ax.set_yticklabels([f'{s}×{s}' for s in matrix_sizes])

ax.set_xlabel('Number of Threads', fontsize=13, fontweight='bold')
ax.set_ylabel('Matrix Size', fontsize=13, fontweight='bold')
ax.set_title('Execution Time Heatmap (ms)', fontsize=15, fontweight='bold', pad=20)

# Add text annotations
for i in range(len(matrix_sizes)):
    for j in range(len(thread_counts)):
        text = ax.text(j, i, f'{time_matrix[i, j]:.1f}',
                      ha="center", va="center", color="black", fontsize=9, fontweight='bold')

cbar = plt.colorbar(im, ax=ax)
cbar.set_label('Time (ms)', fontsize=12, fontweight='bold')

plt.tight_layout()
plt.savefig('execution_time_heatmap.png', dpi=300, bbox_inches='tight')
print("✓ Saved: execution_time_heatmap.png")
plt.close()

# ========== PLOT 4: Speedup Heatmap ==========
fig, ax = plt.subplots(figsize=(12, 7))

speedup_matrix = np.array([
    [1.00, 0.45, 3.93, 4.96, 0.18],
    [1.00, 2.19, 4.68, 6.17, 1.49],
    [1.00, 2.10, 4.02, 6.92, 5.97],
    [1.00, 2.11, 4.12, 7.36, 2.90]
])

im = ax.imshow(speedup_matrix, cmap='RdYlGn', aspect='auto', vmin=0, vmax=8)

ax.set_xticks(range(len(thread_counts)))
ax.set_yticks(range(len(matrix_sizes)))
ax.set_xticklabels(thread_counts)
ax.set_yticklabels([f'{s}×{s}' for s in matrix_sizes])

ax.set_xlabel('Number of Threads', fontsize=13, fontweight='bold')
ax.set_ylabel('Matrix Size', fontsize=13, fontweight='bold')
ax.set_title('Speedup Heatmap (x times)', fontsize=15, fontweight='bold', pad=20)

# Add text annotations
for i in range(len(matrix_sizes)):
    for j in range(len(thread_counts)):
        text = ax.text(j, i, f'{speedup_matrix[i, j]:.2f}x',
                      ha="center", va="center", color="black", fontsize=9, fontweight='bold')

cbar = plt.colorbar(im, ax=ax)
cbar.set_label('Speedup (x)', fontsize=12, fontweight='bold')

plt.tight_layout()
plt.savefig('speedup_heatmap.png', dpi=300, bbox_inches='tight')
print("✓ Saved: speedup_heatmap.png")
plt.close()

# ========== PLOT 5: Performance Summary Bar Chart ==========
fig, axes = plt.subplots(2, 2, figsize=(14, 10))
axes = axes.flatten()

for idx, (size, dataset) in enumerate(data.items()):
    ax = axes[idx]
    
    # Create grouped bar chart
    x = np.arange(len(dataset['threads']))
    width = 0.35
    
    # Normalize time for visualization (as percentage of baseline)
    time_normalized = [t / dataset['time'][0] * 100 for t in dataset['time']]
    speedup_visual = [s * 100 for s in dataset['speedup']]
    
    bars1 = ax.bar(x - width/2, time_normalized, width, label='Relative Time (%)', 
                   color='#ff7f0e', alpha=0.8)
    bars2 = ax.bar(x + width/2, speedup_visual, width, label='Speedup (%)', 
                   color='#2ca02c', alpha=0.8)
    
    ax.set_xlabel('Number of Threads', fontsize=11, fontweight='bold')
    ax.set_ylabel('Value (%)', fontsize=11, fontweight='bold')
    ax.set_title(f'{size}×{size} Matrix Performance', fontsize=12, fontweight='bold')
    ax.set_xticks(x)
    ax.set_xticklabels(dataset['threads'])
    ax.legend(fontsize=10)
    ax.grid(True, alpha=0.3, axis='y')
    ax.axhline(y=100, color='red', linestyle='--', alpha=0.5, linewidth=1.5)

plt.suptitle('Matrix Multiplication Performance Summary', 
             fontsize=16, fontweight='bold', y=1.00)
plt.tight_layout()
plt.savefig('performance_summary.png', dpi=300, bbox_inches='tight')
print("✓ Saved: performance_summary.png")
plt.close()

# ========== PLOT 6: Efficiency Analysis ==========
fig, ax = plt.subplots(figsize=(12, 7))

for idx, (size, dataset) in enumerate(data.items()):
    efficiency = [s / t * 100 for s, t in zip(dataset['speedup'], dataset['threads'])]
    ax.plot(dataset['threads'], efficiency, 
            marker='D', linewidth=2.5, markersize=10,
            label=f'{size}×{size} Matrix', color=colors[idx])

# Add ideal efficiency line
ax.axhline(y=100, color='black', linestyle='--', linewidth=2, label='Ideal Efficiency', alpha=0.6)

ax.set_xlabel('Number of Threads', fontsize=13, fontweight='bold')
ax.set_ylabel('Parallel Efficiency (%)', fontsize=13, fontweight='bold')
ax.set_title('Matrix Multiplication: Parallel Efficiency vs Thread Count', 
             fontsize=15, fontweight='bold', pad=20)
ax.set_xticks([1, 2, 4, 8, 16])
ax.set_ylim([0, 120])
ax.grid(True, alpha=0.3, linestyle='--')
ax.legend(fontsize=11, loc='best', framealpha=0.95)

plt.tight_layout()
plt.savefig('efficiency_analysis.png', dpi=300, bbox_inches='tight')
print("✓ Saved: efficiency_analysis.png")
plt.close()

print("\n" + "="*50)
print("All visualizations generated successfully!")
print("="*50)
print("\nGenerated files:")
print("1. execution_time.png - Execution time trends")
print("2. speedup_comparison.png - Speedup vs ideal")
print("3. execution_time_heatmap.png - Time heatmap")
print("4. speedup_heatmap.png - Speedup heatmap")
print("5. performance_summary.png - 4-panel summary")
print("6. efficiency_analysis.png - Parallel efficiency")
