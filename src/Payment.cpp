#include "Payment.h"
#include <iostream>

Payment::Payment() : paymentId(0), sessionId(0), amount(0), paymentMethod("Cash") {}

double Payment::calculateBill(double energyConsumed, double ratePerKwh) {
    amount = energyConsumed * ratePerKwh;
    return amount;
}

void Payment::makePayment(int pId, int sId, double amt, string method) {
    paymentId = pId;
    sessionId = sId;
    amount = amt;
    paymentMethod = method;
}

void Payment::generateReceipt() const {
    cout << "\n----- PAYMENT RECEIPT -----\n";
    cout << "Payment ID : " << paymentId << '\n';
    cout << "Session ID : " << sessionId << '\n';
    cout << "Amount Paid: Rs. " << amount << '\n';
    cout << "Method     : " << paymentMethod << '\n';
    cout << "Status     : Paid\n";
    cout << "---------------------------\n";
}
