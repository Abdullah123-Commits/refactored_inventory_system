# Inventory Management System

A professional C++ inventory system implementing advanced data structures and algorithms for efficient inventory management.

## Features
- **Fast Search**: Custom hash table with separate chaining for O(1) average lookup
- **Efficient Sorting**: 6 sorting algorithms (Bubble, Selection, Insertion, Merge, Heap, QuickSort) with performance benchmarking
- **Data Persistence**: Binary file serialization for data storage
- **Undo Operations**: Stack-based transaction history with single-level undo
- **Sales Analytics**: Top sellers, revenue reports, least selling items
- **Performance Analysis**: Built-in benchmarking with comparative charts

## Technical Stack
- **Language**: C++11
- **Data Structures**: Hash Table, Dynamic Array, Stack, Linked List
- **Algorithms**: QuickSort (Hoare Partition), MergeSort, HeapSort, etc.
- **Build System**: GNU Make

## Project Structure
project/
├── include/ # Header files (.h)
│ ├── Admin.h
│ ├── Benchmark.h
│ ├── Date.h
│ ├── HashTable.h
│ ├── Inventory.h
│ ├── Item.h
│ ├── Sorting.h
│ ├── Stack.h
│ └── Utility.h
├── src/ # Implementation files (.cpp)
│ ├── Admin.cpp
│ ├── Benchmark.cpp
│ ├── Date.cpp
│ ├── HashTable.cpp
│ ├── Inventory.cpp
│ ├── Item.cpp
│ ├── main.cpp
│ ├── Sorting.cpp
│ └── Utility.cpp
└── Makefile # Build automation


## Build Instructions
```bash
# Clone the repository
git clone <repository-url>
cd refactored-inventory-attempt-2

# Build the project
make

# Run the program
./inventory

# Clean build files
make clean
