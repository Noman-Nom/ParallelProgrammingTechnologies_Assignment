#include <iostream>
#include <omp.h>
#include <iomanip>
#include <cmath>
#include <chrono>
#include <vector>

using namespace std;

/**
 * OpenMP Pi Calculation using Leibniz Series
 * 
 * The Leibniz formula for π:
 * π/4 = 1 - 1/3 + 1/5 - 1/7 + 1/9 - ...
 * 
 * Therefore: π = 4 * (1 - 1/3 + 1/5 - 1/7 + 1/9 - ...)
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

// Function to validate input
bool validateInput(long long &n, int &threads) {
    cout << "\n=========================================" << endl;
    cout << "  OpenMP Pi Calculation - Leibniz Series" << endl;
    cout << "=========================================" << endl;
    
    cout << "\nEnter number of terms (N): ";
    if (!(cin >> n)) {
        cerr << "Error: Invalid input for N. Please enter a valid integer." << endl;
        cin.clear();
        cin.ignore(10000, '\n');
        return false;
    }
    
    if (n <= 0) {
        cerr << "Error: N must be a positive integer." << endl;
        return false;
    }
    
    cout << "Enter number of threads: ";
    if (!(cin >> threads)) {
        cerr << "Error: Invalid input for threads. Please enter a valid integer." << endl;
        cin.clear();
        cin.ignore(10000, '\n');
        return false;
    }
    
    if (threads <= 0) {
        cerr << "Error: Number of threads must be positive." << endl;
        return false;
    }
    
    // Get max available threads
    int maxThreads = omp_get_max_threads();
    if (threads > maxThreads) {
        cout << "Warning: Requested threads (" << threads << ") exceeds max available (" 
             << maxThreads << "). Setting to max." << endl;
        threads = maxThreads;
    }
    
    return true;
}

// Function to calculate error from actual pi
double calculateError(double calculatedPi) {
    return abs(calculatedPi - M_PI) / M_PI * 100.0;
}

int main() {
    long long n = 0;
    int threads = 0;
    
    // Validate user input
    while (!validateInput(n, threads)) {
        // Input validation failed, ask again
    }
    
    cout << "\n=========================================" << endl;
    cout << "           Calculation Started" << endl;
    cout << "=========================================" << endl;
    cout << "Number of terms (N): " << n << endl;
    cout << "Number of threads: " << threads << endl;
    cout << "Actual π value: " << fixed << setprecision(15) << M_PI << endl;
    
    // Measure execution time
    auto start = chrono::high_resolution_clock::now();
    double calculatedPi = calculatePi(n, threads);
    auto end = chrono::high_resolution_clock::now();
    
    // Calculate execution time
    chrono::duration<double> executionTime = end - start;
    double timeMs = executionTime.count() * 1000.0;
    
    // Calculate error
    double error = calculateError(calculatedPi);
    
    // Display results
    cout << "\n=========================================" << endl;
    cout << "           Results" << endl;
    cout << "=========================================" << endl;
    cout << "Calculated π value: " << fixed << setprecision(15) << calculatedPi << endl;
    cout << "Error: " << fixed << setprecision(10) << error << "%" << endl;
    cout << "Execution Time: " << fixed << setprecision(4) << timeMs << " ms" << endl;
    cout << "Execution Time: " << fixed << setprecision(6) << executionTime.count() << " seconds" << endl;
    cout << "=========================================" << endl;
    
    return 0;
}
