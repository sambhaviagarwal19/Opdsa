import java.util.*;

public class Main {
    public static List<Process> getCustomProcesses(Scanner sc) {
        System.out.print("\nEnter number of processes: "); int n = sc.nextInt();
        if (n <= 0) { System.out.println("Invalid number of processes. Using default."); return Collections.emptyList(); }
        List<Process> processes = new ArrayList<>();
        System.out.println("\nEnter process details:\nFormat: Arrival_Time Burst_Time Priority\n(Priority: lower number = higher priority)\n");
        for (int i = 0; i < n; i++) {
            System.out.print("Process " + (i+1) + ": "); int arrival = sc.nextInt(); int burst = sc.nextInt(); int priority = sc.nextInt();
            if (arrival < 0 || burst <= 0) { System.out.println("Invalid input! Arrival must be >=0 and Burst>0"); i--; continue; }
            processes.add(new Process(i+1, arrival, burst, priority));
        }
        System.out.println("\n>> " + n + " processes added successfully!\n");
        return processes;
    }

    public static void displaySampleProcesses(List<Process> processes) {
        System.out.println("\n>> Current Processes in System:");
        System.out.println("+-----+----------+------------+----------+");
        System.out.println("| PID | Arrival  | Burst Time | Priority |");
        System.out.println("+-----+----------+------------+----------+");
        for (Process p : processes) System.out.printf("| %3d |    %2d    |     %2d     |    %2d    |\n", p.pid, p.arrivalTime, p.burstTime, p.priority);
        System.out.println("+-----+----------+------------+----------+\n");
    }

    public static void runCPUScheduling(Scanner sc) {
        List<Process> currentProcesses = new ArrayList<>();
        currentProcesses.add(new Process(1,0,5,2)); currentProcesses.add(new Process(2,1,3,1)); currentProcesses.add(new Process(3,2,8,3)); currentProcesses.add(new Process(4,3,6,2));
        System.out.println("\n>> Loaded default sample processes for CPU scheduling."); displaySampleProcesses(currentProcesses);
        Scheduler scheduler = new Scheduler();
        while (true) {
            System.out.println("===============================================================");
            System.out.println("                  CPU SCHEDULING MENU                          ");
            System.out.println("===============================================================");
            System.out.println("  1. First Come First Serve (FCFS)                             ");
            System.out.println("  2. Shortest Job First (SJF)                                  ");
            System.out.println("  3. Round Robin (RR)                                          ");
            System.out.println("  4. Priority Scheduling                                       ");
            System.out.println("  5. Input Custom Processes                                    ");
            System.out.println("  6. Back to Main Menu                                         ");
            System.out.println("===============================================================");
            System.out.print("\nEnter your choice: "); int choice = sc.nextInt();
            if (choice == 6) break;
            if (choice == 5) { List<Process> np = getCustomProcesses(sc); if (!np.isEmpty()) { currentProcesses = np; displaySampleProcesses(currentProcesses); } System.out.print("\nPress Enter to continue..."); try { System.in.read(); } catch (Exception e) {} System.out.println(); continue; }
            if (choice < 1 || choice > 6) { System.out.println("\n>> Invalid choice! Please enter a number between 1 and 6."); System.out.print("\nPress Enter to continue..."); try { System.in.read(); } catch (Exception e) {} System.out.println(); continue; }
            scheduler.setProcesses(currentProcesses);
            switch (choice) {
                case 1: scheduler.FCFS(); break;
                case 2: scheduler.SJF(); break;
                case 3: System.out.print("\nEnter Time Quantum for Round Robin: "); int quantum = sc.nextInt(); if (quantum <= 0) { System.out.println("Invalid time quantum! Using default value of 2."); quantum = 2; } scheduler.RoundRobin(quantum); break;
                case 4: scheduler.PriorityScheduling(); break;
            }
            System.out.print("\nPress Enter to continue..."); try { System.in.read(); } catch (Exception e) {} System.out.println();
        }
    }

    public static void displayMainMenu() {
        System.out.println();
        System.out.println("===================================================================");
        System.out.println("                                                                   ");
        System.out.println("         OPERATING SYSTEM & ALGORITHM SIMULATOR SUITE              ");
        System.out.println("                    By: Rishabh Paliwal                            ");
        System.out.println("                                                                   ");
        System.out.println("===================================================================\n");
        System.out.println("===============================================================");
        System.out.println("                      MAIN MENU                                ");
        System.out.println("===============================================================");
        System.out.println("  1. CPU Scheduling Algorithms                                 ");
        System.out.println("  2. Multithreading Performance Demo                           ");
        System.out.println("  3. Sorting Algorithm Visualizer                              ");
        System.out.println("  4. Dijkstra's Shortest Path Algorithm                        ");
        System.out.println("  5. Exit                                                      ");
        System.out.println("===============================================================\n");
    }

    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        while (true) {
            displayMainMenu(); System.out.print("Enter your choice: "); int choice = sc.nextInt();
            if (choice == 5) { System.out.println("\n===============================================================\n  Thank you for using Algorithm Simulator Suite!\n===============================================================\n"); break; }
            switch (choice) {
                case 1: runCPUScheduling(sc); break;
                case 2: MultithreadingDemo.runDemo(); System.out.print("\nPress Enter to continue..."); try { System.in.read(); } catch (Exception e) {} break;
                case 3: SortingVisualizer.showMenu(); break;
                case 4: Graph.showMenu(); break;
                default: System.out.println("\n>> Invalid choice! Please enter a number between 1 and 5."); System.out.print("\nPress Enter to continue..."); try { System.in.read(); } catch (Exception e) {}
            }
            System.out.println();
        }
        sc.close();
    }
}
