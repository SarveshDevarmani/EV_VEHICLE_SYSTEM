#include "Admin.h"
#include "CustomerData.h"
#include <iostream>

Admin::Admin() : email("admin@123"), password("123") {}

bool Admin::login(string enteredEmail, string enteredPassword) const {
    if (email == enteredEmail && password == enteredPassword) {
        cout << "Admin Login Successful!\n";
        return true;
    }
    cout << "Invalid Admin Email or Password!\n";
    return false;
}

void Admin::viewAllCustomers() const {
    if (customers.empty()) {
        cout << "No customers registered yet.\n";
        return;
    }
    cout << "\n--- Registered Customers ---\n";
    for (size_t i = 0; i < customers.size(); i++) {
        customers[i].displayCustomer();
    }
}
