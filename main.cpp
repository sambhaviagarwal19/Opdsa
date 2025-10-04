// main.cpp
// Main entry point for Algorithm Simulator Suite
// Integrates: CPU Scheduling, Multithreading, Sorting, and Dijkstra's Algorithm

#include <iostream>
#include <vector>
#include <iomanip>
#include "Process.h"
#include "Scheduler.h"
#include "Utils.h"
#include "Threading.h"
#include "Sorting.h"
#include "Graph.h"

using namespace std;

// Function to get custom processes from user
vector<Process> getCustomProcesses() {
    int n;
    cout << "\nEnter number of processes: ";
    cout.flush();
    cin >> n;
    
    if (n <= 0) {
        cout << "Invalid number of processes. Using default.\n";
        return {};
    }
    
    vector<Process> processes;
    
    cout << "\nEnter process details:\n";
    cout << "Format: Arrival_Time Burst_Time Priority\n";
    cout << "(Priority: lower number = higher priority)\n\n";
    cout.flush();
    
    for (int i = 0; i < n; i++) {
        int arrival, burst, priority;
        
        cout << "Process " << (i + 1) << ": ";
        cout.flush();
        cin >> arrival >> burst >> priority;
        
        if (arrival < 0 || burst <= 0) {
            cout << "Invalid input! Arrival must be >= 0 and Burst > 0\n";
            i--; // Retry this process
            continue;
        }
        
        processes.push_back(Process(i + 1, arrival, burst, priority));
    }
    
    cout << "\n>> " << n << " processes added successfully!\n";
    cout.flush();
    return processes;
}

// Function to display sample processes info
void displaySampleProcesses(const vector<Process>& processes) {
    cout << "\n>> Current Processes in System:\n";
    cout << "+-----+----------+------------+----------+\n";
    cout << "| PID | Arrival  | Burst Time | Priority |\n";
    cout << "+-----+----------+------------+----------+\n";
    
    for (const auto& p : processes) {
        cout << "| " << setw(3) << p.pid << " |    "
             << setw(2) << p.arrivalTime << "    |     "
             << setw(2) << p.burstTime << "     |    "
             << setw(2) << p.priority << "    |\n";
    }
    
    cout << "+-----+----------+------------+----------+\n\n";
    cout.flush();
}

// CPU Scheduling Module
void runCPUScheduling() {
    // Default sample processes for quick testing
    vector<Process> currentProcesses = {
        Process(1, 0, 5, 2),
        Process(2, 1, 3, 1),
        Process(3, 2, 8, 3),
        Process(4, 3, 6, 2)
    };
    
    cout << "\n>> Loaded default sample processes for CPU scheduling.\n";
    displaySampleProcesses(currentProcesses);
    
    Scheduler scheduler;
    
    // CPU Scheduling loop
    while (true) {
        cout << "===============================================================\n";
        cout << "                  CPU SCHEDULING MENU                          \n";
        cout << "===============================================================\n";
        cout << "  1. First Come First Serve (FCFS)                             \n";
        cout << "  2. Shortest Job First (SJF)                                  \n";
        cout << "  3. Round Robin (RR)                                          \n";
        cout << "  4. Priority Scheduling                                       \n";
        cout << "  5. Input Custom Processes                                    \n";
        cout << "  6. Back to Main Menu                                         \n";
        cout << "===============================================================\n";
        cout << "\nEnter your choice: ";
        cout.flush();
        
        int choice;
        cin >> choice;
        
        // Back to main menu
        if (choice == 6) {
            break;
        }
        
        // Custom process input
        if (choice == 5) {
            vector<Process> newProcesses = getCustomProcesses();
            if (!newProcesses.empty()) {
                currentProcesses = newProcesses;
                displaySampleProcesses(currentProcesses);
            }
            cout << "\nPress Enter to continue...";
            cin.ignore();
            cin.get();
            cout << "\n\n";
            continue;
        }
        
        // Validate choice
        if (choice < 1 || choice > 6) {
            cout << "\n>> Invalid choice! Please enter a number between 1 and 6.\n";
            cout.flush();
            cout << "\nPress Enter to continue...";
            cin.ignore();
            cin.get();
            cout << "\n\n";
            continue;
        }
        
        // Set processes in scheduler
        scheduler.setProcesses(currentProcesses);
        
        // Run selected algorithm
        switch (choice) {
            case 1:
                scheduler.FCFS();
                break;
                
            case 2:
                scheduler.SJF();
                break;
                
            case 3: {
                int quantum;
                cout << "\nEnter Time Quantum for Round Robin: ";
                cout.flush();
                cin >> quantum;
                
                if (quantum <= 0) {
                    cout << "Invalid time quantum! Using default value of 2.\n";
                    quantum = 2;
                }
                
                scheduler.RoundRobin(quantum);
                break;
            }
                
            case 4:
                scheduler.PriorityScheduling();
                break;
        }
        
        cout.flush();
        
        // Pause before returning to menu
        cout << "\nPress Enter to continue...";
        cin.ignore();
        cin.get();
        cout << "\n\n";
    }
}

// Main menu
void displayMainMenu() {
    cout << "\n";
    cout << "===================================================================\n";
    cout << "                                                                   \n";
    cout << "         OPERATING SYSTEM & ALGORITHM SIMULATOR SUITE              \n";
    cout << "                    By: Rishabh Paliwal                            \n";
    cout << "                                                                   \n";
    cout << "===================================================================\n\n";
    cout << "===============================================================\n";
    cout << "                      MAIN MENU                                \n";
    cout << "===============================================================\n";
    cout << "  1. CPU Scheduling Algorithms                                 \n";
    cout << "  2. Multithreading Performance Demo                           \n";
    cout << "  3. Sorting Algorithm Visualizer                              \n";
    cout << "  4. Dijkstra's Shortest Path Algorithm                        \n";
    cout << "  5. Exit                                                      \n";
    cout << "===============================================================\n";
    cout << "\nEnter your choice: ";
}

int main() {
    // Force console output to work
    cout << flush;
    cerr << flush;
    
    // Main program loop
    while (true) {
        displayMainMenu();
        cout.flush();
        
        int choice;
        cin >> choice;
        
        // Exit option
        if (choice == 5) {
            cout << "\n===============================================================\n";
            cout << "  Thank you for using Algorithm Simulator Suite!           \n";
            cout << "  Project demonstrates comprehensive OS & Algorithm skills \n";
            cout << "===============================================================\n\n";
            cout.flush();
            break;
        }
        
        // Route to appropriate module
        switch (choice) {
            case 1:
                runCPUScheduling();
                break;
                
            case 2:
                MultithreadingDemo::runDemo();
                cout << "\nPress Enter to continue...";
                cin.ignore();
                cin.get();
                break;
                
            case 3:
                SortingVisualizer::showMenu();
                break;
                
            case 4:
                Graph::showMenu();
                break;
                
            default:
                cout << "\n>> Invalid choice! Please enter a number between 1 and 5.\n";
                cout << "\nPress Enter to continue...";
                cin.ignore();
                cin.get();
        }
        
        cout.flush();
        cout << "\n\n";
    }
    
    return 0;
}