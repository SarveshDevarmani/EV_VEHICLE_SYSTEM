#ifndef BOOKING_H
#define BOOKING_H
#include <string>
using namespace std;

class Booking {
private:
    int bookingId, customerId, vehicleId, chargerId;
    string date, time, status;
public:
    Booking();
    Booking(int bId, int cId, int vId, int chId, string d, string t, string st = "Booked");
    void displayBooking() const;
    void cancelBooking();
    int getBookingId() const { return bookingId; }
    int getCustomerId() const { return customerId; }
    int getVehicleId() const { return vehicleId; }
    int getChargerId() const { return chargerId; }
    string getDate() const { return date; }
    string getTime() const { return time; }
    string getStatus() const { return status; }
    void setStatus(string newStatus) { status = newStatus; }
};
#endif
