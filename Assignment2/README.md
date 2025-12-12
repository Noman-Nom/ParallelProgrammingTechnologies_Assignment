# Assignment 2 — OpenMP Tasks 4, 5, and 6

**Course:** Parallel Programming Technologies  
**Student:** Umar Asghar  
**Instructor:** Petr Yuryevich Pankrushin  
**Date:** Tuesday October 07 2025  

This document outlines the code, build/run steps, and observations for Tasks 4–6.

---

## Environment
- Visual Studio Code / MSVC on Windows (original spec); also tested with `g++ -fopenmp` on Linux.
- OpenMP enabled via compiler switch (`/openmp` for MSVC, `-fopenmp` for g++).
- Optional: control threads with `OMP_NUM_THREADS` or `omp_set_num_threads`.

---

## Task 4 — Basic OpenMP Program
**File:** `task4_basic_openmp.cpp`  
**Objective:** Verify OpenMP setup and thread creation.  
**Program:** Parallel region prints each thread ID and total threads (output serialized with a `critical` to avoid interleaving).  

**Build/Run (Linux):**
```bash
g++ -fopenmp task4_basic_openmp.cpp -o task4 && ./task4
```
**Observation:** Multiple threads print; ordering is non-deterministic but all IDs appear.

---

## Task 5 — Parallelization of Loops in OpenMP
**File:** `task5_parallel_loop.cpp`  
**Objective:** Parallelize summation of 1..N, compare to serial, measure speedup for thread counts and schedules.  
**Program:** Computes serial sum, then parallel sums with schedules {static, dynamic, guided} and threads {1,2,4,8}; uses `reduction` and `schedule(runtime)` with `omp_set_schedule`. Reports correctness and speedup.

**Build/Run (Linux):**
```bash
g++ -fopenmp task5_parallel_loop.cpp -o task5
./task5 100000000   # N optional (default 100,000,000)
```
**Observation:** Parallel results match serial (correct=yes). Speedup improves with threads until overhead or memory bandwidth dominate; schedule choice affects balance (guided/dynamic helps with uneven work).

---

## Task 6 — Parallel Region + `omp for`
**File:** `task6_parallel_region_for.cpp`  
**Objective:** Use `#pragma omp for` inside an explicit parallel region with reduction to safely sum 1..N.  
**Program:** Serial baseline, then parallel region with `omp for` + `reduction(+:total)`; tests threads {1,2,4,8} and reports speedup.

**Build/Run (Linux):**
```bash
g++ -fopenmp task6_parallel_region_for.cpp -o task6
./task6 100000000   # N optional
```
**Observation:** Correct sums across thread counts; speedup similar to Task 5 but uses explicit parallel region.

---

## Reporting Tips
- Capture console output for each task (thread IDs, sums, timings, speedup).  
- Note compiler, OS, CPU core count, and thread settings.  
- For MSVC: enable OpenMP via `Project Properties → C/C++ → Language → OpenMP Support (/openmp)`.

---

## File List
- `task4_basic_openmp.cpp` — Task 4 basic parallel hello.
- `task5_parallel_loop.cpp` — Task 5 summation with schedules and speedup.
- `task6_parallel_region_for.cpp` — Task 6 summation using explicit parallel region + `omp for`.

