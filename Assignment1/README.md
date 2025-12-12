# Parallel Programming Technologies — Assignment 1 (OpenMP)

**Student:** Umar Asghar  
**Course:** Parallel Programming Technologies  
**Instructor:** Petr Yuryevich Pankrushin  
**Date:** Tuesday October 07 2025  

This document summarizes the three OpenMP tasks implemented in this repository and shows how to build and run them on Linux with `g++` and OpenMP (`-fopenmp`). Visual Studio steps are included for reference.

---

## Task 1 — Introduction to OpenMP Programming in Visual Studio 2022

**Objective:** Create a simple OpenMP-enabled console project and verify parallel execution.

**Steps performed**
1) Created a new C++ console project.  
2) Verified the initial build (single-thread baseline).  
3) Enabled OpenMP support (`Project Properties → C/C++ → Language → OpenMP Support: Yes` or `-fopenmp` on g++).  
4) Wrote and compiled the OpenMP test program (`task1_openmp_test.cpp`).  
5) Executed the binary to observe multi-threaded output.

**Build/Run (Linux)**
```bash
g++ -fopenmp task1_openmp_test.cpp -o task1
./task1
```

**Result:** Each thread prints its ID and the total number of threads. Output is interleaved because threads write concurrently.

**Conclusion:** OpenMP is properly enabled; the program spawns multiple threads and executes the parallel region.

---

## Task 2 — Multithreaded “Hello World!” Using OpenMP

**Objective:** Demonstrate a parallel “Hello World” and basic thread identification.

**Steps performed**
1) Created a new project.  
2) Enabled OpenMP support.  
3) Wrote the program in `task2_hello_world.cpp` using `#pragma omp parallel`.  
4) Built and ran the program to verify output from multiple threads.

**Build/Run (Linux)**
```bash
g++ -fopenmp task2_hello_world.cpp -o task2
./task2
```
Optional: control threads with `export OMP_NUM_THREADS=4`.

**Result:** Multiple threads print “Hello World” with their thread IDs and total thread count; output order is non-deterministic.

**Conclusion:** Confirms basic parallel region usage and environment-based thread control.

---

## Task 3 — Program “I am!” (Private vs Shared Variables)

**Objective:** Illustrate the difference between shared and private variables in OpenMP.

**Steps performed**
1) Created the project and enabled OpenMP.  
2) Version 1 — Shared variable (`task3_i_am_shared.cpp`): all threads write to the same variable.  
3) Version 2 — Private variable (`task3_i_am_private.cpp`): each thread uses its own private copy.

**Build/Run (Linux)**
```bash
g++ -fopenmp task3_i_am_shared.cpp -o shared
./shared

g++ -fopenmp task3_i_am_private.cpp -o private
./private
```

**Result:**
- Shared version: threads overwrite the same variable; the final value equals the last writer.  
- Private version: each thread reports its own value; the outer variable remains unchanged after the parallel region.

**Conclusion:** Shared variables lead to contention and race-induced final values; private variables provide thread-local state and preserve the outer variable.

---

## Files in this repository
- `task1_openmp_test.cpp` — Task 1 OpenMP sanity check.
- `task2_hello_world.cpp` — Parallel “Hello World”.
- `task3_i_am_shared.cpp` — Shared variable demonstration.
- `task3_i_am_private.cpp` — Private variable demonstration.
- `test.cpp` — Original simple OpenMP hello sample.

## Notes and tips
- Use `OMP_NUM_THREADS` to control thread count (e.g., `export OMP_NUM_THREADS=4`).  
- Interleaved output is expected; wrap prints in `#pragma omp critical` to serialize if you need clean logs.  
- On Visual Studio: enable OpenMP in project properties as noted above; build in Debug/Release as required.

