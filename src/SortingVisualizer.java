import java.util.*;
import java.util.concurrent.ThreadLocalRandom;

public class SortingVisualizer {
    private List<Integer> data = new ArrayList<>();
    private long comparisons = 0;
    private long swaps = 0;

    public static class SortResult {
        public String algorithmName;
        public long comparisons;
        public long swaps;
        public double timeMs;
    }

    public SortingVisualizer() { comparisons = 0; swaps = 0; }

    public void generateRandomData(int size, int maxValue) {
        data.clear();
        Random rnd = ThreadLocalRandom.current();
        for (int i = 0; i < size; i++) data.add(rnd.nextInt(maxValue) + 1);
    }

    private void displayArray(List<Integer> arr, int h1, int h2) {
        System.out.print("Array: [");
        for (int i = 0; i < arr.size(); i++) {
            if (i == h1 || i == h2) System.out.print("*" + arr.get(i) + "*"); else System.out.print(arr.get(i));
            if (i < arr.size() - 1) System.out.print(" ");
        }
        System.out.println("]");
    }

    // Implementations
    public void bubbleSort(List<Integer> arr, boolean visualize) {
        int n = arr.size();
        for (int i = 0; i < n - 1; i++) {
            for (int j = 0; j < n - i - 1; j++) {
                comparisons++;
                if (arr.get(j) > arr.get(j+1)) {
                    Collections.swap(arr, j, j+1); swaps++;
                    if (visualize && arr.size() <= 20) { displayArray(arr, j, j+1); try { Thread.sleep(100); } catch (InterruptedException e) {} }
                }
            }
        }
    }

    public void selectionSort(List<Integer> arr, boolean visualize) {
        int n = arr.size();
        for (int i = 0; i < n - 1; i++) {
            int minIdx = i;
            for (int j = i+1; j < n; j++) { comparisons++; if (arr.get(j) < arr.get(minIdx)) minIdx = j; }
            if (minIdx != i) { Collections.swap(arr, i, minIdx); swaps++; if (visualize && arr.size() <= 20) { displayArray(arr, i, minIdx); try { Thread.sleep(100); } catch (InterruptedException e) {} } }
        }
    }

    public void insertionSort(List<Integer> arr, boolean visualize) {
        int n = arr.size();
        for (int i = 1; i < n; i++) {
            int key = arr.get(i); int j = i - 1;
            while (j >= 0) {
                comparisons++;
                if (arr.get(j) > key) { arr.set(j+1, arr.get(j)); swaps++; j--; }
                else break;
            }
            arr.set(j+1, key);
            if (visualize && arr.size() <= 20) { displayArray(arr, j+1, i); try { Thread.sleep(100); } catch (InterruptedException e) {} }
        }
    }

    // Merge & Quick simplified
    private void merge(List<Integer> arr, int l, int m, int r) {
        List<Integer> L = new ArrayList<>(arr.subList(l, m+1));
        List<Integer> R = new ArrayList<>(arr.subList(m+1, r+1));
        int i = 0, j = 0, k = l;
        while (i < L.size() && j < R.size()) {
            comparisons++;
            if (L.get(i) <= R.get(j)) { arr.set(k++, L.get(i++)); }
            else { arr.set(k++, R.get(j++)); }
            swaps++;
        }
        while (i < L.size()) { arr.set(k++, L.get(i++)); swaps++; }
        while (j < R.size()) { arr.set(k++, R.get(j++)); swaps++; }
    }

    private void mergeSortHelper(List<Integer> arr, int l, int r, boolean vis) {
        if (l < r) {
            int m = l + (r - l)/2;
            mergeSortHelper(arr, l, m, vis); mergeSortHelper(arr, m+1, r, vis); merge(arr, l, m, r);
        }
    }

    public void mergeSort(List<Integer> arr, boolean visualize) { mergeSortHelper(arr, 0, arr.size()-1, visualize); }

    private int partition(List<Integer> arr, int low, int high) {
        int pivot = arr.get(high); int i = low - 1;
        for (int j = low; j < high; j++) {
            comparisons++;
            if (arr.get(j) < pivot) { i++; Collections.swap(arr, i, j); swaps++; }
        }
        Collections.swap(arr, i+1, high); swaps++; return i+1;
    }

    private void quickSortHelper(List<Integer> arr, int low, int high, boolean vis) {
        if (low < high) {
            int pi = partition(arr, low, high);
            quickSortHelper(arr, low, pi-1, vis); quickSortHelper(arr, pi+1, high, vis);
        }
    }

    public void quickSort(List<Integer> arr, boolean visualize) { quickSortHelper(arr, 0, arr.size()-1, visualize); }

    public SortResult runAlgorithm(String algorithm, boolean visualize) {
        List<Integer> arr = new ArrayList<>(data);
        comparisons = 0; swaps = 0;
        long start = System.nanoTime();
        switch (algorithm) {
            case "Bubble Sort": bubbleSort(arr, visualize); break;
            case "Selection Sort": selectionSort(arr, visualize); break;
            case "Insertion Sort": insertionSort(arr, visualize); break;
            case "Merge Sort": mergeSort(arr, visualize); break;
            case "Quick Sort": quickSort(arr, visualize); break;
        }
        long end = System.nanoTime();
        SortResult res = new SortResult(); res.algorithmName = algorithm; res.comparisons = comparisons; res.swaps = swaps; res.timeMs = (end - start)/1_000_000.0; return res;
    }

    public void compareAllAlgorithms() {
        System.out.println("\n================================================================");
        System.out.println("           SORTING ALGORITHMS PERFORMANCE COMPARISON            ");
        System.out.println("================================================================\n");
        Scanner sc = new Scanner(System.in);
        System.out.print("Enter array size for comparison (recommended: 1000-10000): ");
        int size = sc.nextInt(); generateRandomData(size, Math.max(1000, size));
        System.out.println("\n>> Generated " + size + " random numbers.\n>> Running all sorting algorithms...\n");
        String[] algorithms = {"Bubble Sort","Selection Sort","Insertion Sort","Merge Sort","Quick Sort"};
        List<SortResult> results = new ArrayList<>();
        for (String algo : algorithms) { System.out.println(">> Testing " + algo + "..."); results.add(runAlgorithm(algo, false)); }
        System.out.println("\n================================================================");
        System.out.printf("%-18s%15s%12s%15s\n", "Algorithm","Comparisons","Swaps","Time (ms)");
        System.out.println("----------------------------------------------------------------");
        for (SortResult r : results) System.out.printf("%-18s%15d%12d%15.3f\n", r.algorithmName, r.comparisons, r.swaps, r.timeMs);
        System.out.println("================================================================\n");
        SortResult fastest = results.stream().min(Comparator.comparingDouble(x -> x.timeMs)).orElse(null);
        if (fastest != null) System.out.println(">> Fastest Algorithm: " + fastest.algorithmName + " (" + String.format("%.3f", fastest.timeMs) + " ms)\n");
    }

    public static void showMenu() {
        SortingVisualizer vis = new SortingVisualizer();
        Scanner sc = new Scanner(System.in);
        while (true) {
            System.out.println("\n================================================================");
            System.out.println("              SORTING ALGORITHM VISUALIZER                      ");
            System.out.println("================================================================");
            System.out.println("  1. Visualize Sorting (Small Array)");
            System.out.println("  2. Compare All Algorithms (Performance)");
            System.out.println("  3. Back to Main Menu");
            System.out.println("================================================================");
            System.out.print("\nEnter choice: "); int choice = sc.nextInt(); if (choice == 3) break;
            if (choice == 1) {
                System.out.println("\n>> Generating small array (15 elements) for visualization..."); vis.generateRandomData(15, 50);
                System.out.println("\nChoose algorithm:\n  1. Bubble Sort\n  2. Selection Sort\n  3. Insertion Sort\nEnter choice: "); int ac = sc.nextInt(); String algorithm = null;
                if (ac == 1) algorithm = "Bubble Sort"; else if (ac == 2) algorithm = "Selection Sort"; else if (ac == 3) algorithm = "Insertion Sort"; else { System.out.println("Invalid choice!"); continue; }
                System.out.println("\n>> Running " + algorithm + " with visualization...\n"); SortResult r = vis.runAlgorithm(algorithm, true);
                System.out.println("\n>> Sorting complete!\n   Comparisons: " + r.comparisons + "\n   Swaps: " + r.swaps + "\n   Time: " + String.format("%.3f", r.timeMs) + " ms\n");
            } else if (choice == 2) vis.compareAllAlgorithms(); else System.out.println("Invalid choice!");
            System.out.print("\nPress Enter to continue..."); try { System.in.read(); } catch (Exception e) {}
        }
    }
}
