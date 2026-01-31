#ifndef SORTING_H
#define SORTING_H

#include "Item.h"

// Function declarations
void swap(Item& a, Item& b);
void bubbleSort(Item arr[], int n, bool byRevenue = false);
void insertionSort(Item arr[], int n, bool byRevenue = false);
void selectionSort(Item arr[], int n, bool byRevenue = false);
void merge(Item arr[], int left, int mid, int right, bool byRevenue);
void mergeSort(Item arr[], int left, int right, bool byRevenue = false);
void heapify(Item arr[], int n, int i, bool byRevenue);
void heapSort(Item arr[], int n, bool byRevenue = false);
int hoarePartition(Item arr[], int low, int high, bool byRevenue = false);
void quickSort(Item arr[], int low, int high, bool byRevenue = false);

#endif // SORTING_H
