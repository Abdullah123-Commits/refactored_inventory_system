#include "Admin.h"
#include <iostream>

using namespace std;

Admin::Admin() : username("admin"), password("admin123"), loggedIn(false) {}

bool Admin::login(const string& user, const string& pass) {
    if (user == username && pass == password) {
        loggedIn = true;
        cout << "Login successful!\n";
        return true;
    } else {
        cout << "Invalid credentials!\n";
        return false;
    }
}

void Admin::logout() {
    loggedIn = false;
    cout << "Logged out successfully!\n";
}

bool Admin::isLoggedIn() const {
    return loggedIn;
}
