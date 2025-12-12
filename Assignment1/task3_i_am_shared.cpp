#include <iostream>
#include <omp.h>

// Task 3, version 1: demonstrates a shared variable.
int main() {
    int value = 0;  // shared across all threads by default.

    #pragma omp parallel shared(value)
    {
        // All threads write to the same variable; final value is last writer.
        value = omp_get_thread_num();
        #pragma omp critical
        {
            std::cout << "Thread " << omp_get_thread_num()
                      << " sees shared value = " << value << '\n';
        }
    }

    std::cout << "After parallel region, shared value = " << value << '\n';
    return 0;
}

