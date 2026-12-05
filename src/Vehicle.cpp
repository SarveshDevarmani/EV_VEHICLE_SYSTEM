#include "Vehicle.h"
#include <iostream>

Vehicle::Vehicle() : vehicleId(0), customerId(0), batteryCapacity(0), currentSOC(0) {}
Vehicle::Vehicle(int vid, int cid, string m, double cap, double soc)
    : vehicleId(vid), customerId(cid), model(m), batteryCapacity(cap), currentSOC(soc) {}

void Vehicle::inputVehicle(int cid) {
    customerId = cid;
    cout << "Enter Vehicle ID: "; cin >> vehicleId;
    cout << "Enter Vehicle Model: "; cin >> model;
    cout << "Enter Battery Capacity (kWh): "; cin >> batteryCapacity;
    cout << "Enter Current SOC (%): "; cin >> currentSOC;
    cout << "Vehicle added successfully!\n";
}

void Vehicle::displayVehicle() const {
    cout << "Vehicle ID: " << vehicleId << " | Model: " << model
         << " | Capacity: " << batteryCapacity << " kWh | SOC: " << currentSOC << "%\n";
}

void Vehicle::updateSOC(double newSOC) {
    if (newSOC >= 0 && newSOC <= 100) currentSOC = newSOC;
}
