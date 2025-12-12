#include <iostream>
#include <omp.h>

// Task 3, version 2: demonstrates a private variable.
int main() {
    int value = 0;  // initial value; each thread gets its own private copy below.

    #pragma omp parallel private(value)
    {
        // Each thread has its own 'value'; write and read without interference.
        value = omp_get_thread_num();
        #pragma omp critical
        {
            std::cout << "Thread " << omp_get_thread_num()
                      << " has private value = " << value << '\n';
        }
    }

    // Outside the parallel region, the original 'value' remains unchanged.
    std::cout << "After parallel region, outer value = " << value << '\n';
    return 0;
}

