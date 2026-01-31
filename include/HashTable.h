#ifndef HASHTABLE_H
#define HASHTABLE_H

#include "Item.h"

class HashTable {
private:
    struct HashNode {
        int key;
        Item* item;
        HashNode* next;
        HashNode(int k, Item* i);
    };
    
    HashNode** table;
    int capacity;
    int size;
    
    int hashFunction(int key);
    
public:
    HashTable(int cap = 101);
    ~HashTable();
    
    void insert(int key, Item* item);
    Item* search(int key);
    bool remove(int key);
};

#endif // HASHTABLE_H
