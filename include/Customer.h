#ifndef CUSTOMER_H
#define CUSTOMER_H
#include <string>
using namespace std;

class Customer {
private:
    int customerId;
    string name, email, phone, password;
public:
    Customer();
    Customer(int id, string n, string e, string ph, string pw);
    void inputCustomer();
    void displayCustomer() const;
    bool login(string enteredEmail, string enteredPassword) const;
    int getCustomerId() const { return customerId; }
    string getName() const { return name; }
    string getEmail() const { return email; }
    string getPhone() const { return phone; }
    string getPassword() const { return password; }
};
#endif
