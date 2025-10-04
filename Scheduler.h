// Scheduler.h
// Header file for Scheduler class - implements different CPU scheduling algorithms

#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <vector>
#include "Process.h"
#include "Utils.h"

using namespace std;

class Scheduler {
private:
    vector<Process> processes;           // List of processes to schedule
    vector<GanttEntry> ganttChart;       // Gantt chart entries for visualization
    
    // Private helper methods
    void calculateMetrics();             // Calculate turnaround and waiting times
    void displayGanttChart();            // Display Gantt chart in console
    void displayMetrics();               // Display process metrics table
    void resetProcesses();               // Reset all processes to initial state
    
public:
    // Constructor
    Scheduler();
    
    // Set processes for scheduling
    void setProcesses(vector<Process> procs);
    
    // Scheduling algorithms
    void FCFS();                         // First Come First Serve
    void SJF();                          // Shortest Job First (Non-preemptive)
    void RoundRobin(int timeQuantum);    // Round Robin with time quantum
    void PriorityScheduling();           // Priority Scheduling (Non-preemptive)
    
    // Get current processes
    vector<Process> getProcesses() const;
};

#endif // SCHEDULER_H