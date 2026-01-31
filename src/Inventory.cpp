#include "Inventory.h"
#include <iostream>
#include <fstream>
#include <algorithm>

using namespace std;

void Inventory::resize() {
    int newCapacity = capacity * 2;
    Item* newItems = new Item[newCapacity];
    
    for (int i = 0; i < size; i++) {
        newItems[i] = items[i];
    }
    
    delete[] items;
    items = newItems;
    capacity = newCapacity;
    
    // Rebuild hash table
    delete hashTable;
    hashTable = new HashTable(capacity * 2);
    for (int i = 0; i < size; i++) {
        hashTable->insert(items[i].getId(), &items[i]);
    }
}

Inventory::Inventory(int initialCapacity) {
    capacity = initialCapacity;
    size = 0;
    items = new Item[capacity];
    hashTable = new HashTable(capacity * 2);
}

Inventory::~Inventory() {
    delete[] items;
    delete hashTable;
}

Item* Inventory::getDataCopyForBenchmark() {
    Item* copy = new Item[size];
    for (int i = 0; i < size; i++) {
        copy[i] = items[i];
    }
    return copy;
}

Item* Inventory::getDataPointerForBenchmark() {
    return items;
}

void Inventory::addItem(const Item& item) {
    if (size >= capacity) {
        resize();
    }
    
    // Save to undo stack before adding
    Item temp; // Empty item for undo remove
    undoStack.push(temp);
    
    items[size] = item;
    hashTable->insert(item.getId(), &items[size]);
    size++;
    cout << "Item added successfully!\n";
}

bool Inventory::removeItem(int id) {
    Item* item = hashTable->search(id);
    if (item != nullptr) {
        // Save to undo stack before removing
        undoStack.push(*item);
        
        // Find index and remove
        for (int i = 0; i < size; i++) {
            if (items[i].getId() == id) {
                // CRITICAL BUG FIX: Update hash table pointers when shifting elements
                // First remove the item to be deleted
                hashTable->remove(id);
                
                // Shift elements and update their hash table pointers
                for (int j = i; j < size - 1; j++) {
                    // Remove old pointer for item being shifted
                    hashTable->remove(items[j + 1].getId());
                    
                    // Shift the element
                    items[j] = items[j + 1];
                    
                    // Insert new pointer for shifted item
                    hashTable->insert(items[j].getId(), &items[j]);
                }
                
                size--;
                cout << "Item removed successfully!\n";
                return true;
            }
        }
    }
    cout << "Item not found!\n";
    return false;
}

bool Inventory::sellItem(int id, int quantity) {
    Item* item = hashTable->search(id);
    if (item != nullptr) {
        // Save to undo stack before selling
        undoStack.push(*item);
        
        if (item->sell(quantity)) {
            cout << "Sale completed successfully!\n";
            return true;
        } else {
            cout << "Insufficient quantity!\n";
            undoStack.pop(); // Remove the saved state since sale failed
        }
    } else {
        cout << "Item not found!\n";
    }
    return false;
}

void Inventory::restockItem(int id, int quantity) {
    Item* item = hashTable->search(id);
    if (item != nullptr) {
        // Save to undo stack before restocking
        undoStack.push(*item);
        
        item->restock(quantity);
        cout << "Item restocked successfully!\n";
    } else {
        cout << "Item not found!\n";
    }
}

void Inventory::undo() {
    if (!undoStack.isEmpty()) {
        Item previousState = undoStack.pop();
        
        // Special case: If ID is 0, it means an item was just added (we need to remove it)
        if (previousState.getId() == 0) {
            if (size > 0) {
                int lastItemId = items[size - 1].getId();
                hashTable->remove(lastItemId);
                size--;
                cout << "Undo: Item removed successfully!\n";
            } else {
                cout << "Undo: Nothing to remove!\n";
            }
            return;
        }
        
        // Find the item and restore its state
        for (int i = 0; i < size; i++) {
            if (items[i].getId() == previousState.getId()) {
                items[i] = previousState;
                hashTable->insert(previousState.getId(), &items[i]);
                cout << "Undo operation completed!\n";
                return;
            }
        }
        // If item not found, it was probably deleted, so add it back
        if (previousState.getId() != 0) { // Check if it was a real item
            addItem(previousState);
        }
    } else {
        cout << "No operations to undo!\n";
    }
}

Item* Inventory::searchItem(int id) {
    return hashTable->search(id);
}

void Inventory::displayAllItems() {
    if (size == 0) {
        cout << "Inventory is empty!\n";
        return;
    }
    cout << "\n=== ALL ITEMS ===\n";
    for (int i = 0; i < size; i++) {
        items[i].display();
    }
}

void Inventory::generateSalesReport() {
    if (size == 0) {
        cout << "No items in inventory!\n";
        return;
    }
    
    // Create temporary array for sorting
    Item* tempItems = new Item[size];
    for (int i = 0; i < size; i++) {
        tempItems[i] = items[i];
    }
    
    cout << "\n=== SALES REPORT ===\n";
    
    // Top selling items (by sold count)
    quickSort(tempItems, 0, size - 1, false);
    cout << "\nTOP SELLING ITEMS:\n";
    int displayCount = min(3, size);
    for (int i = 0; i < displayCount; i++) {
        cout << i + 1 << ". ";
        tempItems[i].display();
    }
    
    // Top revenue generators
    quickSort(tempItems, 0, size - 1, true);
    cout << "\nTOP REVENUE GENERATORS:\n";
    for (int i = 0; i < displayCount; i++) {
        cout << i + 1 << ". ";
        tempItems[i].display();
    }
    
    // Least selling items
    cout << "\nLEAST SELLING ITEMS:\n";
    int startIdx = max(0, size - 3);
    for (int i = startIdx; i < size; i++) {
        cout << size - i << ". ";
        tempItems[i].display();
    }
    
    delete[] tempItems;
}

void Inventory::saveToFile(const string& filename) {
    ofstream file(filename, ios::binary);
    if (!file) {
        cout << "Error opening file for writing!\n";
        return;
    }
    
    file << size << " ";
    for (int i = 0; i < size; i++) {
        items[i].saveToFile(file);
    }
    file.close();
    cout << "Inventory saved to file successfully!\n";
}

void Inventory::loadFromFile(const string& filename) {
    ifstream file(filename, ios::binary);
    if (!file) {
        cout << "Error opening file for reading!\n";
        return;
    }
    
    file >> size;
    if (size > capacity) {
        delete[] items;
        capacity = size * 2;
        items = new Item[capacity];
        delete hashTable;
        hashTable = new HashTable(capacity * 2);
    }
    
    for (int i = 0; i < size; i++) {
        items[i].loadFromFile(file);
        hashTable->insert(items[i].getId(), &items[i]);
    }
    file.close();
    cout << "Inventory loaded from file successfully!\n";
}

int Inventory::getSize() const { return size; }
