import java.util.Objects;

public class Process {
    public int pid;
    public int arrivalTime;
    public int burstTime;
    public int priority;
    public int remainingTime;

    public int completionTime;
    public int turnaroundTime;
    public int waitingTime;
    public int responseTime;
    public boolean hasStarted;

    public Process(int id, int arrival, int burst, int prior) {
        this.pid = id;
        this.arrivalTime = arrival;
        this.burstTime = burst;
        this.priority = prior;
        this.remainingTime = burst;
        this.completionTime = 0;
        this.turnaroundTime = 0;
        this.waitingTime = 0;
        this.responseTime = -1;
        this.hasStarted = false;
    }

    public void reset() {
        this.remainingTime = this.burstTime;
        this.completionTime = 0;
        this.turnaroundTime = 0;
        this.waitingTime = 0;
        this.responseTime = -1;
        this.hasStarted = false;
    }

    @Override
    public String toString() {
        return String.format("PID=%d, arrival=%d, burst=%d, priority=%d", pid, arrivalTime, burstTime, priority);
    }
}
