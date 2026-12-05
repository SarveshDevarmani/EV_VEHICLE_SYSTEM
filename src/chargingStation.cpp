#include "chargingStation.h"
#include <iostream>

chargingStation::chargingStation() : stationId(0) {}
chargingStation::chargingStation(int id, string name, string loc)
    : stationId(id), stationName(name), location(loc) {}

void chargingStation::inputStation() {
    cout << "Enter Station ID: "; cin >> stationId;
    cout << "Enter Station Name: "; cin >> stationName;
    cout << "Enter Location: "; cin >> location;
}

void chargingStation::displayStation() const {
    cout << "Station ID: " << stationId << " | Name: " << stationName << " | Location: " << location << '\n';
}
