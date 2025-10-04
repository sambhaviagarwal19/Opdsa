// Sorting.h
// Header file for Sorting Algorithm Visualizer and Comparison

#ifndef SORTING_H
#define SORTING_H

#include <vector>
#include <string>
#include <chrono>

using namespace std;

// Structure to hold sorting results
struct SortResult {
    string algorithmName;
    long long comparisons;
    long long swaps;
    double timeMs;
};

class SortingVisualizer {
private:
    vector<int> data;
    long long comparisons;
    long long swaps;
    
    // Helper functions
    void resetCounters();
    void displayArray(const vector<int>& arr, int highlight1 = -1, int highlight2 = -1);
    
    // Sorting algorithms
    void bubbleSort(vector<int>& arr, bool visualize);
    void selectionSort(vector<int>& arr, bool visualize);
    void insertionSort(vector<int>& arr, bool visualize);
    void merge(vector<int>& arr, int left, int mid, int right);
    void mergeSortHelper(vector<int>& arr, int left, int right, bool visualize);
    void mergeSort(vector<int>& arr, bool visualize);
    int partition(vector<int>& arr, int low, int high);
    void quickSortHelper(vector<int>& arr, int low, int high, bool visualize);
    void quickSort(vector<int>& arr, bool visualize);
    
public:
    SortingVisualizer();
    
    // Generate random data
    void generateRandomData(int size, int maxValue = 100);
    
    // Run single algorithm with visualization
    SortResult runAlgorithm(string algorithm, bool visualize = false);
    
    // Compare all algorithms
    void compareAllAlgorithms();
    
    // Main menu
    static void showMenu();
};

#endif // SORTING_H
