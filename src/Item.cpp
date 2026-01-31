#include "Item.h"
#include <cstring>

Item::Item() : id(0), price(0), quantity(0), soldCount(0), revenue(0) {}

Item::Item(int i, std::string n, double p, int q, Date mfg, Date exp) 
    : id(i), name(n), price(p), quantity(q), soldCount(0), revenue(0), mfgDate(mfg), expDate(exp) {}

// Getters
int Item::getId() const { return id; }
std::string Item::getName() const { return name; }
double Item::getPrice() const { return price; }
int Item::getQuantity() const { return quantity; }
int Item::getSoldCount() const { return soldCount; }
double Item::getRevenue() const { return revenue; }
Date Item::getMfgDate() const { return mfgDate; }
Date Item::getExpDate() const { return expDate; }

// Setters
void Item::setPrice(double p) { price = p; }
void Item::setQuantity(int q) { quantity = q; }
void Item::setName(std::string n) { name = n; }

// Business methods
bool Item::sell(int quantityToSell) {
    if (quantityToSell <= quantity) {
        quantity -= quantityToSell;
        soldCount += quantityToSell;
        revenue += quantityToSell * price;
        return true;
    }
    return false;
}

void Item::restock(int amount) {
    quantity += amount;
}

void Item::display() const {
    std::cout << "ID: " << id << " | Name: " << name << " | Price: $" << price 
              << " | Quantity: " << quantity << " | Sold: " << soldCount 
              << " | Revenue: $" << revenue << std::endl;
    std::cout << "Manufacturing: ";
    mfgDate.display();
    std::cout << " | Expiry: ";
    expDate.display();
    std::cout << std::endl;
}

// File handling methods
void Item::saveToFile(std::ofstream& file) const {
    file << id << " " << name.length() << " " << name << " " << price << " " 
         << quantity << " " << soldCount << " " << revenue << " ";
    mfgDate.saveToFile(file);
    expDate.saveToFile(file);
    file << std::endl;
}

void Item::loadFromFile(std::ifstream& file) {
    int nameLength;
    file >> id >> nameLength;
    file.ignore(); // Ignore the space
    char* tempName = new char[nameLength + 1];
    file.read(tempName, nameLength);
    tempName[nameLength] = '\0';
    name = std::string(tempName);
    delete[] tempName;
    
    file >> price >> quantity >> soldCount >> revenue;
    mfgDate.loadFromFile(file);
    expDate.loadFromFile(file);
}
