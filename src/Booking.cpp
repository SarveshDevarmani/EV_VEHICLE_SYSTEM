#include "Booking.h"
#include <iostream>

Booking::Booking() : bookingId(0), customerId(0), vehicleId(0), chargerId(0), status("Booked") {}
Booking::Booking(int bId, int cId, int vId, int chId, string d, string t, string st)
    : bookingId(bId), customerId(cId), vehicleId(vId), chargerId(chId), date(d), time(t), status(st) {}

void Booking::displayBooking() const {
    cout << "Booking ID: " << bookingId << " | Vehicle ID: " << vehicleId
         << " | Charger ID: " << chargerId << " | Date: " << date
         << " | Time: " << time << " | Status: " << status << '\n';
}

void Booking::cancelBooking() {
    if (status == "Booked") { status = "Cancelled"; cout << "Booking cancelled successfully.\n"; }
    else cout << "Booking cannot be cancelled (Status: " << status << ").\n";
}
