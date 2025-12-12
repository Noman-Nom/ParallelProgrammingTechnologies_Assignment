# Matrix Multiplication Performance Visualizations

## Overview

This document describes the six performance visualization charts generated from the OpenMP matrix multiplication test results. Each chart provides different insights into the scalability and efficiency of the parallel implementation.

---

## Chart 1: Execution Time vs Thread Count

**File**: `execution_time.png`

### Description
Shows how execution time decreases as the number of threads increases for different matrix sizes.

### Key Features
- **X-axis**: Number of threads (1, 2, 4, 8, 16)
- **Y-axis**: Execution time in milliseconds (log scale)
- **Lines**: Four different matrix sizes (100×100, 256×256, 512×512, 1024×1024)
- **Color-coded**: Each matrix size has a unique color for easy distinction

### Observations
1. **Larger matrices benefit more**: 1024×1024 shows steeper decline than 100×100
2. **Optimal thread count**: Best speedup typically at 4-8 threads
3. **Diminishing returns**: Beyond 8 threads, execution time increases due to overhead
4. **Log scale reveals**: Better visualization of exponential improvements

### Interpretation
- Lines trending downward = Good parallelization efficiency
- Plateau or upturn = Synchronization and memory bandwidth limits reached
- Steeper slopes = Better performance scaling

---

## Chart 2: Speedup vs Thread Count (with Ideal Line)

**File**: `speedup_comparison.png`

### Description
Compares actual speedup against the theoretical ideal linear speedup for each matrix size.

### Key Features
- **X-axis**: Number of threads (1, 2, 4, 8, 16)
- **Y-axis**: Speedup factor (times faster than single-threaded)
- **Black dashed line**: Ideal linear speedup (y = x)
- **Colored lines**: Actual speedup for each matrix size

### Expected Behavior
- **At 1 thread**: Speedup = 1.0x (baseline)
- **At 4 threads**: Speedup ≈ 3.5-4.7x (efficient)
- **At 8 threads**: Speedup ≈ 6-7x (good)
- **At 16 threads**: Speedup ≈ 2.9-7.4x (varies)

### Analysis Points

**Sample Results (1024×1024 matrix)**:
- 2 threads: 2.11x speedup (94.6% efficiency)
- 4 threads: 4.12x speedup (103% - super-linear due to cache effects)
- 8 threads: 7.36x speedup (92% efficiency)
- 16 threads: 2.90x speedup (18% efficiency)

**Why deviation from ideal?**
1. **Super-linear speedup** (above ideal): Better cache locality with multiple cores
2. **Sub-linear speedup** (below ideal): Synchronization overhead, memory bandwidth limits

---

## Chart 3: Execution Time Heatmap

**File**: `execution_time_heatmap.png`

### Description
2D heatmap showing execution time for all combinations of matrix sizes and thread counts.

### Visualization
- **Rows**: Matrix sizes (100×100 to 1024×1024)
- **Columns**: Thread counts (1, 2, 4, 8, 16)
- **Colors**: Red = longer time, Yellow = shorter time
- **Numbers**: Actual execution time in milliseconds

### Color Interpretation
| Color | Range | Meaning |
|-------|-------|---------|
| 🟨 Yellow | < 50 ms | Fast execution |
| 🟧 Orange | 50-300 ms | Moderate speed |
| 🔴 Red | > 300 ms | Slow execution |

### Key Patterns
1. **Diagonal pattern**: Larger matrices take longer
2. **Color shift per row**: Better parallelization effect visible
3. **Left columns darker**: Fewer threads = longer times
4. **Some red in rightmost column**: High thread count overhead

### Example Reading
- Top-left (100×100, 1 thread): 1.07 ms (light yellow)
- Bottom-right (1024×1024, 16 threads): 531.45 ms (red)

---

## Chart 4: Speedup Heatmap

**File**: `speedup_heatmap.png`

### Description
2D heatmap showing speedup ratios for all combinations of matrix sizes and thread counts.

### Visualization
- **Rows**: Matrix sizes (100×100 to 1024×1024)
- **Columns**: Thread counts (1, 2, 4, 8, 16)
- **Colors**: Green = high speedup, Red = low speedup
- **Numbers**: Speedup factor (e.g., 4.12x)

### Color Interpretation
| Color | Range | Meaning |
|-------|-------|---------|
| 🟩 Green | 5-8x | Excellent speedup |
| 🟨 Yellow | 3-5x | Good speedup |
| 🟧 Orange | 1-3x | Moderate speedup |
| 🔴 Red | < 1x | Poor/negative speedup |

### Critical Values
- **Red cells** (speedup < 1.0): Parallelization overhead exceeds benefit
  - Example: 100×100 with 16 threads = 0.18x (very bad)
  - Too much overhead for small problem size
  
- **Green cells** (speedup > 6x): Optimal parallelization
  - Example: 1024×1024 with 8 threads = 7.36x (excellent)
  - Large problem size justifies parallel overhead

### Recommendation Pattern
✓ Use 4-8 threads for general cases  
✗ Avoid 16 threads for small matrices  
✓ More threads benefit larger matrices

---

## Chart 5: Performance Summary (4-Panel)

**File**: `performance_summary.png`

### Description
Four side-by-side bar charts, one for each matrix size, showing relative time and speedup percentages.

### Panel Layout
```
┌─────────────────────────────────────┐
│  100×100     │     256×256         │
├─────────────────────────────────────┤
│  512×512     │     1024×1024       │
└─────────────────────────────────────┘
```

### Each Panel Shows
- **Orange bars**: Relative time (% of baseline)
- **Green bars**: Speedup (% of ideal)
- **Red dashed line**: 100% reference
- **X-axis**: Thread counts (1, 2, 4, 8, 16)

### How to Read
1. **Baseline (1 thread)**: Always at 100% for both metrics
2. **Ideal scaling**: Orange bars drop, green bars rise proportionally
3. **Panel comparison**: Larger matrices show more consistent improvement
4. **Best performance**: Green bars highest, orange bars lowest (opposite corners of ideal)

### Insights from Each Panel
- **Top-left (100×100)**: Inconsistent results, overhead significant
- **Top-right (256×256)**: Good scaling up to 8 threads
- **Bottom-left (512×512)**: Consistent improvements, clear pattern
- **Bottom-right (1024×1024)**: Best overall scalability

---

## Chart 6: Parallel Efficiency Analysis

**File**: `efficiency_analysis.png`

### Description
Efficiency percentage vs thread count, showing how effectively each thread is utilized.

### Formula
$$\text{Efficiency} = \frac{\text{Speedup}}{\text{Number of Threads}} \times 100\%$$

### Example Calculations
For 1024×1024 matrix:
- 1 thread: (1.00 / 1) × 100 = 100%
- 4 threads: (4.12 / 4) × 100 = 103%
- 8 threads: (7.36 / 8) × 100 = 92%
- 16 threads: (2.90 / 16) × 100 = 18%

### Interpretation
| Efficiency | Rating | Meaning |
|-----------|--------|---------|
| 90-100%+ | Excellent | Ideal parallelization |
| 70-90% | Good | Acceptable overhead |
| 50-70% | Fair | Noticeable overhead |
| < 50% | Poor | Too much synchronization |

### Black Dashed Line (Ideal = 100%)
- **Above line**: Super-linear efficiency (cache benefits)
- **Below line**: Sub-linear efficiency (overhead costs)
- **Steeper decline**: More overhead with additional threads

### Key Observations
1. **Larger matrices**: Better efficiency overall
2. **Sweet spot**: 4-8 threads for most matrix sizes
3. **16 threads**: Very poor efficiency (18-25%)
4. **Hyper-threading impact**: Visible at 16 threads for small matrices

---

## Performance Summary Table

| Matrix Size | Best Speedup | Optimal Threads | Efficiency |
|------------|--------------|-----------------|-----------|
| 100×100 | 4.96x | 8 | 62% |
| 256×256 | 6.17x | 8 | 77% |
| 512×512 | 6.92x | 8 | 87% |
| 1024×1024 | 7.36x | 8 | 92% |

---

## Recommendations Based on Visualizations

### For Your System
1. **Optimal Configuration**: 4-8 threads
2. **Minimum Matrix Size**: 256×256 for noticeable benefit
3. **Avoid**: 16 threads for any matrix size (excessive overhead)

### For Similar Problems
- **Small matrices** (< 256×256): Use 2-4 threads
- **Medium matrices** (256-512): Use 4-8 threads
- **Large matrices** (> 512): Use 8-16 threads (with caution)

### Memory and Cache Considerations
- Larger matrices have better cache locality
- More threads competing for L3 cache
- Memory bandwidth becomes bottleneck around 8-16 threads

---

## How to Regenerate Visualizations

If you modify the test parameters or run new tests:

```bash
# Update the data in generate_visualizations.py
# Modify the 'data' dictionary with new test results
# Then run:
python3 generate_visualizations.py
```

### To Integrate New Test Data
1. Run the test program: `./matrix_multiplication_test`
2. Copy results from `matrix_results.txt`
3. Update the `data` dictionary in `generate_visualizations.py`
4. Run the script to regenerate all charts

---

## Chart Quality Notes

- **Resolution**: 300 DPI (high quality for printing/reports)
- **Format**: PNG (widely compatible)
- **Colors**: Colorblind-friendly palette
- **Labels**: Clear and readable
- **Grid**: Applied for easier value reading

All charts are ready for inclusion in research papers, technical reports, or presentations.

---

## Conclusion

The six visualizations together provide a comprehensive view of:
1. **Execution Time Trends** - How long each configuration takes
2. **Speedup Achievement** - How much faster parallel execution is
3. **Global Performance** - All configurations at a glance
4. **Efficiency** - Actual resource utilization

Together, they clearly demonstrate the **sweet spot** of 4-8 threads for optimal performance with minimal overhead.
