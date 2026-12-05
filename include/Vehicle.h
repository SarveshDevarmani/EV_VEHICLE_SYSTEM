#ifndef VEHICLE_H
#define VEHICLE_H
#include <string>
using namespace std;

class Vehicle {
private:
    int vehicleId, customerId;
    string model;
    double batteryCapacity, currentSOC;
public:
    Vehicle();
    Vehicle(int vid, int cid, string m, double cap, double soc);
    void inputVehicle(int cid);
    void displayVehicle() const;
    void updateSOC(double newSOC);
    int getVehicleId() const { return vehicleId; }
    int getCustomerId() const { return customerId; }
    string getModel() const { return model; }
    double getBatteryCapacity() const { return batteryCapacity; }
    double getCurrentSOC() const { return currentSOC; }
};
#endif
