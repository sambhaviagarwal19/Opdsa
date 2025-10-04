// Process.cpp
// Implementation of Process class methods

#include "Process.h"

// Constructor - initializes all process attributes
Process::Process(int id, int arrival, int burst, int prior) {
    pid = id;
    arrivalTime = arrival;
    burstTime = burst;
    priority = prior;
    remainingTime = burst;  // Initially, remaining time = total burst time
    
    // Initialize metrics to default values
    completionTime = 0;
    turnaroundTime = 0;
    waitingTime = 0;
    responseTime = -1;      // -1 indicates process hasn't started yet
    hasStarted = false;
}

// Reset method - useful when running the same processes through different algorithms
void Process::reset() {
    remainingTime = burstTime;
    completionTime = 0;
    turnaroundTime = 0;
    waitingTime = 0;
    responseTime = -1;
    hasStarted = false;
}