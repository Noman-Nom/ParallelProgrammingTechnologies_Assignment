#include <iostream>
#include <vector>
#include <omp.h>
#include <chrono>
#include <iomanip>
#include <fstream>

using namespace std;

typedef vector<vector<double>> Matrix;

// Initialize matrix with random values
void initializeMatrix(Matrix& mat, int size) {
    mat.assign(size, vector<double>(size));
    #pragma omp parallel for collapse(2)
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            mat[i][j] = (double)(rand() % 100) / 10.0;
        }
    }
}

// Parallel matrix multiplication
void multiplyMatrices(const Matrix& A, const Matrix& B, Matrix& C, int size, int numThreads) {
    C.assign(size, vector<double>(size, 0.0));
    
    omp_set_num_threads(numThreads);
    
    #pragma omp parallel for collapse(2) schedule(static)
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            double sum = 0.0;
            for (int k = 0; k < size; k++) {
                sum += A[i][k] * B[k][j];
            }
            C[i][j] = sum;
        }
    }
}

int main() {
    cout << "Starting Matrix Multiplication Test Suite..." << endl;
    
    ofstream results("matrix_results.txt");
    
    results << "========================================\n";
    results << "  Matrix Multiplication Test Results\n";
    results << "========================================\n\n";
    
    // Test configurations
    vector<int> sizes = {100, 256, 512, 1024};
    vector<int> threadCounts = {1, 2, 4, 8, 16};
    
    cout << "Maximum available threads: " << omp_get_max_threads() << endl << endl;
    
    for (int size : sizes) {
        cout << "\n" << "=== Testing with Matrix Size " << size << "x" << size << " ===" << endl;
        results << "\n" << "=== Matrix Size " << size << "x" << size << " ===\n";
        results << "Threads  | Time (ms) | Speedup\n";
        results << "---------+-----------+--------\n";
        
        double baselineTime = 0.0;
        
        Matrix A, B, C;
        initializeMatrix(A, size);
        initializeMatrix(B, size);
        
        for (int threads : threadCounts) {
            cout << "Testing with " << threads << " threads..." << flush;
            
            auto start = chrono::high_resolution_clock::now();
            multiplyMatrices(A, B, C, size, threads);
            auto end = chrono::high_resolution_clock::now();
            
            chrono::duration<double> executionTime = end - start;
            double timeMs = executionTime.count() * 1000.0;
            
            if (threads == 1) {
                baselineTime = timeMs;
            }
            
            double speedup = baselineTime / timeMs;
            
            cout << " " << fixed << setprecision(4) << timeMs << " ms, Speedup: " 
                 << setprecision(2) << speedup << "x" << endl;
            
            results << setw(8) << threads << " | " << fixed << setprecision(4) 
                    << setw(9) << timeMs << " | " << setprecision(2) << setw(6) << speedup << "\n";
        }
    }
    
    results << "\n========================================\n";
    results << "Test completed successfully!\n";
    results << "========================================\n";
    
    cout << "\nTest completed! Results saved to matrix_results.txt" << endl;
    results.close();
    
    return 0;
}
