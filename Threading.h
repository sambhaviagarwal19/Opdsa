// Threading.h
// Header file for Multithreading Performance Demo

#ifndef THREADING_H
#define THREADING_H

#include <vector>
#include <chrono>

using namespace std;

class MultithreadingDemo {
private:
    // Task: Sum of squares from 1 to N
    static long long sumOfSquares(long long start, long long end);
    
    // Single-threaded execution
    static long long singleThreadExecution(long long n);
    
    // Multi-threaded execution
    static long long multiThreadExecution(long long n, int numThreads);
    
public:
    // Run the complete demo
    static void runDemo();
    
    // Compare performance
    static void comparePerformance(long long n, int numThreads);
};

#endif // THREADING_H
