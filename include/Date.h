#ifndef DATE_H
#define DATE_H

#include <iostream>
#include <fstream>

class Date {
private:
    int day;
    int month;
    int year;

public:
    Date();
    Date(int d, int m, int y);
    
    // Getters
    int getDay() const;
    int getMonth() const;
    int getYear() const;
    
    // Setters
    void setDay(int d);
    void setMonth(int m);
    void setYear(int y);
    
    void display() const;
    
    // File handling methods
    void saveToFile(std::ofstream& file) const;
    void loadFromFile(std::ifstream& file);
};

#endif // DATE_H
