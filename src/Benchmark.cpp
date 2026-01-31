#include "Benchmark.h"
#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdio>

using namespace std;

Benchmark::Benchmark(Item* data, int size) {
    dataSize = size;
    testData = data;
    backupData = new Item[dataSize];
    // Create backup
    for (int i = 0; i < dataSize; i++) {
        backupData[i] = data[i];
    }
}

Benchmark::~Benchmark() {
    delete[] backupData;
}

bool Benchmark::verifySort(Item arr[], int n, bool byRevenue) {
    for (int i = 0; i < n - 1; i++) {
        double val1 = byRevenue ? arr[i].getRevenue() : arr[i].getSoldCount();
        double val2 = byRevenue ? arr[i + 1].getRevenue() : arr[i + 1].getSoldCount();
        if (val1 < val2) return false;
    }
    return true;
}

void Benchmark::restoreData() {
    for (int i = 0; i < dataSize; i++) {
        testData[i] = backupData[i];
    }
}

Benchmark::AlgorithmResult Benchmark::runAlgorithm(const std::string& algoName, bool byRevenue) {
    AlgorithmResult result;
    result.name = algoName;
    
    // Restore original data
    restoreData();
    
    // Start timer
    auto start = chrono::high_resolution_clock::now();
    
    // Run algorithm
    if (algoName == "Bubble Sort") {
        bubbleSort(testData, dataSize, byRevenue);
    } else if (algoName == "Insertion Sort") {
        insertionSort(testData, dataSize, byRevenue);
    } else if (algoName == "Selection Sort") {
        selectionSort(testData, dataSize, byRevenue);
    } else if (algoName == "Merge Sort") {
        mergeSort(testData, 0, dataSize - 1, byRevenue);
    } else if (algoName == "Heap Sort") {
        heapSort(testData, dataSize, byRevenue);
    } else if (algoName == "Quick Sort") {
        quickSort(testData, 0, dataSize - 1, byRevenue);
    }
    
    // Stop timer
    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
    
    result.timeMillis = duration.count() / 1000.0;  // Convert to milliseconds
    result.correct = verifySort(testData, dataSize, byRevenue);
    
    return result;
}

void Benchmark::runAllBenchmarks(bool byRevenue) {
    cout << "\n=== PERFORMANCE BENCHMARK (" << dataSize << " items) ===\n";
    cout << "Sorting by: " << (byRevenue ? "Revenue" : "Sold Count") << endl;
    cout << "--------------------------------------------------\n";
    
    vector<string> algorithms = {
        "Bubble Sort",
        "Selection Sort", 
        "Insertion Sort",
        "Merge Sort",
        "Heap Sort",
        "Quick Sort"
    };
    
    vector<AlgorithmResult> results;
    
    for (const auto& algo : algorithms) {
        AlgorithmResult result = runAlgorithm(algo, byRevenue);
        results.push_back(result);
        
        cout << algo << ": ";
        cout << result.timeMillis << " ms";
        cout << " [" << (result.correct ? " CORRECT" : " INCORRECT") << "]\n";
    }
    
    // Find fastest
    double minTime = results[0].timeMillis;
    string fastest = results[0].name;
    for (int i = 1; i < results.size(); i++) {
        if (results[i].timeMillis < minTime && results[i].correct) {
            minTime = results[i].timeMillis;
            fastest = results[i].name;
        }
    }
    
    cout << "\n--------------------------------------------------\n";
    cout << "FASTEST ALGORITHM: " << fastest << " (" << minTime << " ms)\n";
    cout << "RECOMMENDED FOR SYSTEM: " << fastest << endl;
    
    // Display performance comparison table
    cout << "\n=== PERFORMANCE COMPARISON TABLE ===\n";
    cout << "Algorithm           Time (ms)   Relative Speed\n";
    cout << "----------------------------------------\n";
    
    for (const auto& result : results) {
        double relative = result.timeMillis / minTime;
        printf("%-18s %8.2f ms %12.1fx\n", 
               result.name.c_str(), 
               result.timeMillis, 
               relative);
    }
}

void Benchmark::generateBarChart(bool byRevenue) {
    cout << "\n=== PERFORMANCE BAR CHART ===\n";
    cout << "█ = 100 ms\n\n";
    
    vector<string> algorithms = {
        "Bubble Sort",
        "Selection Sort", 
        "Insertion Sort",
        "Merge Sort",
        "Heap Sort",
        "Quick Sort"
    };
    
    vector<double> times;
    for (const auto& algo : algorithms) {
        AlgorithmResult result = runAlgorithm(algo, byRevenue);
        times.push_back(result.timeMillis);
    }
    
    // Find max for scaling
    double maxTime = 0;
    for (double t : times) if (t > maxTime) maxTime = t;
    
    for (int i = 0; i < algorithms.size(); i++) {
        cout << algorithms[i] << ": ";
        int bars = (int)((times[i] / maxTime) * 50);  // Scale to 50 chars
        for (int j = 0; j < bars; j++) cout << "█";
        cout << " " << times[i] << " ms\n";
    }
}
