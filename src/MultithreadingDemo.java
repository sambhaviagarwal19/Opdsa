import java.util.*;

public class MultithreadingDemo {
    private static long sumOfSquares(long start, long end) {
        long sum = 0; for (long i = start; i <= end; i++) sum += i*i; return sum;
    }

    private static long singleThreadExecution(long n) { return sumOfSquares(1, n); }

    private static long multiThreadExecution(long n, int numThreads) {
        Thread[] threads = new Thread[numThreads];
        long[] results = new long[numThreads];
        long chunkSize = n / numThreads;
        for (int i = 0; i < numThreads; i++) {
            final int idx = i; final long start = i*chunkSize + 1; final long end = (i == numThreads-1) ? n : (i+1)*chunkSize;
            threads[i] = new Thread(() -> { results[idx] = sumOfSquares(start, end); });
            threads[i].start();
        }
        for (int i = 0; i < numThreads; i++) {
            try { threads[i].join(); } catch (InterruptedException e) { e.printStackTrace(); }
        }
        long total = 0; for (long r : results) total += r; return total;
    }

    public static void comparePerformance(long n, int numThreads) {
        System.out.println("\n>> Testing with N = " + n + " (calculating sum of squares from 1 to " + n + ")\n");
        System.out.println(">> Running SINGLE-THREADED execution..."); long t1 = System.nanoTime(); long r1 = singleThreadExecution(n); long t2 = System.nanoTime(); long d1 = (t2 - t1)/1_000_000;
        System.out.println("   Result: " + r1); System.out.println("   Time taken: " + d1 + " ms\n");
        System.out.println(">> Running MULTI-THREADED execution (" + numThreads + " threads)..."); long s1 = System.nanoTime(); long r2 = multiThreadExecution(n, numThreads); long s2 = System.nanoTime(); long d2 = (s2 - s1)/1_000_000;
        System.out.println("   Result: " + r2); System.out.println("   Time taken: " + d2 + " ms\n");
        double speedup = d2 == 0 ? 0 : (double)d1 / d2;
        System.out.println("================================================================");
        System.out.println("                    PERFORMANCE COMPARISON                      ");
        System.out.println("================================================================");
        System.out.println("Single-threaded time: " + d1 + " ms"); System.out.println("Multi-threaded time:  " + d2 + " ms");
        System.out.println("----------------------------------------------------------------");
        System.out.println("Speedup: " + String.format("%.2f", speedup) + "x faster");
        System.out.println("Efficiency: " + String.format("%.1f", (speedup / numThreads * 100)) + "%");
        System.out.println("================================================================\n");
        if (speedup > 1.5) System.out.println(">> Excellent! Multithreading provided significant performance improvement!");
        else if (speedup > 1.0) System.out.println(">> Good! Multithreading provided some performance improvement.");
        else System.out.println(">> Note: For small workloads, thread overhead may reduce benefits.");
    }

    public static void runDemo() {
        System.out.println("\n================================================================");
        System.out.println("           MULTITHREADING PERFORMANCE DEMONSTRATION             ");
        System.out.println("================================================================\n");
        System.out.println("This demo calculates the sum of squares from 1 to N and compares single-threaded vs multi-threaded performance.\n");
        Scanner sc = new Scanner(System.in);
        System.out.println("Choose workload size:\n  1. Small  (N = 10,000,000)\n  2. Medium (N = 50,000,000)\n  3. Large  (N = 100,000,000)\n  4. Custom\n\nEnter choice: ");
        int choice = sc.nextInt(); long n;
        switch (choice) { case 1: n = 10_000_000L; break; case 2: n = 50_000_000L; break; case 3: n = 100_000_000L; break; default: System.out.print("Enter N: "); n = sc.nextLong(); }
        int numThreads = Runtime.getRuntime().availableProcessors(); if (numThreads == 0) numThreads = 4;
        System.out.println("\n>> System has " + numThreads + " hardware threads available.\n");
        comparePerformance(n, numThreads);
    }
}
