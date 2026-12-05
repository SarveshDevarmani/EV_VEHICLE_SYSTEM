#ifndef CHARGINGSTATION_H
#define CHARGINGSTATION_H
#include <string>
using namespace std;

class chargingStation {
private:
    int stationId;
    string stationName, location;
public:
    chargingStation();
    chargingStation(int id, string name, string loc);
    void inputStation();
    void displayStation() const;
    int getStationId() const { return stationId; }
    string getStationName() const { return stationName; }
    string getLocation() const { return location; }
};
#endif
