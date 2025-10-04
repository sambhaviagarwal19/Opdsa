// Threading.cpp
// Implementation of Multithreading Performance Demo

#include "Threading.h"
#include <iostream>
#include <thread>
#include <vector>
#include <chrono>
#include <iomanip>

using namespace std;
using namespace chrono;

// Calculate sum of squares from start to end
long long MultithreadingDemo::sumOfSquares(long long start, long long end) {
    long long sum = 0;
    for (long long i = start; i <= end; i++) {
        sum += i * i;
    }
    return sum;
}

// Single-threaded execution
long long MultithreadingDemo::singleThreadExecution(long long n) {
    return sumOfSquares(1, n);
}

// Multi-threaded execution
long long MultithreadingDemo::multiThreadExecution(long long n, int numThreads) {
    vector<thread> threads;
    vector<long long> results(numThreads, 0);
    
    long long chunkSize = n / numThreads;
    
    // Create threads
    for (int i = 0; i < numThreads; i++) {
        long long start = i * chunkSize + 1;
        long long end = (i == numThreads - 1) ? n : (i + 1) * chunkSize;
        
        threads.push_back(thread([start, end, &results, i]() {
            results[i] = sumOfSquares(start, end);
        }));
    }
    
    // Join threads
    for (auto& t : threads) {
        t.join();
    }
    
    // Sum all results
    long long total = 0;
    for (long long result : results) {
        total += result;
    }
    
    return total;
}

// Compare performance
void MultithreadingDemo::comparePerformance(long long n, int numThreads) {
    cout << "\n>> Testing with N = " << n << " (calculating sum of squares from 1 to " << n << ")\n\n";
    
    // Single-threaded execution
    cout << ">> Running SINGLE-THREADED execution...\n";
    auto start1 = high_resolution_clock::now();
    long long result1 = singleThreadExecution(n);
    auto end1 = high_resolution_clock::now();
    auto duration1 = duration_cast<milliseconds>(end1 - start1);
    
    cout << "   Result: " << result1 << "\n";
    cout << "   Time taken: " << duration1.count() << " ms\n\n";
    
    // Multi-threaded execution
    cout << ">> Running MULTI-THREADED execution (" << numThreads << " threads)...\n";
    auto start2 = high_resolution_clock::now();
    long long result2 = multiThreadExecution(n, numThreads);
    auto end2 = high_resolution_clock::now();
    auto duration2 = duration_cast<milliseconds>(end2 - start2);
    
    cout << "   Result: " << result2 << "\n";
    cout << "   Time taken: " << duration2.count() << " ms\n\n";
    
    // Calculate speedup
    double speedup = (double)duration1.count() / duration2.count();
    
    cout << "================================================================\n";
    cout << "                    PERFORMANCE COMPARISON                      \n";
    cout << "================================================================\n";
    cout << "Single-threaded time: " << setw(8) << duration1.count() << " ms\n";
    cout << "Multi-threaded time:  " << setw(8) << duration2.count() << " ms\n";
    cout << "----------------------------------------------------------------\n";
    cout << "Speedup: " << fixed << setprecision(2) << speedup << "x faster\n";
    cout << "Efficiency: " << fixed << setprecision(1) << (speedup / numThreads * 100) << "%\n";
    cout << "================================================================\n\n";
    
    if (speedup > 1.5) {
        cout << ">> Excellent! Multithreading provided significant performance improvement!\n";
    } else if (speedup > 1.0) {
        cout << ">> Good! Multithreading provided some performance improvement.\n";
    } else {
        cout << ">> Note: For small workloads, thread overhead may reduce benefits.\n";
    }
}

// Run the complete demo
void MultithreadingDemo::runDemo() {
    cout << "\n================================================================\n";
    cout << "           MULTITHREADING PERFORMANCE DEMONSTRATION             \n";
    cout << "================================================================\n";
    cout << "\nThis demo calculates the sum of squares from 1 to N\n";
    cout << "and compares single-threaded vs multi-threaded performance.\n\n";
    
    int choice;
    cout << "Choose workload size:\n";
    cout << "  1. Small  (N = 10,000,000)\n";
    cout << "  2. Medium (N = 50,000,000)\n";
    cout << "  3. Large  (N = 100,000,000)\n";
    cout << "  4. Custom\n";
    cout << "\nEnter choice: ";
    cin >> choice;
    
    long long n;
    switch (choice) {
        case 1: n = 10000000; break;
        case 2: n = 50000000; break;
        case 3: n = 100000000; break;
        case 4:
            cout << "Enter N: ";
            cin >> n;
            break;
        default:
            cout << "Invalid choice! Using default (N = 50,000,000)\n";
            n = 50000000;
    }
    
    int numThreads = thread::hardware_concurrency();
    if (numThreads == 0) numThreads = 4; // Default to 4 if detection fails
    
    cout << "\n>> System has " << numThreads << " hardware threads available.\n";
    
    comparePerformance(n, numThreads);
}