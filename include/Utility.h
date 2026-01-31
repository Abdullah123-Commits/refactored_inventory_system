#ifndef UTILITY_H
#define UTILITY_H

#include "Item.h"
#include "Inventory.h"
#include "Benchmark.h"
#include <string>

// Utility functions
void displayMenu();
Item createItemFromInput();
void generatePerformanceReport(Inventory& inventory);

#endif // UTILITY_H
