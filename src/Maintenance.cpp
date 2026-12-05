#include "Maintenance.h"
#include "Utils.h"
#include <iostream>
#include <vector>

using namespace std;

Maintenance::Maintenance()
{
    maintenanceId = 0;
    stationId = 0;
    chargerId = 0;
    technicianId = 0;
    issue = "";
    maintenanceDate = "";
    status = "Pending";
}

Maintenance::Maintenance(int maintenanceId, int stationId, int chargerId, int technicianId,
                         const string& issue, const string& maintenanceDate, const string& status)
    : maintenanceId(maintenanceId),
      stationId(stationId),
      chargerId(chargerId),
      technicianId(technicianId),
      issue(issue),
      maintenanceDate(maintenanceDate),
      status(status) {}

void Maintenance::displayMaintenanceRecord() const
{
    cout << "\n===== MAINTENANCE RECORD =====" << endl;
    cout << "Maintenance ID  : " << maintenanceId << endl;
    cout << "Station ID      : " << stationId << endl;
    cout << "Charger ID      : " << chargerId << endl;
    cout << "Technician ID   : " << (technicianId == 0 ? "Unassigned" : to_string(technicianId)) << endl;
    cout << "Issue           : " << issue << endl;
    cout << "Maintenance Date: " << maintenanceDate << endl;
    cout << "Status          : " << status << endl;
}

void Maintenance::updateMaintenanceRecord(string issue, string date, string status)
{
    this->issue = issue;
    this->maintenanceDate = date;
    this->status = status;

    cout << "Maintenance record updated." << endl;
}

void Maintenance::assignTechnician(int technicianId)
{
    this->technicianId = technicianId;
    cout << "Technician assigned successfully." << endl;
}

int Maintenance::getMaintenanceId() const { return maintenanceId; }
int Maintenance::getStationId() const { return stationId; }
int Maintenance::getChargerId() const { return chargerId; }
int Maintenance::getTechnicianId() const { return technicianId; }
string Maintenance::getIssue() const { return issue; }
string Maintenance::getMaintenanceDate() const { return maintenanceDate; }
string Maintenance::getStatus() const { return status; }

void Maintenance::setStatus(const string& newStatus) { status = newStatus; }

string Maintenance::serialize() const
{
    return to_string(maintenanceId) + "|" +
           to_string(stationId) + "|" +
           to_string(chargerId) + "|" +
           to_string(technicianId) + "|" +
           Utils::sanitizeField(issue) + "|" +
           Utils::sanitizeField(maintenanceDate) + "|" +
           Utils::sanitizeField(status);
}

Maintenance Maintenance::deserialize(const string& line)
{
    vector<string> parts = Utils::splitLine(line, '|');
    if (parts.size() < 7) {
        return Maintenance();
    }
    return Maintenance(
        stoi(parts[0]),
        stoi(parts[1]),
        stoi(parts[2]),
        stoi(parts[3]),
        parts[4],
        parts[5],
        parts[6]
    );
}
