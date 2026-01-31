#ifndef ITEM_H
#define ITEM_H

#include <string>
#include <iostream>
#include <fstream>
#include "Date.h"

class Item {
private:
    int id;
    std::string name;
    double price;
    int quantity;
    int soldCount;
    double revenue;
    Date mfgDate;
    Date expDate;

public:
    Item();
    Item(int i, std::string n, double p, int q, Date mfg, Date exp);
    
    // Getters
    int getId() const;
    std::string getName() const;
    double getPrice() const;
    int getQuantity() const;
    int getSoldCount() const;
    double getRevenue() const;
    Date getMfgDate() const;
    Date getExpDate() const;
    
    // Setters
    void setPrice(double p);
    void setQuantity(int q);
    void setName(std::string n);
    
    // Business methods
    bool sell(int quantityToSell);
    void restock(int amount);
    
    void display() const;
    
    // File handling methods
    void saveToFile(std::ofstream& file) const;
    void loadFromFile(std::ifstream& file);
};

#endif // ITEM_H
