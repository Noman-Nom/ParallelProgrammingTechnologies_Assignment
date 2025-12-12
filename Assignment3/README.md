# Assignment 3: OpenMP Pi Calculation

## Quick Start Guide

### Overview
This assignment implements a program that calculates π (pi) using the Leibniz series with OpenMP parallelization. The Leibniz formula is:

```
π = 4 × (1 - 1/3 + 1/5 - 1/7 + 1/9 - ...)
```

### Features
✅ Interactive pi calculation program  
✅ Automated test suite with multiple configurations  
✅ Input validation and error handling  
✅ Precise execution time measurement  
✅ Error calculation and accuracy reporting  
✅ Scalability testing across thread counts  

---

## Building the Programs

### Prerequisites
- GCC compiler with OpenMP support
- Make utility
- C++17 compatible compiler

### Compilation

```bash
# Navigate to Assignment3 directory
cd Assignment3

# Compile all programs
make all

# Or compile individual programs
make pi_calculation      # Interactive program
make pi_calculation_test # Test program
```

---

## Running the Programs

### 1. Interactive Program (pi_calculation)

```bash
./pi_calculation
```

**What it does:**
- Prompts user for number of terms (N)
- Prompts user for number of threads
- Calculates π using specified parameters
- Displays calculated value, error, and execution time

**Example:**
```
=========================================
  OpenMP Pi Calculation - Leibniz Series
=========================================

Enter number of terms (N): 10000000
Enter number of threads: 4

=========================================
           Calculation Started
=========================================
Number of terms (N): 10000000
Number of threads: 4
Actual π value: 3.141592653589793

=========================================
           Results
=========================================
Calculated π value: 3.141592703589793
Error: 0.001592654%
Execution Time: 123.4567 ms
Execution Time: 0.123457 seconds
=========================================
```

### 2. Test Program (pi_calculation_test)

```bash
./pi_calculation_test
```

**What it does:**
- Tests multiple N values: 1K, 10K, 100K, 1M, 10M, 100M
- Tests different thread counts (1, 2, 4, 8, etc.)
- Generates detailed results table
- Saves results to `pi_calculation_results.txt`

**Output Example:**
```
==================================================
  OpenMP Pi Calculation - Scalability Testing
==================================================
Testing with thread counts: 1 2 4 8 

--------------------------------------------------
Testing with N = 1000000 terms
--------------------------------------------------
Threads  Time (ms)        Pi Value        Error (%)
-----------------------------------------------------------------
1        150.2345     3.141594658978     0.000159265
2         75.1234     3.141594658978     0.000159265
4         37.6789     3.141594658978     0.000159265
8         18.9234     3.141594658978     0.000159265
```

---

## File Descriptions

### Source Files

| File | Purpose |
|------|---------|
| `pi_calculation.cpp` | Main interactive program |
| `pi_calculation_test.cpp` | Automated testing program |
| `Makefile` | Build configuration |

### Documentation

| File | Purpose |
|------|---------|
| `REPORT.md` | Comprehensive technical report |
| `README.md` | This file - quick start guide |

### Generated Files (after running tests)

| File | Purpose |
|------|---------|
| `pi_calculation_results.txt` | Test results from test program |

---

## Key Program Features

### Input Validation
- ✅ Checks for invalid data types
- ✅ Validates positive integer values
- ✅ Warns if exceeding maximum threads
- ✅ Clear error messages

### Performance Measurement
- ✅ High-resolution timing (microsecond precision)
- ✅ Execution time in milliseconds and seconds
- ✅ Error percentage calculation
- ✅ Comparison with actual π value (M_PI)

### Parallelization
- ✅ Uses `#pragma omp parallel for`
- ✅ Reduction clause for thread-safe summation
- ✅ Static scheduling for load distribution
- ✅ Configurable thread count

---

## Understanding the Algorithm

### The Leibniz Series
The series converges slowly to π/4, meaning we need many terms to get high accuracy:

```
π/4 = 1 - 1/3 + 1/5 - 1/7 + 1/9 - ...
```

### Parallelization Strategy
Each term in the series is independent, making it perfect for parallel computation:

```
Term_i = (-1)^i / (2i + 1)
```

Each thread can calculate its assigned terms and add them together, with OpenMP's `reduction` clause handling thread-safe accumulation.

### Code Structure
```cpp
#pragma omp parallel for reduction(+:pi) schedule(static)
for (long long i = 0; i < n; i++) {
    double term = (i % 2 == 0) ? 1.0 : -1.0;
    term /= (2.0 * i + 1.0);
    pi += term;
}
pi *= 4.0;  // Convert from π/4 to π
```

---

## Performance Tips

### For Best Results
1. **Larger N values show better speedup** (> 1 million terms)
2. **Use appropriate thread count** for your CPU
3. **Run on idle system** to avoid interference
4. **Compile with optimization** (-O2 or -O3)

### Recommended Test Values

| Use Case | N Value | Threads |
|----------|---------|---------|
| Quick test | 100,000 | 2 |
| Accuracy demo | 1,000,000 | 4 |
| Scalability test | 10,000,000 | All available |
| Benchmark | 100,000,000 | All available |

---

## Understanding the Output

### Execution Time
- The program measures actual wall-clock time
- Includes parallelization overhead
- Displayed in milliseconds and seconds

### Error Percentage
Calculated as:
```
Error (%) = |calculated_π - actual_π| / actual_π × 100
```

Smaller percentage = better approximation

### Actual π Value
- Uses C++ constant `M_PI` from `<cmath>`
- Value: 3.141592653589793 (double precision)

---

## Troubleshooting

### Issue: "command not found" when running make
**Solution**: Ensure you have build-essential/gcc installed
```bash
sudo apt-get install build-essential  # Ubuntu/Debian
```

### Issue: OpenMP not found
**Solution**: Ensure GCC OpenMP is installed
```bash
sudo apt-get install libomp-dev       # Ubuntu/Debian
```

### Issue: Program runs slowly
**Solution**: 
- Recompile with optimization: Check Makefile has -O2 flag
- Avoid large N values for sequential testing
- Use appropriate thread count for your CPU

### Issue: Results not saved
**Solution**: Ensure write permissions in current directory
```bash
chmod 755 Assignment3/
```

---

## Expected Results

### Accuracy Progression
| N | Decimal Places | Typical Time (4 threads) |
|---|----------------|-------------------------|
| 10,000 | 2-3 | < 1 ms |
| 100,000 | 3-4 | ~2-5 ms |
| 1,000,000 | 4-5 | ~20-50 ms |
| 10,000,000 | 5-6 | ~200-500 ms |
| 100,000,000 | 6-7 | ~2-5 seconds |

### Expected Speedup (with N=10M)
| Threads | Expected Time | Speedup |
|---------|---------------|---------|
| 1 | ~1000 ms | 1.0x |
| 2 | ~500 ms | 2.0x |
| 4 | ~250 ms | 4.0x |
| 8 | ~125 ms | 8.0x |

*Actual times depend on system hardware and load*

---

## OpenMP Concepts Demonstrated

1. **Parallel For Loop** (`#pragma omp parallel for`)
   - Distributes loop iterations across threads
   - Each thread executes assigned iterations

2. **Reduction Clause** (`reduction(+:pi)`)
   - Accumulates results from all threads safely
   - Avoids race conditions
   - Combines partial results correctly

3. **Schedule Clause** (`schedule(static)`)
   - Divides iterations equally among threads
   - Good for balanced workloads

4. **Thread Management**
   - `omp_set_num_threads()` to set thread count
   - `omp_get_max_threads()` to query system capabilities

---

## Further Exploration

### Modifications to Try
1. Try different scheduling strategies: `schedule(dynamic)`, `schedule(guided)`
2. Implement alternative π calculation methods (Monte Carlo, Machin's formula)
3. Add output to CSV for graph generation
4. Implement nested parallelism
5. Use task-based parallelism

### Performance Analysis
1. Generate graphs of speedup vs thread count
2. Analyze weak scaling (increase N with threads)
3. Measure cache efficiency
4. Profile code with perf tool

---

## Additional Resources

### Documentation
- Full technical report: See `REPORT.md`
- OpenMP Official Guide: https://www.openmp.org/
- Leibniz Series: https://en.wikipedia.org/wiki/Leibniz_formula_for_%CF%80

### Related Topics
- Parallel Computing
- Performance Analysis
- Numerical Methods
- Mathematical Approximation

---

## Credits

**Assignment**: OpenMP Programming Technology  
**Topic**: Pi Calculation using Leibniz Series  
**Implementation**: Complete with interactive and batch testing  
**Date**: December 2025

---

## License & Usage

These programs are educational materials for learning OpenMP and parallel programming concepts. Feel free to modify and distribute for learning purposes.

---

**Happy Computing! 🚀**
