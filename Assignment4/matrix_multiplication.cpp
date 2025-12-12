#include <iostream>
#include <vector>
#include <omp.h>
#include <chrono>
#include <iomanip>

using namespace std;

typedef vector<vector<double>> Matrix;

// Function to initialize matrix with random values
void initializeMatrix(Matrix& mat, int size) {
    mat.assign(size, vector<double>(size));
    #pragma omp parallel for collapse(2)
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            mat[i][j] = (double)(rand() % 100) / 10.0;
        }
    }
}

// Function to print matrix (for small matrices only)
void printMatrix(const Matrix& mat, int size) {
    if (size > 10) {
        cout << "Matrix too large to display" << endl;
        return;
    }
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            cout << fixed << setprecision(2) << mat[i][j] << " ";
        }
        cout << endl;
    }
}

// Parallel matrix multiplication using OpenMP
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

// Validate input
bool validateInput(int& size, int& threads) {
    cout << "\nEnter matrix size (N x N): ";
    if (!(cin >> size) || size <= 0) {
        cerr << "Error: Matrix size must be a positive integer." << endl;
        cin.clear();
        cin.ignore(10000, '\n');
        return false;
    }
    
    if (size > 5000) {
        cerr << "Error: Matrix size too large (max 5000)." << endl;
        return false;
    }
    
    cout << "Enter number of threads: ";
    if (!(cin >> threads) || threads <= 0) {
        cerr << "Error: Number of threads must be a positive integer." << endl;
        cin.clear();
        cin.ignore(10000, '\n');
        return false;
    }
    
    int maxThreads = omp_get_max_threads();
    if (threads > maxThreads) {
        cout << "Warning: Capping threads to maximum available (" << maxThreads << ")" << endl;
        threads = maxThreads;
    }
    
    return true;
}

int main() {
    cout << "========================================" << endl;
    cout << "   OpenMP Matrix Multiplication" << endl;
    cout << "========================================" << endl;
    
    int size = 0;
    int numThreads = 0;
    
    // Get valid input
    while (!validateInput(size, numThreads)) {
        // Loop until valid input
    }
    
    cout << "\nInitializing matrices..." << endl;
    Matrix A, B, C;
    
    // Initialize matrices
    initializeMatrix(A, size);
    initializeMatrix(B, size);
    
    cout << "Matrix A initialized (" << size << "x" << size << ")" << endl;
    cout << "Matrix B initialized (" << size << "x" << size << ")" << endl;
    
    // Display small matrices
    if (size <= 5) {
        cout << "\nMatrix A:" << endl;
        printMatrix(A, size);
        cout << "\nMatrix B:" << endl;
        printMatrix(B, size);
    }
    
    // Perform multiplication with timing
    cout << "\nPerforming matrix multiplication with " << numThreads << " threads..." << endl;
    
    auto start = chrono::high_resolution_clock::now();
    multiplyMatrices(A, B, C, size, numThreads);
    auto end = chrono::high_resolution_clock::now();
    
    chrono::duration<double> executionTime = end - start;
    double timeMs = executionTime.count() * 1000.0;
    
    // Display results
    cout << "\n========== RESULTS ==========" << endl;
    cout << "Matrix Size: " << size << "x" << size << endl;
    cout << "Number of Threads: " << numThreads << endl;
    cout << "Execution Time: " << fixed << setprecision(4) << timeMs << " ms" << endl;
    
    // Display result matrix (small only)
    if (size <= 5) {
        cout << "\nResult Matrix C (A × B):" << endl;
        printMatrix(C, size);
    } else {
        cout << "\nC[0][0] = " << fixed << setprecision(2) << C[0][0] << endl;
        cout << "C[size-1][size-1] = " << C[size-1][size-1] << endl;
    }
    
    cout << "\n========== END ==========" << endl;
    
    return 0;
}
