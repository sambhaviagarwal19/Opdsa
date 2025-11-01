# Algorithm Simulator Suite (Java)

This repository is a Java port of an original C++ project that demonstrates:
- CPU Scheduling algorithms (FCFS, SJF, Round Robin, Priority)
- Multithreading performance demo
- Sorting visualizer and performance comparison
- Dijkstra's shortest path algorithm

Files created under `src/` can be compiled with `javac` and run with `java`.

How to build (Windows):
1. Run `compile_java.bat` to compile all Java files into `bin/`.
2. Run `run_java.bat` to start the program.

Notes:
- This is a straight port intended for demonstration; some concurrency and UI differences exist between C++ and Java.
- If you want to add packages, move sources into package directories and update `compile_java.bat` accordingly.
