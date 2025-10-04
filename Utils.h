// Utils.h
// Utility structures and helper functions for the scheduler
// ASCII-compatible version for Windows terminals

#ifndef UTILS_H
#define UTILS_H

#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

// Structure to represent an entry in the Gantt chart
struct GanttEntry {
    int pid;           // Process ID
    int startTime;     // When this execution slot starts
    int endTime;       // When this execution slot ends
    
    GanttEntry(int p, int start, int end) : pid(p), startTime(start), endTime(end) {}
};

// Utility class for display functions
class DisplayUtils {
public:
    // Display welcome banner
    static void displayBanner() {
        cout << "\n";
        cout << "===================================================================\n";
        cout << "                                                                   \n";
        cout << "           CPU SCHEDULING ALGORITHM SIMULATOR                      \n";
        cout << "                  By: [Your Name]                                  \n";
        cout << "                                                                   \n";
        cout << "===================================================================\n\n";
    }
    
    // Display main menu
    static void displayMenu() {
        cout << "===============================================================\n";
        cout << "                      MAIN MENU                                \n";
        cout << "===============================================================\n";
        cout << "  1. First Come First Serve (FCFS)                             \n";
        cout << "  2. Shortest Job First (SJF)                                  \n";
        cout << "  3. Round Robin (RR)                                          \n";
        cout << "  4. Priority Scheduling                                       \n";
        cout << "  5. Input Custom Processes                                    \n";
        cout << "  6. Exit                                                      \n";
        cout << "===============================================================\n";
        cout << "\nEnter your choice: ";
    }
    
    // Clear screen (platform independent simulation)
    static void clearScreen() {
        cout << "\n\n";
    }
    
    // Pause and wait for user
    static void pause() {
        cout << "\nPress Enter to continue...";
        cin.ignore();
        cin.get();
    }
};

#endif // UTILS_H