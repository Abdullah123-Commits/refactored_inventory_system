#ifndef BENCHMARK_H
#define BENCHMARK_H

#include <string>
#include <vector>
#include <chrono>
#include "Item.h"
#include "Sorting.h"

class Benchmark {
private:
    struct AlgorithmResult {
        std::string name;
        double timeMillis;
        bool correct;
    };
    
    Item* testData;
    Item* backupData;
    int dataSize;
    
    bool verifySort(Item arr[], int n, bool byRevenue);
    void restoreData();
    
public:
    Benchmark(Item* data, int size);
    ~Benchmark();
    
    AlgorithmResult runAlgorithm(const std::string& algoName, bool byRevenue = false);
    void runAllBenchmarks(bool byRevenue = false);
    void generateBarChart(bool byRevenue = false);
};

#endif // BENCHMARK_H
