#include <iostream>
#include <omp.h>
#include <iomanip>
#include <cmath>
#include <chrono>
#include <vector>
#include <fstream>

using namespace std;

/**
 * Test Program for OpenMP Pi Calculation
 * Tests different values of N and thread counts
 */

// Function to calculate pi using Leibniz series with parallelization
double calculatePi(long long n, int numThreads) {
    double pi = 0.0;
    
    // Set number of threads
    omp_set_num_threads(numThreads);
    
    #pragma omp parallel for reduction(+:pi) schedule(static)
    for (long long i = 0; i < n; i++) {
        // Calculate each term: (-1)^i / (2i + 1)
        double term = (i % 2 == 0) ? 1.0 : -1.0;
        term /= (2.0 * i + 1.0);
        pi += term;
    }
    
    // Multiply by 4 to get pi
    pi *= 4.0;
    
    return pi;
}

// Function to calculate error from actual pi
double calculateError(double calculatedPi) {
    return abs(calculatedPi - M_PI) / M_PI * 100.0;
}

int main() {
    // Test parameters
    vector<long long> nValues = {1000, 10000, 100000, 1000000, 10000000, 100000000};
    vector<int> threadCounts = {1, 2, 4, 8};
    
    // Get maximum available threads
    int maxThreads = omp_get_max_threads();
    cout << "Maximum available threads: " << maxThreads << endl;
    
    // Output files
    ofstream resultFile("pi_calculation_results.txt");
    
    if (!resultFile.is_open()) {
        cerr << "Error: Could not open results file!" << endl;
        return 1;
    }
    
    // Write header
    resultFile << "OpenMP Pi Calculation Test Results\n";
    resultFile << "==================================\n";
    resultFile << "Using Leibniz Series: π = 4 * (1 - 1/3 + 1/5 - 1/7 + ...)\n";
    resultFile << "Actual π value: " << fixed << setprecision(15) << M_PI << "\n\n";
    
    cout << "\n==================================================" << endl;
    cout << "  OpenMP Pi Calculation - Scalability Testing" << endl;
    cout << "==================================================" << endl;
    
    // Adjust thread counts based on available threads
    threadCounts.clear();
    for (int t = 1; t <= maxThreads; t *= 2) {
        threadCounts.push_back(t);
    }
    if (threadCounts.back() != maxThreads) {
        threadCounts.push_back(maxThreads);
    }
    
    cout << "Testing with thread counts: ";
    for (int t : threadCounts) {
        cout << t << " ";
    }
    cout << "\n\n";
    
    // Test each combination
    for (long long n : nValues) {
        cout << "\n" << string(50, '-') << endl;
        cout << "Testing with N = " << n << " terms" << endl;
        cout << string(50, '-') << endl;
        
        resultFile << "\n" << string(50, '-') << "\n";
        resultFile << "N = " << n << " terms\n";
        resultFile << string(50, '-') << "\n";
        resultFile << setw(10) << "Threads" 
                   << setw(20) << "Time (ms)"
                   << setw(20) << "Pi Value"
                   << setw(15) << "Error (%)"
                   << "\n";
        resultFile << string(65, '-') << "\n";
        
        cout << left << setw(10) << "Threads"
             << setw(20) << "Time (ms)"
             << setw(20) << "Pi Value"
             << setw(15) << "Error (%)"
             << "\n";
        cout << string(65, '-') << "\n";
        
        for (int threads : threadCounts) {
            // Measure execution time
            auto start = chrono::high_resolution_clock::now();
            double calculatedPi = calculatePi(n, threads);
            auto end = chrono::high_resolution_clock::now();
            
            // Calculate time and error
            chrono::duration<double> executionTime = end - start;
            double timeMs = executionTime.count() * 1000.0;
            double error = calculateError(calculatedPi);
            
            // Display results
            cout << left << setw(10) << threads
                 << fixed << setprecision(4) << setw(20) << timeMs
                 << setprecision(15) << setw(20) << calculatedPi
                 << setprecision(8) << setw(15) << error
                 << "\n";
            
            resultFile << left << setw(10) << threads
                       << fixed << setprecision(4) << setw(20) << timeMs
                       << setprecision(15) << setw(20) << calculatedPi
                       << setprecision(8) << setw(15) << error
                       << "\n";
        }
    }
    
    resultFile << "\n" << string(50, '=') << "\n";
    resultFile << "Test Summary:\n";
    resultFile << "- Leibniz series converges slowly but is easy to parallelize\n";
    resultFile << "- More threads generally improve performance for larger N\n";
    resultFile << "- Accuracy improves with more terms (larger N)\n";
    resultFile << "- I/O operations may dominate for small N values\n";
    
    resultFile.close();
    cout << "\n==================================================" << endl;
    cout << "Results saved to: pi_calculation_results.txt" << endl;
    cout << "==================================================" << endl;
    
    return 0;
}
