#ifndef MAINTENANCE_H
#define MAINTENANCE_H

#include <string>
using namespace std;

class Maintenance
{
private:
    int maintenanceId;
    int stationId;
    int chargerId;
    int technicianId;
    string issue;
    string maintenanceDate;
    string status; // "Pending", "In Progress", "Resolved"

public:
    Maintenance();
    Maintenance(int maintenanceId, int stationId, int chargerId, int technicianId,
                const string& issue, const string& maintenanceDate, const string& status);

    void displayMaintenanceRecord() const;
    void updateMaintenanceRecord(string issue, string date, string status);
    void assignTechnician(int technicianId);

    int getMaintenanceId() const;
    int getStationId() const;
    int getChargerId() const;
    int getTechnicianId() const;
    string getIssue() const;
    string getMaintenanceDate() const;
    string getStatus() const;

    void setStatus(const string& newStatus);

    string serialize() const;
    static Maintenance deserialize(const string& line);
};

#endif
