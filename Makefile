# Simple Makefile for Inventory System

# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -I./include

# Target executable
TARGET = inventory

# List all object files
OBJECTS = main.o Date.o Item.o HashTable.o Sorting.o Benchmark.o Inventory.o Admin.o Utility.o

# The main rule: build the target from objects
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)

# Rules for each object file
main.o: src/main.cpp include/Admin.h include/Inventory.h include/Utility.h
	$(CXX) $(CXXFLAGS) -c src/main.cpp -o main.o

Date.o: src/Date.cpp include/Date.h
	$(CXX) $(CXXFLAGS) -c src/Date.cpp -o Date.o

Item.o: src/Item.cpp include/Item.h include/Date.h
	$(CXX) $(CXXFLAGS) -c src/Item.cpp -o Item.o

HashTable.o: src/HashTable.cpp include/HashTable.h include/Item.h
	$(CXX) $(CXXFLAGS) -c src/HashTable.cpp -o HashTable.o

Sorting.o: src/Sorting.cpp include/Sorting.h include/Item.h
	$(CXX) $(CXXFLAGS) -c src/Sorting.cpp -o Sorting.o

Benchmark.o: src/Benchmark.cpp include/Benchmark.h include/Sorting.h
	$(CXX) $(CXXFLAGS) -c src/Benchmark.cpp -o Benchmark.o

Inventory.o: src/Inventory.cpp include/Inventory.h include/HashTable.h include/Stack.h include/Item.h include/Sorting.h
	$(CXX) $(CXXFLAGS) -c src/Inventory.cpp -o Inventory.o

Admin.o: src/Admin.cpp include/Admin.h
	$(CXX) $(CXXFLAGS) -c src/Admin.cpp -o Admin.o

Utility.o: src/Utility.cpp include/Utility.h include/Item.h include/Inventory.h include/Benchmark.h
	$(CXX) $(CXXFLAGS) -c src/Utility.cpp -o Utility.o

# Clean up
clean:
	rm -f $(OBJECTS) $(TARGET)

# Run the program
run: $(TARGET)
	./$(TARGET)

# Help
help:
	@echo "Available targets:"
	@echo "  make           - Build the program"
	@echo "  make clean     - Remove object files and executable"
	@echo "  make run       - Build and run the program"
	@echo "  make help      - Show this help"

.PHONY: clean run help
