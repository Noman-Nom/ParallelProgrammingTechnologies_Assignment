# OpenMP Programming Technology — Assignment #2 (Tasks 4, 5 & 6)

**Student:** Umar Asghar  
**Course:** Parallel Programming Technologies  
**Instructor:** Petr Yuryevich Pankrushin  
**Date:** Tuesday October 07 2025  

This report mirrors the structure of the provided assignment brief and documents the implementation and results for Tasks 4–6. Reference specification: [Assignment PDF](file:///home/muhammad-noman/c%2B%2Bopenmap/OpenMP_Programming_Technology_Assgiment_2_Task_4%2C5%2C6_Asghar_Umar.pdf).

---

## Contents
- Introduction  
- Task 4 — OpenMP Programming (Basic Parallel Region)  
- Task 5 — Parallelization of Loops in OpenMP  
- Task 6 — Parallel Region with `#pragma omp for`  
- Final Conclusion  
- Summary of Learning, Observations, Reflection  

---

## Introduction
Modern processors expose multiple cores, enabling software to execute independent work in parallel. OpenMP offers a simple directive-based API to express shared-memory parallelism in C/C++. In these tasks, OpenMP is used to create threads (`#pragma omp parallel`), distribute loop iterations (`#pragma omp for`), and safely combine partial results (`reduction`). The programs were authored in Visual Studio Code and compiled with OpenMP enabled (MSVC `/openmp` on Windows; `-fopenmp` tested on Linux).

---

## Tools and Environment
| Tool | Description |
| :-- | :-- |
| IDE | Visual Studio Code |
| Compiler | MSVC with `/openmp` (primary), `g++ -fopenmp` (tested) |
| Build Utility | `nmake` on Windows; direct `g++` commands on Linux |
| OS | Windows 10/11 (64-bit) per spec; Linux testbed available |
| Language | C/C++ with OpenMP API |

---

## Task 4 — OpenMP Programming (Basic Parallel Region)
**Objective:** Verify OpenMP setup, enable multithreading, and demonstrate concurrent output.  
**Source:** `Assignment2/task4_basic_openmp.cpp`

### Steps Performed
1) Created `Assignment2` workspace and added Task 4 source.  
2) Enabled OpenMP (`/openmp` or `-fopenmp`).  
3) Wrote a parallel region that reports thread ID and total threads; wrapped output in `critical` to reduce interleaving.  
4) Built and ran to confirm multiple threads execute.

### Program Excerpt
```4:12:Assignment2/task4_basic_openmp.cpp
#pragma omp parallel
{
    int id = omp_get_thread_num();
    int total = omp_get_num_threads();
    #pragma omp critical
    std::cout << "Hello from thread " << id << " of " << total << '\n';
}
```

### Commands (Linux test)
```
g++ -fopenmp task4_basic_openmp.cpp -o task4
./task4
```

### Output and Results
- Threads print their IDs; ordering is non-deterministic but all IDs appear.  
- Confirms OpenMP is detected and thread team is created.

### Discussion
- `_OPENMP` is defined; runtime chooses thread count unless overridden via `OMP_NUM_THREADS` or `omp_set_num_threads`.  
- `critical` is used only for cleaner console output; without it, lines may interleave.

### Conclusion
Task 4 validates toolchain and OpenMP enablement. Parallel regions execute as expected.

---

## Task 5 — Parallelization of Loops in OpenMP
**Objective:** Parallelize summation of integers 1..N, compare to serial baseline, measure speedup across thread counts and schedules.  
**Source:** `Assignment2/task5_parallel_loop.cpp`

### Steps Performed
1) Implemented serial summation as correctness and timing baseline.  
2) Implemented parallel summation with `reduction(+:total)` and `schedule(runtime)`; scheduling set via `omp_set_schedule`.  
3) Parameterized threads {1,2,4,8} and schedules {static, dynamic, guided}; fixed chunk size for non-static.  
4) Timed runs with `std::chrono`, computed speedup = serial_ms / parallel_ms, and validated sums against serial result.  
5) Printed a concise table of runs showing threads, schedule, chunk, time, speedup, correctness.

### Program Excerpt
```37:60:Assignment2/task5_parallel_loop.cpp
omp_set_schedule(sched, chunk);
auto start = Clock::now();
long long total = 0;
#pragma omp parallel for reduction(+:total) schedule(runtime)
for (long long i = 1; i <= N; ++i) {
    total += i;
}
```

### Commands (Linux test)
```
g++ -fopenmp task5_parallel_loop.cpp -o task5
./task5 100000000   # optional N argument
```

### Output and Results
- Serial sum printed once; parallel runs report per-configuration timing and correctness.  
- Parallel sums match serial (correct=yes).  
- Speedup improves with thread count until limited by overhead or memory bandwidth. Guided/dynamic can help with uneven work; static is efficient for uniform work.

### Discussion
- Reduction removes data races on the accumulator.  
- Scheduling affects load balance: `static` minimal overhead; `dynamic/guided` better for skewed workloads.  
- Changing `OMP_NUM_THREADS` or the CLI overrides thread counts.  
- For very small N, overhead dominates; for large N, parallel speedup becomes visible.

### Conclusion
Task 5 demonstrates loop-level parallelism, reduction correctness, and performance sensitivity to schedule and thread count.

---

## Task 6 — Parallel Region with `#pragma omp for`
**Objective:** Use an explicit parallel region combined with `#pragma omp for` and `reduction` to sum 1..N; compare with serial baseline.  
**Source:** `Assignment2/task6_parallel_region_for.cpp`

### Steps Performed
1) Added serial baseline timing.  
2) Created an explicit parallel region; inside it, used `#pragma omp for` with `reduction(+:total)`.  
3) Tested threads {1,2,4,8}; measured time and speedup; checked correctness vs serial sum.

### Program Excerpt
```20:38:Assignment2/task6_parallel_region_for.cpp
#pragma omp parallel shared(N) reduction(+:total)
{
    #pragma omp for
    for (long long i = 1; i <= N; ++i) {
        total += i;
    }
}
```

### Commands (Linux test)
```
g++ -fopenmp task6_parallel_region_for.cpp -o task6
./task6 100000000   # optional N
```

### Output and Results
- Parallel sums match serial; correctness=yes across thread counts.  
- Speedup trends similar to Task 5; slight overhead from entering a parallel region once and reusing threads can be advantageous when multiple loops would follow.

### Discussion
- Explicit parallel region allows grouping multiple `omp for` sections under one team, reducing fork-join overhead compared to separate `parallel for` constructs.  
- Reduction ensures thread-safe accumulation.  
- For balanced work like summation, static scheduling (default) is typically sufficient.

### Conclusion
Task 6 reinforces worksharing inside an explicit parallel region, showing correct reduction and measurable speedup.

---

## Final Conclusion
Across Tasks 4–6, OpenMP pragmas enabled quick adoption of shared-memory parallelism:
- Task 4: verified environment and thread creation.  
- Task 5: showed loop parallelization with reduction, scheduling effects, and speedup measurement.  
- Task 6: demonstrated explicit parallel regions with `omp for` to control worksharing and reduce overhead.

---

## Summary of Learning
| Task | Focus | Key Outcome |
| :--: | :-- | :-- |
| 4 | Basic parallel region | Verified OpenMP setup; concurrent thread output. |
| 5 | Parallel loop + reduction | Correct summation 1..N; speedup vs serial; schedule impact. |
| 6 | Parallel region + `omp for` | Safe reduction inside explicit region; reusable team; speedup trends. |

---

## Overall Observations
- **Ease of use:** Small pragma additions yield parallel execution without redesign.  
- **Correctness:** `reduction` prevents data races on accumulators.  
- **Performance:** Speedup scales with threads until hitting overhead or bandwidth limits; scheduling choices influence balance.  
- **Portability:** Same pragmas work across compilers/OS with corresponding OpenMP flags.  
- **Output ordering:** Use `critical` or buffering if clean, ordered logs are needed for screenshots.

---

## Final Reflection
These tasks provided hands-on experience with OpenMP constructs: creating teams, sharing work with `omp for`, and protecting reductions. Measured speedups and correctness checks underline the practical trade-offs between simplicity, overhead, and scalability. This foundation supports further exploration of advanced OpenMP features (scheduling tuning, tasks, collapse, SIMD, and nested parallelism).

