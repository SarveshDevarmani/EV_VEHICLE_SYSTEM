#ifndef CUSTOMERDATA_H
#define CUSTOMERDATA_H

#include <vector>
#include "Customer.h"

extern std::vector<Customer> customers;

void loadCustomers();
void saveCustomers();

#endif
