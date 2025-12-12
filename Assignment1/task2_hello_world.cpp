#include <iostream>
#include <omp.h>

// Task 2: multithreaded Hello World using OpenMP.
int main() {
    // Allow user to control threads via OMP_NUM_THREADS; default uses runtime.
    #pragma omp parallel
    {
        int id = omp_get_thread_num();
        int total = omp_get_num_threads();
        std::cout << "Hello World from thread " << id << " of " << total << '\n';
    }
    return 0;
}   

