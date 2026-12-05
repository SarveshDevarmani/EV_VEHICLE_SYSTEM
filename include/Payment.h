#ifndef PAYMENT_H
#define PAYMENT_H

#include <string>
using namespace std;

class Payment {
private:
    int paymentId, sessionId;
    double amount;
    string paymentMethod;

public:
    Payment();
    double calculateBill(double energyConsumed, double ratePerKwh = 10.0);
    void makePayment(int pId, int sId, double amt, string method);
    void generateReceipt() const;
};

#endif
