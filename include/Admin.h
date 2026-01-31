#ifndef ADMIN_H
#define ADMIN_H

#include <string>

class Admin {
private:
    std::string username;
    std::string password;
    bool loggedIn;

public:
    Admin();
    bool login(const std::string& user, const std::string& pass);
    void logout();
    bool isLoggedIn() const;
};

#endif // ADMIN_H
