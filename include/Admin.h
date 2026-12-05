#ifndef ADMIN_H
#define ADMIN_H

#include <string>
using namespace std;

class Admin {
private:
    string email;
    string password;

public:
    Admin();
    bool login(string enteredEmail, string enteredPassword) const;
    void viewAllCustomers() const;
};

#endif
