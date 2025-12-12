#include <chrono>
#include <iostream>
#include <omp.h>

// Task 6: loop parallelization using #pragma omp for inside a parallel region with reduction.

using Clock = std::chrono::high_resolution_clock;

long long sum_parallel_in_region(long long N, int threads, double &ms_out) {
    omp_set_num_threads(threads);
    long long total = 0;

    auto start = Clock::now();
    #pragma omp parallel shared(N) reduction(+:total)
    {
        // Worksharing inside an explicit parallel region.
        #pragma omp for
        for (long long i = 1; i <= N; ++i) {
            total += i;
        }
    }
    auto end = Clock::now();
    ms_out = std::chrono::duration<double, std::milli>(end - start).count();
    return total;
}

int main(int argc, char* argv[]) {
    long long N = 100'000'000; // default workload
    if (argc > 1) {
        N = std::stoll(argv[1]);
    }

    long long serial_total = 0;
    auto s0 = Clock::now();
    for (long long i = 1; i <= N; ++i) serial_total += i;
    auto s1 = Clock::now();
    double serial_ms = std::chrono::duration<double, std::milli>(s1 - s0).count();

    std::cout << "N=" << N << "\n";
    std::cout << "Serial sum=" << serial_total << " time=" << serial_ms << " ms\n\n";

    for (int threads : {1, 2, 4, 8}) {
        double ms = 0.0;
        long long total = sum_parallel_in_region(N, threads, ms);
        bool ok = (total == serial_total);
        double speedup = serial_ms / ms;

        std::cout << "[threads=" << threads << "] "
                  << "sum=" << total
                  << " time=" << ms << " ms"
                  << " speedup=" << speedup
                  << " correct=" << (ok ? "yes" : "no") << '\n';
    }

    return 0;
}

