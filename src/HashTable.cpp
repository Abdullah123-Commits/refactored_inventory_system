#include "HashTable.h"

HashTable::HashNode::HashNode(int k, Item* i) : key(k), item(i), next(nullptr) {}

HashTable::HashTable(int cap) {
    capacity = cap;
    size = 0;
    table = new HashNode*[capacity]();
}

HashTable::~HashTable() {
    for (int i = 0; i < capacity; i++) {
        HashNode* current = table[i];
        while (current != nullptr) {
            HashNode* temp = current;
            current = current->next;
            delete temp;
        }
    }
    delete[] table;
}

int HashTable::hashFunction(int key) {
    return key % capacity;
}

void HashTable::insert(int key, Item* item) {
    int index = hashFunction(key);
    HashNode* newNode = new HashNode(key, item);
    newNode->next = table[index];
    table[index] = newNode;
    size++;
}

Item* HashTable::search(int key) {
    int index = hashFunction(key);
    HashNode* current = table[index];
    
    while (current != nullptr) {
        if (current->key == key) {
            return current->item;
        }
        current = current->next;
    }
    return nullptr;
}

bool HashTable::remove(int key) {
    int index = hashFunction(key);
    HashNode* current = table[index];
    HashNode* prev = nullptr;
    
    while (current != nullptr) {
        if (current->key == key) {
            if (prev == nullptr) {
                table[index] = current->next;
            } else {
                prev->next = current->next;
            }
            delete current;
            size--;
            return true;
        }
        prev = current;
        current = current->next;
    }
    return false;
}
