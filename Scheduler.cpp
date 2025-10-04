// Scheduler.cpp
// Implementation of all CPU scheduling algorithms

#include "Scheduler.h"
#include <algorithm>
#include <queue>
#include <climits>
#include <iomanip>
#include <iostream>

using namespace std;

// Constructor
Scheduler::Scheduler() {
    // Empty constructor - processes will be set later
}

// Set processes for scheduling
void Scheduler::setProcesses(vector<Process> procs) {
    processes = procs;
    ganttChart.clear();
    
    // Reset all processes to initial state
    for (auto& p : processes) {
        p.reset();
    }
}

// Get current processes
vector<Process> Scheduler::getProcesses() const {
    return processes;
}

// Calculate turnaround time and waiting time for all processes
void Scheduler::calculateMetrics() {
    for (auto& p : processes) {
        p.turnaroundTime = p.completionTime - p.arrivalTime;
        p.waitingTime = p.turnaroundTime - p.burstTime;
    }
}

// Display Gantt Chart in console
void Scheduler::displayGanttChart() {
    cout << "\n==============================================================\n";
    cout << "                      GANTT CHART                             \n";
    cout << "==============================================================\n\n";
    
    if (ganttChart.empty()) {
        cout << "  No processes to display.\n";
        return;
    }
    
    // Print top border
    cout << "  ";
    for (const auto& entry : ganttChart) {
        cout << "+----+";
    }
    cout << "\n  ";
    
    // Print process IDs
    for (const auto& entry : ganttChart) {
        cout << "| P" << setw(2) << entry.pid << " |";
    }
    cout << "\n  ";
    
    // Print bottom border
    for (const auto& entry : ganttChart) {
        cout << "+----+";
    }
    cout << "\n";
    
    // Print time labels
    cout << "  " << ganttChart[0].startTime;
    for (const auto& entry : ganttChart) {
        int spaces = 6 - to_string(entry.endTime).length();
        for (int i = 0; i < spaces; i++) cout << " ";
        cout << entry.endTime;
    }
    cout << "\n\n";
}

// Display process metrics table
void Scheduler::displayMetrics() {
    cout << "========================================================================\n";
    cout << "                        PROCESS METRICS                                 \n";
    cout << "+-----+----------+------------+----------+-----------+-----------------+\n";
    cout << "| PID | Arrival  | Burst Time | Complete | Turnaround|  Waiting Time   |\n";
    cout << "+-----+----------+------------+----------+-----------+-----------------+\n";
    
    float avgTurnaround = 0, avgWaiting = 0;
    
    for (const auto& p : processes) {
        cout << "| " << setw(3) << p.pid << " |    "
             << setw(2) << p.arrivalTime << "    |     "
             << setw(2) << p.burstTime << "     |    "
             << setw(2) << p.completionTime << "    |     "
             << setw(2) << p.turnaroundTime << "    |       "
             << setw(2) << p.waitingTime << "        |\n";
        
        avgTurnaround += p.turnaroundTime;
        avgWaiting += p.waitingTime;
    }
    
    avgTurnaround /= processes.size();
    avgWaiting /= processes.size();
    
    cout << "+-----+----------+------------+----------+-----------+-----------------+\n";
    cout << "\n>> AVERAGE TURNAROUND TIME: " << fixed << setprecision(2) << avgTurnaround << " units\n";
    cout << ">> AVERAGE WAITING TIME: " << fixed << setprecision(2) << avgWaiting << " units\n\n";
    cout.flush();
}

// Reset all processes to initial state
void Scheduler::resetProcesses() {
    for (auto& p : processes) {
        p.reset();
    }
}

// ==================== FCFS ALGORITHM ====================
void Scheduler::FCFS() {
    cout << "\n>> Running FIRST COME FIRST SERVE (FCFS) Scheduling...\n";
    
    resetProcesses();
    ganttChart.clear();
    
    // Sort processes by arrival time
    sort(processes.begin(), processes.end(), 
         [](const Process& a, const Process& b) {
             return a.arrivalTime < b.arrivalTime;
         });
    
    int currentTime = 0;
    
    for (auto& p : processes) {
        // If CPU is idle, jump to next process arrival
        if (currentTime < p.arrivalTime) {
            currentTime = p.arrivalTime;
        }
        
        // Add to Gantt chart
        ganttChart.push_back(GanttEntry(p.pid, currentTime, currentTime + p.burstTime));
        
        // Update time and completion
        currentTime += p.burstTime;
        p.completionTime = currentTime;
    }
    
    calculateMetrics();
    displayGanttChart();
    displayMetrics();
}

// ==================== SJF ALGORITHM ====================
void Scheduler::SJF() {
    cout << "\n>> Running SHORTEST JOB FIRST (SJF) Scheduling...\n";
    
    resetProcesses();
    ganttChart.clear();
    
    int currentTime = 0;
    int completed = 0;
    int n = processes.size();
    vector<bool> isCompleted(n, false);
    
    while (completed < n) {
        int idx = -1;
        int minBurst = INT_MAX;
        
        // Find process with shortest burst time that has arrived
        for (int i = 0; i < n; i++) {
            if (!isCompleted[i] && processes[i].arrivalTime <= currentTime) {
                if (processes[i].burstTime < minBurst) {
                    minBurst = processes[i].burstTime;
                    idx = i;
                }
                // If burst times are equal, choose process with earlier arrival
                else if (processes[i].burstTime == minBurst) {
                    if (processes[i].arrivalTime < processes[idx].arrivalTime) {
                        idx = i;
                    }
                }
            }
        }
        
        // If no process is ready, advance time
        if (idx == -1) {
            currentTime++;
            continue;
        }
        
        // Execute the selected process
        ganttChart.push_back(GanttEntry(processes[idx].pid, currentTime, 
                             currentTime + processes[idx].burstTime));
        currentTime += processes[idx].burstTime;
        processes[idx].completionTime = currentTime;
        isCompleted[idx] = true;
        completed++;
    }
    
    calculateMetrics();
    displayGanttChart();
    displayMetrics();
}

// ==================== ROUND ROBIN ALGORITHM ====================
void Scheduler::RoundRobin(int timeQuantum) {
    cout << "\n>> Running ROUND ROBIN Scheduling (Time Quantum = " 
         << timeQuantum << ")...\n";
    
    resetProcesses();
    ganttChart.clear();
    
    queue<int> readyQueue;
    int currentTime = 0;
    int completed = 0;
    int n = processes.size();
    vector<bool> inQueue(n, false);
    
    // Sort by arrival time
    sort(processes.begin(), processes.end(), 
         [](const Process& a, const Process& b) {
             return a.arrivalTime < b.arrivalTime;
         });
    
    // Add first process to ready queue
    readyQueue.push(0);
    inQueue[0] = true;
    
    while (completed < n) {
        if (readyQueue.empty()) {
            // If queue is empty, advance time and check for arrivals
            currentTime++;
            for (int i = 0; i < n; i++) {
                if (!inQueue[i] && processes[i].arrivalTime <= currentTime 
                    && processes[i].remainingTime > 0) {
                    readyQueue.push(i);
                    inQueue[i] = true;
                }
            }
            continue;
        }
        
        int idx = readyQueue.front();
        readyQueue.pop();
        
        // Execute for time quantum or remaining time, whichever is smaller
        int execTime = min(timeQuantum, processes[idx].remainingTime);
        
        ganttChart.push_back(GanttEntry(processes[idx].pid, currentTime, currentTime + execTime));
        currentTime += execTime;
        processes[idx].remainingTime -= execTime;
        
        // Check for newly arrived processes during execution
        for (int i = 0; i < n; i++) {
            if (!inQueue[i] && i != idx && 
                processes[i].arrivalTime <= currentTime && 
                processes[i].remainingTime > 0) {
                readyQueue.push(i);
                inQueue[i] = true;
            }
        }
        
        // If process completed
        if (processes[idx].remainingTime == 0) {
            processes[idx].completionTime = currentTime;
            completed++;
            inQueue[idx] = false;
        } else {
            // Process not completed, add back to queue
            readyQueue.push(idx);
        }
    }
    
    calculateMetrics();
    displayGanttChart();
    displayMetrics();
}

// ==================== PRIORITY SCHEDULING ====================
void Scheduler::PriorityScheduling() {
    cout << "\n>> Running PRIORITY Scheduling (Lower number = Higher priority)...\n";
    
    resetProcesses();
    ganttChart.clear();
    
    int currentTime = 0;
    int completed = 0;
    int n = processes.size();
    vector<bool> isCompleted(n, false);
    
    while (completed < n) {
        int idx = -1;
        int highestPriority = INT_MAX;
        
        // Find process with highest priority that has arrived
        for (int i = 0; i < n; i++) {
            if (!isCompleted[i] && processes[i].arrivalTime <= currentTime) {
                if (processes[i].priority < highestPriority) {
                    highestPriority = processes[i].priority;
                    idx = i;
                }
                // If priorities are equal, choose process with earlier arrival
                else if (processes[i].priority == highestPriority) {
                    if (processes[i].arrivalTime < processes[idx].arrivalTime) {
                        idx = i;
                    }
                }
            }
        }
        
        // If no process is ready, advance time
        if (idx == -1) {
            currentTime++;
            continue;
        }
        
        // Execute the selected process
        ganttChart.push_back(GanttEntry(processes[idx].pid, currentTime, 
                             currentTime + processes[idx].burstTime));
        currentTime += processes[idx].burstTime;
        processes[idx].completionTime = currentTime;
        isCompleted[idx] = true;
        completed++;
    }
    
    calculateMetrics();
    displayGanttChart();
    displayMetrics();
}