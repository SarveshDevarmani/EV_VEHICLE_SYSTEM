#ifndef CHARGER_H
#define CHARGER_H
#include <string>
using namespace std;

class charger {
private:
    int chargerId, stationId;
    string chargerType;
    double power;
    bool status;
public:
    charger();
    charger(int id, int sid, string type, double kw, bool avail = true);
    void displayCharger() const;
    int getChargerId() const { return chargerId; }
    int getStationId() const { return stationId; }
    string getChargerType() const { return chargerType; }
    double getPower() const { return power; }
    void updateStatus(bool newStatus) { status = newStatus; }
    bool checkAvailability() const { return status; }
};
#endif
