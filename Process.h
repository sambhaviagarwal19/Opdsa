// Process.h
// Header file for Process class - represents a single process in the system

#ifndef PROCESS_H
#define PROCESS_H

class Process {
public:
    // Process attributes
    int pid;              // Process ID
    int arrivalTime;      // Time when process arrives in ready queue
    int burstTime;        // Total CPU time needed by the process
    int priority;         // Priority level (lower number = higher priority)
    int remainingTime;    // Remaining burst time (used in Round Robin)
    
    // Calculated metrics
    int completionTime;   // Time when process finishes execution
    int turnaroundTime;   // Total time from arrival to completion
    int waitingTime;      // Time spent waiting in ready queue
    int responseTime;     // Time when process first gets CPU
    bool hasStarted;      // Flag to track if process has started execution
    
    // Constructor
    Process(int id, int arrival, int burst, int prior = 0);
    
    // Reset remaining time (useful when running multiple algorithms)
    void reset();
};

#endif // PROCESS_H