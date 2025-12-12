#include <iostream>
#include <omp.h>

// Task 4: basic OpenMP program – verifies OpenMP is enabled and threads execute.
int main() {
    // Let OMP_NUM_THREADS control the count; otherwise runtime decides.
    #pragma omp parallel
    {
        int id = omp_get_thread_num();
        int total = omp_get_num_threads();
        #pragma omp critical
        {
            std::cout << "Hello from thread " << id << " of " << total << '\n';
        }
    }
    return 0;
}

