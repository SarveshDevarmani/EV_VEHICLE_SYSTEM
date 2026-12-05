#include "CustomerData.h"
#include <fstream>

std::vector<Customer> customers;

void loadCustomers() {
    customers.clear();
    std::ifstream in("customers.dat");
    int id;
    std::string n, e, ph, pw;
    while (in >> id >> n >> e >> ph >> pw) {
        customers.push_back(Customer(id, n, e, ph, pw));
    }
}

void saveCustomers() {
    std::ofstream out("customers.dat");
    for (size_t i = 0; i < customers.size(); i++) {
        out << customers[i].getCustomerId() << ' ' << customers[i].getName() << ' '
            << customers[i].getEmail() << ' ' << customers[i].getPhone() << ' '
            << customers[i].getPassword() << '\n';
    }
}
