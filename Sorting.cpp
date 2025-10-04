// Sorting.cpp
// Implementation of Sorting Algorithms with Visualization

#include "Sorting.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <random>
#include <thread>
#include <chrono>

using namespace std;
using namespace chrono;

SortingVisualizer::SortingVisualizer() {
    comparisons = 0;
    swaps = 0;
}

void SortingVisualizer::resetCounters() {
    comparisons = 0;
    swaps = 0;
}

void SortingVisualizer::generateRandomData(int size, int maxValue) {
    data.clear();
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(1, maxValue);
    
    for (int i = 0; i < size; i++) {
        data.push_back(dis(gen));
    }
}

void SortingVisualizer::displayArray(const vector<int>& arr, int highlight1, int highlight2) {
    cout << "Array: [";
    for (size_t i = 0; i < arr.size(); i++) {
        if (i == highlight1 || i == highlight2) {
            cout << "*" << arr[i] << "*";
        } else {
            cout << arr[i];
        }
        if (i < arr.size() - 1) cout << " ";
    }
    cout << "]\n";
}

// Bubble Sort
void SortingVisualizer::bubbleSort(vector<int>& arr, bool visualize) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swaps++;
                if (visualize && arr.size() <= 20) {
                    displayArray(arr, j, j + 1);
                    this_thread::sleep_for(milliseconds(100));
                }
            }
        }
    }
}

// Selection Sort
void SortingVisualizer::selectionSort(vector<int>& arr, bool visualize) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            comparisons++;
            if (arr[j] < arr[minIdx]) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            swap(arr[i], arr[minIdx]);
            swaps++;
            if (visualize && arr.size() <= 20) {
                displayArray(arr, i, minIdx);
                this_thread::sleep_for(milliseconds(100));
            }
        }
    }
}

// Insertion Sort
void SortingVisualizer::insertionSort(vector<int>& arr, bool visualize) {
    int n = arr.size();
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0) {
            comparisons++;
            if (arr[j] > key) {
                arr[j + 1] = arr[j];
                swaps++;
                j--;
            } else {
                break;
            }
        }
        arr[j + 1] = key;
        if (visualize && arr.size() <= 20) {
            displayArray(arr, j + 1, i);
            this_thread::sleep_for(milliseconds(100));
        }
    }
}

// Merge Sort Helper
void SortingVisualizer::merge(vector<int>& arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    
    vector<int> L(n1), R(n2);
    
    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];
    
    int i = 0, j = 0, k = left;
    
    while (i < n1 && j < n2) {
        comparisons++;
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        swaps++;
        k++;
    }
    
    while (i < n1) {
        arr[k] = L[i];
        swaps++;
        i++;
        k++;
    }
    
    while (j < n2) {
        arr[k] = R[j];
        swaps++;
        j++;
        k++;
    }
}

void SortingVisualizer::mergeSortHelper(vector<int>& arr, int left, int right, bool visualize) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSortHelper(arr, left, mid, visualize);
        mergeSortHelper(arr, mid + 1, right, visualize);
        merge(arr, left, mid, right);
    }
}

void SortingVisualizer::mergeSort(vector<int>& arr, bool visualize) {
    mergeSortHelper(arr, 0, arr.size() - 1, visualize);
}

// Quick Sort
int SortingVisualizer::partition(vector<int>& arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    
    for (int j = low; j < high; j++) {
        comparisons++;
        if (arr[j] < pivot) {
            i++;
            swap(arr[i], arr[j]);
            swaps++;
        }
    }
    swap(arr[i + 1], arr[high]);
    swaps++;
    return i + 1;
}

void SortingVisualizer::quickSortHelper(vector<int>& arr, int low, int high, bool visualize) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSortHelper(arr, low, pi - 1, visualize);
        quickSortHelper(arr, pi + 1, high, visualize);
    }
}

void SortingVisualizer::quickSort(vector<int>& arr, bool visualize) {
    quickSortHelper(arr, 0, arr.size() - 1, visualize);
}

// Run single algorithm
SortResult SortingVisualizer::runAlgorithm(string algorithm, bool visualize) {
    vector<int> arr = data;
    resetCounters();
    
    auto start = high_resolution_clock::now();
    
    if (algorithm == "Bubble Sort") {
        bubbleSort(arr, visualize);
    } else if (algorithm == "Selection Sort") {
        selectionSort(arr, visualize);
    } else if (algorithm == "Insertion Sort") {
        insertionSort(arr, visualize);
    } else if (algorithm == "Merge Sort") {
        mergeSort(arr, visualize);
    } else if (algorithm == "Quick Sort") {
        quickSort(arr, visualize);
    }
    
    auto end = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(end - start);
    
    SortResult result;
    result.algorithmName = algorithm;
    result.comparisons = comparisons;
    result.swaps = swaps;
    result.timeMs = duration.count() / 1000.0;
    
    return result;
}

// Compare all algorithms
void SortingVisualizer::compareAllAlgorithms() {
    cout << "\n================================================================\n";
    cout << "           SORTING ALGORITHMS PERFORMANCE COMPARISON            \n";
    cout << "================================================================\n\n";
    
    int size;
    cout << "Enter array size for comparison (recommended: 1000-10000): ";
    cin >> size;
    
    generateRandomData(size);
    
    cout << "\n>> Generated " << size << " random numbers.\n";
    cout << ">> Running all sorting algorithms...\n\n";
    
    vector<string> algorithms = {
        "Bubble Sort",
        "Selection Sort",
        "Insertion Sort",
        "Merge Sort",
        "Quick Sort"
    };
    
    vector<SortResult> results;
    
    for (const auto& algo : algorithms) {
        cout << ">> Testing " << algo << "...\n";
        SortResult result = runAlgorithm(algo, false);
        results.push_back(result);
    }
    
    // Display results
    cout << "\n================================================================\n";
    cout << "                         RESULTS                                \n";
    cout << "================================================================\n";
    cout << left << setw(18) << "Algorithm" 
         << right << setw(15) << "Comparisons" 
         << setw(12) << "Swaps" 
         << setw(15) << "Time (ms)" << "\n";
    cout << "----------------------------------------------------------------\n";
    
    for (const auto& result : results) {
        cout << left << setw(18) << result.algorithmName
             << right << setw(15) << result.comparisons
             << setw(12) << result.swaps
             << setw(15) << fixed << setprecision(3) << result.timeMs << "\n";
    }
    
    cout << "================================================================\n\n";
    
    // Find fastest
    auto fastest = min_element(results.begin(), results.end(),
        [](const SortResult& a, const SortResult& b) {
            return a.timeMs < b.timeMs;
        });
    
    cout << ">> Fastest Algorithm: " << fastest->algorithmName 
         << " (" << fixed << setprecision(3) << fastest->timeMs << " ms)\n\n";
}

// Show menu
void SortingVisualizer::showMenu() {
    SortingVisualizer visualizer;
    
    while (true) {
        cout << "\n================================================================\n";
        cout << "              SORTING ALGORITHM VISUALIZER                      \n";
        cout << "================================================================\n";
        cout << "  1. Visualize Sorting (Small Array)\n";
        cout << "  2. Compare All Algorithms (Performance)\n";
        cout << "  3. Back to Main Menu\n";
        cout << "================================================================\n";
        cout << "\nEnter choice: ";
        
        int choice;
        cin >> choice;
        
        if (choice == 3) break;
        
        if (choice == 1) {
            cout << "\n>> Generating small array (15 elements) for visualization...\n";
            visualizer.generateRandomData(15, 50);
            
            cout << "\nChoose algorithm:\n";
            cout << "  1. Bubble Sort\n";
            cout << "  2. Selection Sort\n";
            cout << "  3. Insertion Sort\n";
            cout << "\nEnter choice: ";
            
            int algoChoice;
            cin >> algoChoice;
            
            string algorithm;
            switch (algoChoice) {
                case 1: algorithm = "Bubble Sort"; break;
                case 2: algorithm = "Selection Sort"; break;
                case 3: algorithm = "Insertion Sort"; break;
                default: 
                    cout << "Invalid choice!\n";
                    continue;
            }
            
            cout << "\n>> Running " << algorithm << " with visualization...\n\n";
            SortResult result = visualizer.runAlgorithm(algorithm, true);
            
            cout << "\n>> Sorting complete!\n";
            cout << "   Comparisons: " << result.comparisons << "\n";
            cout << "   Swaps: " << result.swaps << "\n";
            cout << "   Time: " << fixed << setprecision(3) << result.timeMs << " ms\n";
            
        } else if (choice == 2) {
            visualizer.compareAllAlgorithms();
        } else {
            cout << "Invalid choice!\n";
        }
        
        cout << "\nPress Enter to continue...";
        cin.ignore();
        cin.get();
    }
}
