#include "ChargingSession.h"
#include <iostream>
using namespace std;

ChargingSession::ChargingSession() : sessionId(0), bookingId(0), startSOC(0), endSOC(0), energyConsumed(0), active(false) {}

void ChargingSession::startSession(int sId, int bId, double sSOC) {
    sessionId = sId; bookingId = bId; startSOC = sSOC; endSOC = sSOC; energyConsumed = 0; active = true;
    cout << "Charging session #" << sessionId << " started (Start SOC: " << startSOC << "%).\n";
}

void ChargingSession::calculateEnergyConsumed(double batteryCapacity) {
    energyConsumed = (endSOC > startSOC) ? batteryCapacity * (endSOC - startSOC) / 100.0 : 0.0;
}

void ChargingSession::stopSession(double eSOC, double batteryCapacity) {
    endSOC = eSOC;
    calculateEnergyConsumed(batteryCapacity);
    active = false;
    cout << "Charging stopped. Energy Consumed: " << energyConsumed << " kWh\n";
}
