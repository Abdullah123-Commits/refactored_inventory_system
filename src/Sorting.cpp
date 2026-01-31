#include "Sorting.h"
#include <algorithm>

void swap(Item& a, Item& b) {
    Item temp = a;
    a = b;
    b = temp;
}

// 1. BUBBLE SORT (Baseline - Slowest)
void bubbleSort(Item arr[], int n, bool byRevenue) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            double val1 = byRevenue ? arr[j].getRevenue() : arr[j].getSoldCount();
            double val2 = byRevenue ? arr[j + 1].getRevenue() : arr[j + 1].getSoldCount();
            
            if (val1 < val2) {  // Descending order
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

// 2. INSERTION SORT (Good for small/partially sorted data)
void insertionSort(Item arr[], int n, bool byRevenue) {
    for (int i = 1; i < n; i++) {
        Item key = arr[i];
        double keyVal = byRevenue ? key.getRevenue() : key.getSoldCount();
        int j = i - 1;
        
        while (j >= 0 && (byRevenue ? arr[j].getRevenue() : arr[j].getSoldCount()) < keyVal) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// 3. SELECTION SORT (Simple but O(n²))
void selectionSort(Item arr[], int n, bool byRevenue) {
    for (int i = 0; i < n - 1; i++) {
        int maxIdx = i;
        for (int j = i + 1; j < n; j++) {
            double val1 = byRevenue ? arr[j].getRevenue() : arr[j].getSoldCount();
            double val2 = byRevenue ? arr[maxIdx].getRevenue() : arr[maxIdx].getSoldCount();
            
            if (val1 > val2) {
                maxIdx = j;
            }
        }
        swap(arr[i], arr[maxIdx]);
    }
}

// 4. MERGE SORT (Stable O(n log n) - for comparison with QuickSort)
void merge(Item arr[], int left, int mid, int right, bool byRevenue) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    
    // Create temp arrays
    Item* leftArr = new Item[n1];
    Item* rightArr = new Item[n2];
    
    // Copy data
    for (int i = 0; i < n1; i++)
        leftArr[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        rightArr[j] = arr[mid + 1 + j];
    
    // Merge
    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        double val1 = byRevenue ? leftArr[i].getRevenue() : leftArr[i].getSoldCount();
        double val2 = byRevenue ? rightArr[j].getRevenue() : rightArr[j].getSoldCount();
        
        if (val1 >= val2) {  // Descending order
            arr[k] = leftArr[i];
            i++;
        } else {
            arr[k] = rightArr[j];
            j++;
        }
        k++;
    }
    
    // Copy remaining
    while (i < n1) {
        arr[k] = leftArr[i];
        i++; k++;
    }
    while (j < n2) {
        arr[k] = rightArr[j];
        j++; k++;
    }
    
    delete[] leftArr;
    delete[] rightArr;
}

void mergeSort(Item arr[], int left, int right, bool byRevenue) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid, byRevenue);
        mergeSort(arr, mid + 1, right, byRevenue);
        merge(arr, left, mid, right, byRevenue);
    }
}

// 5. HEAP SORT (Another O(n log n) algorithm)
void heapify(Item arr[], int n, int i, bool byRevenue) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    
    if (left < n) {
        double leftVal = byRevenue ? arr[left].getRevenue() : arr[left].getSoldCount();
        double largestVal = byRevenue ? arr[largest].getRevenue() : arr[largest].getSoldCount();
        if (leftVal > largestVal)
            largest = left;
    }
    
    if (right < n) {
        double rightVal = byRevenue ? arr[right].getRevenue() : arr[right].getSoldCount();
        double largestVal = byRevenue ? arr[largest].getRevenue() : arr[largest].getSoldCount();
        if (rightVal > largestVal)
            largest = right;
    }
    
    if (largest != i) {
        swap(arr[i], arr[largest]);
        heapify(arr, n, largest, byRevenue);
    }
}

void heapSort(Item arr[], int n, bool byRevenue) {
    // Build max heap
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i, byRevenue);
    
    // Extract elements from heap
    for (int i = n - 1; i > 0; i--) {
        swap(arr[0], arr[i]);
        heapify(arr, i, 0, byRevenue);
    }
}

// Quick Sort Implementation with Hoare Partition Scheme
int hoarePartition(Item arr[], int low, int high, bool byRevenue) {
    // Choose the middle element as pivot (better than first/last for sorted arrays)
    int mid = low + (high - low) / 2;
    double pivot = byRevenue ? arr[mid].getRevenue() : arr[mid].getSoldCount();
    
    int i = low - 1;
    int j = high + 1;
    
    while (true) {
        // Find left element that should be on right side
        do {
            i++;
        } while (i <= high && (byRevenue ? arr[i].getRevenue() : arr[i].getSoldCount()) > pivot);
        
        // Find right element that should be on left side  
        do {
            j--;
        } while (j >= low && (byRevenue ? arr[j].getRevenue() : arr[j].getSoldCount()) < pivot);
        
        // If pointers crossed, partition is complete
        if (i >= j) {
            return j;
        }
        
        // Swap elements that are on wrong sides
        swap(arr[i], arr[j]);
    }
}

// Quick Sort using Hoare Partition
void quickSort(Item arr[], int low, int high, bool byRevenue) {
    if (low < high) {
        // pi is partitioning index, arr[pi] is now at right place
        int pi = hoarePartition(arr, low, high, byRevenue);
        
        // Separately sort elements before and after partition
        quickSort(arr, low, pi, byRevenue);
        quickSort(arr, pi + 1, high, byRevenue);
    }
}
