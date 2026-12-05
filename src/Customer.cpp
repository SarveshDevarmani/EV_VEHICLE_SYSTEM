#include "Customer.h"
#include <iostream>

Customer::Customer() : customerId(0) {}
Customer::Customer(int id, string n, string e, string ph, string pw)
    : customerId(id), name(n), email(e), phone(ph), password(pw) {}

void Customer::inputCustomer() {
    cout << "Enter Customer ID: "; cin >> customerId;
    cout << "Enter Name: "; cin >> name;
    cout << "Enter Email: "; cin >> email;
    cout << "Enter Mobile Number: "; cin >> phone;
    cout << "Enter Password: "; cin >> password;
    cout << "Customer Registered Successfully!\n";
}

void Customer::displayCustomer() const {
    cout << "ID: " << customerId << " | Name: " << name << " | Email: " << email << " | Phone: " << phone << '\n';
}

bool Customer::login(string enteredEmail, string enteredPassword) const {
    return (email == enteredEmail && password == enteredPassword);
}
