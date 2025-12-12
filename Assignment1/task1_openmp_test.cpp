#include <iostream>
#include <omp.h>

// Task 1: simple OpenMP sanity check.
int main() {
    #pragma omp parallel
    {
        int id = omp_get_thread_num();
        int total = omp_get_num_threads();
        // Each thread reports its id and total threads.
        std::cout << "Hello from thread " << id << " of " << total << '\n';
    }
    return 0;
}

