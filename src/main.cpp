#include <iostream>
#include "Admin.h"
#include "Inventory.h"
#include "Utility.h"

using namespace std;

int main() {
    Inventory inventory;
    Admin admin;
    int choice;
    bool running = true;
    
    // Login system
    string username, password;
    cout << "=== LOGIN ===\n";
    cout << "Username: ";
    cin >> username;
    cout << "Password: ";
    cin >> password;
    
    if (!admin.login(username, password)) {
        return 0;
    }
    
    while (running && admin.isLoggedIn()) {
        displayMenu();
        cin >> choice;
        
        switch (choice) {
            case 1: {
                Item newItem = createItemFromInput();
                inventory.addItem(newItem);
                break;
            }
            case 2: {
                int id;
                cout << "Enter Item ID to remove: ";
                cin >> id;
                inventory.removeItem(id);
                break;
            }
            case 3: {
                int id, quantity;
                cout << "Enter Item ID to sell: ";
                cin >> id;
                cout << "Enter quantity to sell: ";
                cin >> quantity;
                inventory.sellItem(id, quantity);
                break;
            }
            case 4: {
                int id, quantity;
                cout << "Enter Item ID to restock: ";
                cin >> id;
                cout << "Enter quantity to restock: ";
                cin >> quantity;
                inventory.restockItem(id, quantity);
                break;
            }
            case 5: {
                int id;
                cout << "Enter Item ID to search(Positive Key): ";
                cin >> id;
                Item* foundItem = inventory.searchItem(id);
                if (foundItem != nullptr) {
                    cout << "Item found:\n";
                    foundItem->display();
                } else {
                    cout << "Item not found!\n";
                }
                break;
            }
            case 6: {
                inventory.displayAllItems();
                break;
            }
            case 7: {
                inventory.generateSalesReport();
                break;
            }
            case 8: {
                inventory.undo();
                break;
            }
            case 9: {
                inventory.saveToFile("inventory.dat");
                break;
            }
            case 10: {
                inventory.loadFromFile("inventory.dat");
                break;
            }
            case 11: {
                admin.logout();
                break;
            }
            case 12: {
                system("clear");  // Linux/Mac
                // For Windows: system("cls");
                break;
            }
            case 13: {  // Run Performance Benchmark
                if (inventory.getSize() == 0) {
                    cout << "Inventory is empty! Load data from file first.\n";
                    cout << "Use option 10 to load 'inventory.dat'\n";
                    break;
                }
                
                int size = inventory.getSize();
                cout << "\n=== PERFORMANCE BENCHMARKING ===\n";
                cout << "Dataset size: " << size << " items\n\n";
                
                cout << "1. Benchmark Sorting by Sold Count\n";
                cout << "2. Benchmark Sorting by Revenue\n";
                cout << "3. Run All Benchmarks with Charts\n";
                cout << "Enter choice: ";
                
                int benchChoice;
                cin >> benchChoice;
                
                // Get data copy for benchmarking
                Item* testData = inventory.getDataCopyForBenchmark();
                Benchmark benchmark(testData, size);
                
                switch(benchChoice) {
                    case 1:
                        benchmark.runAllBenchmarks(false);  // By sold count
                        break;
                    case 2:
                        benchmark.runAllBenchmarks(true);   // By revenue
                        break;
                    case 3:
                        benchmark.runAllBenchmarks(false);
                        benchmark.generateBarChart(false);
                        
                        cout << "\n\n";
                        benchmark.runAllBenchmarks(true);
                        benchmark.generateBarChart(true);
                        break;
                    default:
                        cout << "Invalid choice!\n";
                }
                
                delete[] testData;  // Clean up
                break;
            }
            case 14: {  // Generate Performance Report
                if (inventory.getSize() == 0) {
                    cout << "Inventory is empty! Load data from file first.\n";
                    cout << "Use option 10 to load 'inventory.dat'\n";
                    break;
                }
                generatePerformanceReport(inventory);
                break;
            }
            case 0: {
                running = false;
                cout << "Thank you for using Inventory Management System!\n";
                break;
            }
            default: {
                cout << "Invalid choice! Please try again.\n";
                break;
            }
        } 
    }
    
    return 0;
}
