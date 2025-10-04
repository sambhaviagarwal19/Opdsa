
     OPERATING SYSTEM & ALGORITHM SIMULATOR SUITE


Project By: Rishabh Paliwal
Language: C++
Compiler: g++ (MinGW/GCC)


PROJECT DESCRIPTION :


This project is a comprehensive demonstration of Operating System
concepts and fundamental algorithms, implemented in C++ with a
console-based user interface.

FEATURES IMPLEMENTED :


MODULE 1: CPU SCHEDULING ALGORITHMS
------------------------------------
- First Come First Serve (FCFS)
- Shortest Job First (SJF) 
- Round Robin (RR) with configurable time quantum
- Priority Scheduling (Non-preemptive)
- Visual Gantt Charts
- Process metrics: Turnaround time, Waiting time, CPU utilization
- Custom process input support

MODULE 2: MULTITHREADING PERFORMANCE DEMO
-----------------------------------------
- Single-threaded vs Multi-threaded execution comparison
- Calculates sum of squares for large datasets
- Measures execution time and speedup
- Auto-detects hardware threads
- Demonstrates parallel computing benefits

MODULE 3: SORTING ALGORITHM VISUALIZER
--------------------------------------
- Bubble Sort
- Selection Sort
- Insertion Sort
- Merge Sort
- Quick Sort
- Visual step-by-step execution for small arrays
- Performance comparison with metrics:
  * Number of comparisons
  * Number of swaps
  * Execution time

MODULE 4: DIJKSTRA'S SHORTEST PATH ALGORITHM
--------------------------------------------
- Graph representation using adjacency matrix
- Step-by-step execution trace
- Shortest path calculation
- Path reconstruction
- Sample city map included
- Custom graph creation support


FILE STRUCTURE:

Source Files:
main.cpp          - Main program entry and menu system
Process.h/cpp     - Process class for CPU scheduling
Scheduler.h/cpp   - CPU scheduling algorithm implementations
Threading.h/cpp   - Multithreading demo
Sorting.h/cpp     - Sorting algorithms
Graph.h/cpp       - Dijkstra's algorithm
Utils.h           - Utility functions and display helpers

Build Scripts:
compile.bat       - Compilation script for Windows
run.bat           - Execution script for Windows

Output:
scheduler.exe     - Compiled executable


HOW TO COMPILE


METHOD 1: Using compile.bat (Recommended)

1. Double-click compile.bat
2. Wait for compilation to complete
3. Run scheduler.exe or use run.bat

METHOD 2: Manual Compilation
Open Command Prompt in project folder and run:

g++ -static -std=c++11 -o scheduler.exe main.cpp Process.cpp Scheduler.cpp Threading.cpp Sorting.cpp Graph.cpp

METHOD 3: Using VS Code
1. Open folder in VS Code
2. Open Terminal (Ctrl + `)
3. Run compilation command above
4. Execute: .\scheduler.exe


HOW TO RUN:
Option 1: Double-click run.bat
Option 2: Double-click scheduler.exe
Option 3: From command line: .\scheduler.exe


SYSTEM REQUIREMENTS:
- Windows 7 or later
- MinGW-w64 or GCC compiler
- Minimum 2 CPU cores (for multithreading demo)
- 50 MB free disk space



1. TECHNICAL SKILLS DEMONSTRATED:
   - Object-Oriented Programming (Classes, Inheritance)
   - Data Structures (Vectors, Queues, Graphs)
   - Algorithm Implementation (Sorting, Graph algorithms)
   - Multithreading and Parallel Computing
   - File Organization and Modular Design
   - Memory Management

2. KEY CONCEPTS COVERED:
   - Operating System concepts (Process scheduling)
   - Time complexity analysis
   - Performance optimization
   - Algorithm comparison and benchmarking

3. DESIGN DECISIONS:
   - Modular architecture for easy maintenance
   - ASCII-compatible output for universal compatibility
   - Static linking for standalone executable
   - User-friendly menu-driven interface

4. FUTURE ENHANCEMENTS:
   - GUI using Qt or wxWidgets
   - Additional scheduling algorithms (SRTF, MLFQ)
   - Graphical visualization using OpenGL
   - Network packet scheduling simulation
   - Real-time OS concepts demonstration
