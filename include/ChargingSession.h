#ifndef CHARGINGSESSION_H
#define CHARGINGSESSION_H

class ChargingSession {
private:
    int sessionId, bookingId;
    double startSOC, endSOC, energyConsumed;
    bool active;
public:
    ChargingSession();
    void startSession(int sId, int bId, double sSOC);
    void stopSession(double eSOC, double batteryCapacity);
    void calculateEnergyConsumed(double batteryCapacity);
    int getSessionId() const { return sessionId; }
    int getBookingId() const { return bookingId; }
    double getEnergyConsumed() const { return energyConsumed; }
    bool isActive() const { return active; }
};
#endif
