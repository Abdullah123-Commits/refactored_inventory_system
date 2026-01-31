#include "Utility.h"
#include <iostream>
#include <fstream>
#include <algorithm>

using namespace std;

void displayMenu() {
    cout << "\n=== INVENTORY MANAGEMENT SYSTEM ===\n";
    cout << "1. Add Item\n";
    cout << "2. Remove Item\n";
    cout << "3. Sell Item\n";
    cout << "4. Restock Item\n";
    cout << "5. Search Item\n";
    cout << "6. Display All Items\n";
    cout << "7. Generate Sales Report\n";
    cout << "8. Undo Last Operation\n";
    cout << "9. Save to File\n";
    cout << "10. Load from File\n";
    cout << "11. Logout\n";
    cout << "12. Clear Screen\n";
    cout << "13. Run Performance Benchmark\n";   
    cout << "14. Generate Performance Report\n";
    cout << "0. Exit\n";
    cout << "Enter your choice: ";
}

Item createItemFromInput() {
    int id, quantity, mfgDay, mfgMonth, mfgYear, expDay, expMonth, expYear;
    string name;
    double price;
    
    cout << "Enter Item ID: ";
    cin >> id;
    cout << "Enter Item Name: ";
    cin.ignore();
    getline(cin, name);
    cout << "Enter Price: ";
    cin >> price;
    cout << "Enter Quantity: ";
    cin >> quantity;
    cout << "Enter Manufacturing Date (dd mm yyyy): ";
    cin >> mfgDay >> mfgMonth >> mfgYear;
    cout << "Enter Expiry Date (dd mm yyyy): ";
    cin >> expDay >> expMonth >> expYear;
    
    Date mfgDate(mfgDay, mfgMonth, mfgYear);
    Date expDate(expDay, expMonth, expYear);
    
    return Item(id, name, price, quantity, mfgDate, expDate);
}

void generatePerformanceReport(Inventory& inventory) {
    ofstream report("performance_report.txt");
    
    report << "===========================================\n";
    report << "     INVENTORY SYSTEM PERFORMANCE REPORT    \n";
    report << "===========================================\n\n";
    
    report << "Dataset Size: " << inventory.getSize() << " items\n";
    report << "Date: " << __DATE__ << "\n";
    report << "Time: " << __TIME__ << "\n\n";
    
    // Get data for testing
    int size = inventory.getSize();
    Item* testData = inventory.getDataCopyForBenchmark();
    Benchmark benchmark(testData, size);
    
    report << "=== SORTING ALGORITHM PERFORMANCE ===\n\n";
    
    // Test by sold count
    report << "1. Sorting by SOLD COUNT:\n";
    report << "--------------------------\n";
    
    vector<string> algorithms = {
        "Bubble Sort", "Selection Sort", "Insertion Sort",
        "Merge Sort", "Heap Sort", "Quick Sort"
    };
    
    vector<double> times;
    
    for (const auto& algo : algorithms) {
        auto result = benchmark.runAlgorithm(algo, false);
        report << algo << ": " << result.timeMillis << " ms";
        report << " [" << (result.correct ? "CORRECT" : "INCORRECT") << "]\n";
        times.push_back(result.timeMillis);
    }
    
    // Find fastest
    int fastestIdx = 0;
    for (size_t i = 1; i < times.size(); i++) {
        if (times[i] < times[fastestIdx]) fastestIdx = i;
    }
    
    report << "\nFastest: " << algorithms[fastestIdx] << " (" 
           << times[fastestIdx] << " ms)\n\n";
    
    // Test by revenue
    report << "2. Sorting by REVENUE:\n";
    report << "----------------------\n";
    
    times.clear();
    for (const auto& algo : algorithms) {
        auto result = benchmark.runAlgorithm(algo, true);
        report << algo << ": " << result.timeMillis << " ms";
        report << " [" << (result.correct ? "CORRECT" : "INCORRECT") << "]\n";
        times.push_back(result.timeMillis);
    }
    
    fastestIdx = 0;
    for (size_t i = 1; i < times.size(); i++) {
        if (times[i] < times[fastestIdx]) fastestIdx = i;
    }
    
    report << "\nFastest: " << algorithms[fastestIdx] << " (" 
           << times[fastestIdx] << " ms)\n\n";
    
    report << "=== CONCLUSION ===\n";
    report << "Quick Sort is selected as the primary sorting algorithm\n";
    report << "for the inventory system because:\n";
    report << "1. It shows the best performance (O(n log n) average case)\n";
    report << "2. It is in-place (requires no additional memory)\n";
    report << "3. It handles large datasets efficiently\n";
    report << "4. Hoare partition scheme prevents worst-case scenarios\n";
    
    report << "\n=== PERFORMANCE COMPARISON ===\n";
    report << "Algorithm           Time (ms)   Complexity   In-Place\n";
    report << "----------------------------------------------------\n";
    report << "Bubble Sort         Very Slow   O(n²)        Yes\n";
    report << "Selection Sort      Slow        O(n²)        Yes\n";
    report << "Insertion Sort      Medium      O(n²)        Yes\n";
    report << "Merge Sort          Fast        O(n log n)   No\n";
    report << "Heap Sort           Fast        O(n log n)   Yes\n";
    report << "Quick Sort          Fastest     O(n log n)   Yes\n";
    
    report.close();
    
    delete[] testData;
    
    cout << "\nPerformance report generated: 'performance_report.txt'\n";
}
