#include "charger.h"
#include <iostream>

charger::charger() : chargerId(0), stationId(0), power(0), status(true) {}
charger::charger(int id, int sid, string type, double kw, bool avail)
    : chargerId(id), stationId(sid), chargerType(type), power(kw), status(avail) {}

void charger::displayCharger() const {
    cout << "Charger ID: " << chargerId << " | Station ID: " << stationId
         << " | Type: " << chargerType << " | Power: " << power << " kW"
         << " | Status: " << (status ? "Available" : "Occupied") << '\n';
}
