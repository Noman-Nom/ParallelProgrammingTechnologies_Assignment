#include <chrono>
#include <iostream>
#include <numeric>
#include <omp.h>
#include <vector>

// Task 5: parallelization of loops using OpenMP.
// Computes sum(1..N) serially and in parallel with different schedules/thread counts.

using Clock = std::chrono::high_resolution_clock;

long long sum_serial(long long N) {
    long long total = 0;
    for (long long i = 1; i <= N; ++i) {
        total += i;
    }
    return total;
}

long long sum_parallel(long long N, int threads, omp_sched_t sched, int chunk, double &ms_out) {
    omp_set_num_threads(threads);
    omp_set_schedule(sched, chunk);

    auto start = Clock::now();
    long long total = 0;
    #pragma omp parallel for reduction(+:total) schedule(runtime)
    for (long long i = 1; i <= N; ++i) {
        total += i;
    }
    auto end = Clock::now();
    ms_out = std::chrono::duration<double, std::milli>(end - start).count();
    return total;
}

std::string sched_name(omp_sched_t sched) {
    switch (sched) {
        case omp_sched_static: return "static";
        case omp_sched_dynamic: return "dynamic";
        case omp_sched_guided: return "guided";
        default: return "auto";
    }
}

int main(int argc, char* argv[]) {
    long long N = 100'000'000; // default workload
    if (argc > 1) {
        N = std::stoll(argv[1]);
    }

    std::vector<int> thread_options = {1, 2, 4, 8};
    std::vector<omp_sched_t> schedules = {omp_sched_static, omp_sched_dynamic, omp_sched_guided};
    int chunk = 1000; // chunk size for non-static schedules

    // Serial baseline
    auto t0 = Clock::now();
    long long serial = sum_serial(N);
    auto t1 = Clock::now();
    double serial_ms = std::chrono::duration<double, std::milli>(t1 - t0).count();

    std::cout << "N=" << N << "\n";
    std::cout << "Serial sum: " << serial << ", time: " << serial_ms << " ms\n\n";

    // Parallel runs
    for (int threads : thread_options) {
        for (auto sched : schedules) {
            double ms = 0.0;
            long long parallel = sum_parallel(N, threads, sched, chunk, ms);
            double speedup = serial_ms / ms;
            bool ok = (parallel == serial);

            std::cout << "[threads=" << threads
                      << ", sched=" << sched_name(sched)
                      << ", chunk=" << chunk << "] "
                      << "sum=" << parallel
                      << " time=" << ms << " ms"
                      << " speedup=" << speedup
                      << " correct=" << (ok ? "yes" : "no") << '\n';
        }
        std::cout << '\n';
    }

    return 0;
}

