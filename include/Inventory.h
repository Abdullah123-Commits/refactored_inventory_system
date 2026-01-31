#ifndef INVENTORY_H
#define INVENTORY_H

#include <string>
#include "Item.h"
#include "HashTable.h"
#include "Stack.h"
#include "Sorting.h"

class Inventory {
private:
    Item* items;
    int capacity;
    int size;
    HashTable* hashTable;
    Stack<Item> undoStack;
    
    void resize();
    
public:
    Inventory(int initialCapacity = 50);
    ~Inventory();
    
    // Benchmark access
    Item* getDataCopyForBenchmark();
    Item* getDataPointerForBenchmark();
    
    // Core inventory operations
    void addItem(const Item& item);
    bool removeItem(int id);
    bool sellItem(int id, int quantity);
    void restockItem(int id, int quantity);
    void undo();
    
    // Search and display operations
    Item* searchItem(int id);
    void displayAllItems();
    
    // Report generation
    void generateSalesReport();
    
    // File handling
    void saveToFile(const std::string& filename);
    void loadFromFile(const std::string& filename);
    
    int getSize() const;
};

#endif // INVENTORY_H
