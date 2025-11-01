import java.util.*;
import java.text.DecimalFormat;

public class Scheduler {
    private List<Process> processes = new ArrayList<>();
    private List<Utils.GanttEntry> ganttChart = new ArrayList<>();

    public Scheduler() {}

    public void setProcesses(List<Process> procs) {
        this.processes = new ArrayList<>(procs);
        this.ganttChart.clear();
        for (Process p : this.processes) p.reset();
    }

    public List<Process> getProcesses() { return new ArrayList<>(processes); }

    private void calculateMetrics() {
        for (Process p : processes) {
            p.turnaroundTime = p.completionTime - p.arrivalTime;
            p.waitingTime = p.turnaroundTime - p.burstTime;
        }
    }

    private void displayGanttChart() {
        System.out.println("\n==============================================================");
        System.out.println("                      GANTT CHART                             ");
        System.out.println("==============================================================\n");
        if (ganttChart.isEmpty()) { System.out.println("  No processes to display."); return; }

        System.out.print("  ");
        for (Utils.GanttEntry e : ganttChart) System.out.print("+----+");
        System.out.println();

        System.out.print("  ");
        for (Utils.GanttEntry e : ganttChart) System.out.printf("| P%02d |", e.pid);
        System.out.println();

        System.out.print("  ");
        for (Utils.GanttEntry e : ganttChart) System.out.print("+----+");
        System.out.println();

        System.out.print("  ");
        System.out.print(ganttChart.get(0).startTime);
        for (Utils.GanttEntry e : ganttChart) {
            int spaces = 6 - String.valueOf(e.endTime).length();
            for (int i = 0; i < spaces; i++) System.out.print(" ");
            System.out.print(e.endTime);
        }
        System.out.println("\n");
    }

    private void displayMetrics() {
        System.out.println("========================================================================");
        System.out.println("                        PROCESS METRICS                                 ");
        System.out.println("+-----+----------+------------+----------+-----------+-----------------+");
        System.out.println("| PID | Arrival  | Burst Time | Complete | Turnaround|  Waiting Time   |");
        System.out.println("+-----+----------+------------+----------+-----------+-----------------+");

        double avgTurn = 0, avgWait = 0;
        for (Process p : processes) {
            System.out.printf("| %3d |    %2d    |     %2d     |    %2d    |     %2d    |       %2d        |\n",
                    p.pid, p.arrivalTime, p.burstTime, p.completionTime, p.turnaroundTime, p.waitingTime);
            avgTurn += p.turnaroundTime; avgWait += p.waitingTime;
        }
        avgTurn /= processes.size(); avgWait /= processes.size();
        System.out.println("+-----+----------+------------+----------+-----------+-----------------+");
        DecimalFormat df = new DecimalFormat("0.00");
        System.out.println("\n>> AVERAGE TURNAROUND TIME: " + df.format(avgTurn) + " units");
        System.out.println(">> AVERAGE WAITING TIME: " + df.format(avgWait) + " units\n");
    }

    private void resetProcesses() {
        for (Process p : processes) p.reset();
    }

    public void FCFS() {
        System.out.println("\n>> Running FIRST COME FIRST SERVE (FCFS) Scheduling...");
        resetProcesses(); ganttChart.clear();
        processes.sort(Comparator.comparingInt(a -> a.arrivalTime));
        int currentTime = 0;
        for (Process p : processes) {
            if (currentTime < p.arrivalTime) currentTime = p.arrivalTime;
            ganttChart.add(new Utils.GanttEntry(p.pid, currentTime, currentTime + p.burstTime));
            currentTime += p.burstTime; p.completionTime = currentTime;
        }
        calculateMetrics(); displayGanttChart(); displayMetrics();
    }

    public void SJF() {
        System.out.println("\n>> Running SHORTEST JOB FIRST (SJF) Scheduling...");
        resetProcesses(); ganttChart.clear();
        int currentTime = 0, completed = 0, n = processes.size();
        boolean[] isCompleted = new boolean[n];
        while (completed < n) {
            int idx = -1, minBurst = Integer.MAX_VALUE;
            for (int i = 0; i < n; i++) {
                Process proc = processes.get(i);
                if (!isCompleted[i] && proc.arrivalTime <= currentTime) {
                    if (proc.burstTime < minBurst) { minBurst = proc.burstTime; idx = i; }
                    else if (proc.burstTime == minBurst && proc.arrivalTime < processes.get(idx).arrivalTime) idx = i;
                }
            }
            if (idx == -1) { currentTime++; continue; }
            Process p = processes.get(idx);
            ganttChart.add(new Utils.GanttEntry(p.pid, currentTime, currentTime + p.burstTime));
            currentTime += p.burstTime; p.completionTime = currentTime; isCompleted[idx] = true; completed++;
        }
        calculateMetrics(); displayGanttChart(); displayMetrics();
    }

    public void RoundRobin(int timeQuantum) {
        System.out.println("\n>> Running ROUND ROBIN Scheduling (Time Quantum = " + timeQuantum + ")...");
        resetProcesses(); ganttChart.clear();
        Queue<Integer> readyQueue = new LinkedList<>();
        int currentTime = 0, completed = 0, n = processes.size();
        boolean[] inQueue = new boolean[n];
        // sort by arrival
        processes.sort(Comparator.comparingInt(a -> a.arrivalTime));
        readyQueue.add(0); inQueue[0] = true;
        while (completed < n) {
            if (readyQueue.isEmpty()) {
                currentTime++;
                for (int i = 0; i < n; i++) {
                    if (!inQueue[i] && processes.get(i).arrivalTime <= currentTime && processes.get(i).remainingTime > 0) {
                        readyQueue.add(i); inQueue[i] = true;
                    }
                }
                continue;
            }
            int idx = readyQueue.poll();
            Process p = processes.get(idx);
            int execTime = Math.min(timeQuantum, p.remainingTime);
            ganttChart.add(new Utils.GanttEntry(p.pid, currentTime, currentTime + execTime));
            currentTime += execTime; p.remainingTime -= execTime;
            for (int i = 0; i < n; i++) {
                if (!inQueue[i] && i != idx && processes.get(i).arrivalTime <= currentTime && processes.get(i).remainingTime > 0) {
                    readyQueue.add(i); inQueue[i] = true;
                }
            }
            if (p.remainingTime == 0) { p.completionTime = currentTime; completed++; inQueue[idx] = false; }
            else { readyQueue.add(idx); }
        }
        calculateMetrics(); displayGanttChart(); displayMetrics();
    }

    public void PriorityScheduling() {
        System.out.println("\n>> Running PRIORITY Scheduling (Lower number = Higher priority)...");
        resetProcesses(); ganttChart.clear();
        int currentTime = 0, completed = 0, n = processes.size();
        boolean[] isCompleted = new boolean[n];
        while (completed < n) {
            int idx = -1, highestPriority = Integer.MAX_VALUE;
            for (int i = 0; i < n; i++) {
                Process proc = processes.get(i);
                if (!isCompleted[i] && proc.arrivalTime <= currentTime) {
                    if (proc.priority < highestPriority) { highestPriority = proc.priority; idx = i; }
                    else if (proc.priority == highestPriority && proc.arrivalTime < processes.get(idx).arrivalTime) idx = i;
                }
            }
            if (idx == -1) { currentTime++; continue; }
            Process p = processes.get(idx);
            ganttChart.add(new Utils.GanttEntry(p.pid, currentTime, currentTime + p.burstTime));
            currentTime += p.burstTime; p.completionTime = currentTime; isCompleted[idx] = true; completed++;
        }
        calculateMetrics(); displayGanttChart(); displayMetrics();
    }
}
