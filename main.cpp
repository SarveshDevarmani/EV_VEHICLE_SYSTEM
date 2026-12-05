#include <iostream>
#include <fstream>
#include <vector>
#include <cstdlib>
#include "Customer.h"
#include "CustomerData.h"
#include "Vehicle.h"
#include "chargingStation.h"
#include "charger.h"
#include "Booking.h"
#include "ChargingSession.h"
#include "Payment.h"
#include "Admin.h"

using namespace std;

vector<Vehicle> vehicles;
vector<chargingStation> stations;
vector<charger> chargers;
vector<Booking> bookings;
vector<ChargingSession> sessions;

int readInt() {
    int x;
    while (!(cin >> x)) {
        if (cin.eof()) exit(0);
        cin.clear(); cin.ignore(1000, '\n');
        cout << "Enter a valid number: ";
    }
    return x;
}

void loadData() {
    loadCustomers();
    ifstream vf("vehicles.dat"); 
    int vid, cid; 
    string mod; 
    double cap, soc;

    while (vf >> vid >> cid >> mod >> cap >> soc) 
        vehicles.push_back(Vehicle(vid, cid, mod, cap, soc));

    ifstream sf("stations.dat"); 
    int sid; 
    string sn, loc;
    
    while (sf >> sid >> sn >> loc) 
        stations.push_back(chargingStation(sid, sn, loc));

    ifstream cf("chargers.dat"); 
    int chid, stid, av; 
    string type; double kw;


    while (cf >> chid >> stid >> type >> kw >> av) 
        chargers.push_back(charger(chid, stid, type, kw, av == 1));

    if (stations.empty()) {
        stations.push_back(chargingStation(101, "Central_Hub", "City_Center"));
        stations.push_back(chargingStation(102, "Tech_Park", "IT_Zone"));
        chargers.push_back(charger(1, 101, "Normal", 7.0, true));
        chargers.push_back(charger(2, 101, "Fast", 50.0, true));
        chargers.push_back(charger(3, 102, "Super-Fast", 120.0, true));
    }
    ifstream bf("bookings.dat"); 
    int bid, bcid, bvid, bchid; 
    string d, t, st;
    while (bf >> bid >> bcid >> bvid >> bchid >> d >> t >> st) 
        bookings.push_back(Booking(bid, bcid, bvid, bchid, d, t, st));
}

void saveData() {
    saveCustomers();
    ofstream vf("vehicles.dat");
    for (auto& v : vehicles) 
        vf << v.getVehicleId() << ' ' << v.getCustomerId() << ' ' << v.getModel() << ' ' << v.getBatteryCapacity() << ' ' << v.getCurrentSOC() << '\n';
    ofstream sf("stations.dat");
    for (auto& s : stations) 
        sf << s.getStationId() << ' ' << s.getStationName() << ' ' << s.getLocation() << '\n';
    ofstream cf("chargers.dat");
    for (auto& c : chargers) 
        cf << c.getChargerId() << ' ' << c.getStationId() << ' ' << c.getChargerType() << ' ' << c.getPower() << ' ' << (c.checkAvailability() ? 1 : 0) << '\n';
    ofstream bf("bookings.dat");
    for (auto& b : bookings) 
        bf << b.getBookingId() << ' ' << b.getCustomerId() << ' ' << b.getVehicleId() << ' ' << b.getChargerId() << ' ' << b.getDate() << ' ' << b.getTime() << ' ' << b.getStatus() << '\n';
}

void viewStations() { for (auto& s : stations) s.displayStation(); }
void searchStation() {
    cout << "Enter Station ID: "; int id = readInt();
    for (auto& s : stations) if (s.getStationId() == id) { s.displayStation(); return; }
    cout << "Station not found.\n";
}
void viewAvailableChargers() {
    bool any = false;
    for (auto& c : chargers) 
        if (c.checkAvailability()) 
            { c.displayCharger(); 
                any = true; 
            }
    if (!any) cout << "No chargers available right now.\n";
}
void checkChargerStatus() {
    cout << "Enter Charger ID: "; int id = readInt();
    for (auto& c : chargers) if (c.getChargerId() == id) { c.displayCharger(); return; }
    cout << "Charger not found.\n";
}

void adminMenu(Admin& admin) {
    int ch;
    do {
        cout << "\n=== ADMIN MENU ===\n1. View Customers\n2. Add Station\n3. View Stations\n4. Search Station\n5. Check Charger Availability\n6. Logout\nChoice: ";
        ch = readInt();
        if (ch == 1) admin.viewAllCustomers();
        else if (ch == 2) {
            chargingStation s; 
            s.inputStation(); 
            stations.push_back(s);
            int nextCh = chargers.empty() ? 1 : chargers.back().getChargerId() + 1;
            chargers.push_back(charger(nextCh, s.getStationId(), "Normal", 7.0, true));
            chargers.push_back(charger(nextCh + 1, s.getStationId(), "Fast", 50.0, true));
            saveData(); 
            cout << "Station and 2 chargers added!\n";
        }
        else if (ch == 3) viewStations();
        else if (ch == 4) searchStation();
        else if (ch == 5) checkChargerStatus();
    } while (ch != 6);
}

void customerMenu(int cid) {
    int ch;
    do {
        cout << "\n=== CUSTOMER MENU ===\n1. Add Vehicle\n2. View Vehicles\n3. View Stations\n4. Search Station\n5. View Available Chargers\n6. Check Charger Availability\n7. Book Charger\n8. View Bookings\n9. Cancel Booking\n10. Start Charging\n11. Stop Charging & Pay\n12. Logout\nChoice: ";
        ch = readInt();
        if (ch == 1) 
        {   Vehicle v; 
            v.inputVehicle(cid); 
            vehicles.push_back(v); 
            saveData(); 
        }
        else if (ch == 2) {
            bool any = false;
            for (auto& v : vehicles) 
                if (v.getCustomerId() == cid) 
                { v.displayVehicle(); 
                    any = true; 
                }
            if (!any) cout << "No vehicles found.\n";
        }
        else if (ch == 3) viewStations();
        else if (ch == 4) searchStation();
        else if (ch == 5) viewAvailableChargers();
        else if (ch == 6) checkChargerStatus();
        else if (ch == 7) 
        {
            viewAvailableChargers();
            cout << "Enter Vehicle ID: "; 
            int vid = readInt();
            cout << "Enter Charger ID: "; 
            int chid = readInt();
            bool validV = false, validC = false;
            for (auto& v : vehicles) 
                if (v.getVehicleId() == vid && v.getCustomerId() == cid) validV = true;
            for (auto& c : chargers) 
                if (c.getChargerId() == chid && c.checkAvailability()) validC = true;
            if (!validV || !validC) 
            { 
                cout << "Invalid Vehicle or Charger unavailable.\n"; 
                continue; 
            }
            string d, t; 
            cout << "Date (YYYY-MM-DD): "; 
            cin >> d; 
            cout << "Time (HH:MM): "; 
            cin >> t;
            int bid = bookings.empty() ? 101 : bookings.back().getBookingId() + 1;
            bookings.push_back(Booking(bid, cid, vid, chid, d, t, "Booked"));
            saveData(); 
            cout << "Booked! Booking ID: " << bid << '\n';
        }
        else if (ch == 8) {
            bool any = false;
            for (auto& b : bookings) 
                if (b.getCustomerId() == cid) 
                { 
                    b.displayBooking(); any = true; 
                }
            if (!any) cout << "No bookings found.\n";
        }
        else if (ch == 9) {
            cout << "Enter Booking ID: "; 
            int bid = readInt(); 
            bool found = false;
            for (auto& b : bookings) 
                if (b.getBookingId() == bid && b.getCustomerId() == cid) 
                { 
                    b.cancelBooking(); saveData(); found = true; 
                }
            if (!found) cout << "Booking not found.\n";
        }
        else if (ch == 10) {
            cout << "Enter Booking ID: "; int bid = readInt(); bool started = false;
            for (auto& b : bookings) 
                if (b.getBookingId() == bid && b.getCustomerId() == cid && b.getStatus() == "Booked") 
                {
                    double soc = 20;
                    for (auto& v : vehicles) 
                        if (v.getVehicleId() == b.getVehicleId()) soc = v.getCurrentSOC();
                    for (auto& c : chargers) 
                        if (c.getChargerId() == b.getChargerId()) c.updateStatus(false);
                    ChargingSession s; 
                    s.startSession(sessions.size() + 1, bid, soc);
                    sessions.push_back(s); 
                    b.setStatus("Charging"); 
                    saveData(); 
                    started = true; 
                    break;
            }
            if (!started) cout << "Eligible booking not found.\n";
        }
        else if (ch == 11) {
            bool stopped = false;
            for (auto& s : sessions) 
                if (s.isActive()) {
                    for (auto& b : bookings) 
                        if (b.getBookingId() == s.getBookingId() && b.getCustomerId() == cid) 
                        {
                            cout << "Enter Ending SOC (%): "; 
                            double endSOC; cin >> endSOC;
                            double cap = 40.0;
                            for (auto& v : vehicles) 
                                if (v.getVehicleId() == b.getVehicleId()) 
                                { 
                                    cap = v.getBatteryCapacity(); v.updateSOC(endSOC); 
                                }
                                for (auto& c : chargers) 
                                    if (c.getChargerId() == b.getChargerId()) c.updateStatus(true);
                                    s.stopSession(endSOC, cap); 
                                    b.setStatus("Completed");
                                    Payment p; 
                                    double bill = p.calculateBill(s.getEnergyConsumed(), 10.0);
                                    cout << "Total Amount: Rs. " << bill << "\nPayment (1.UPI 2.Card 3.Cash): ";
                                    int pm = readInt();
                                    p.makePayment(s.getSessionId(), s.getSessionId(), bill, pm == 1 ? "UPI" : (pm == 2 ? "Card" : "Cash"));
                                    p.generateReceipt(); 
                                    saveData(); 
                                    stopped = true; 
                                    break;
                        }
                if (stopped) break;
            }
            if (!stopped) cout << "No active charging session found.\n";
        }
    } while (ch != 12);
}

int main() {
    loadData();
    Admin admin;
    int choice;
    do {
        cout << "\n=== EV CHARGING SYSTEM ===\n1. Register Customer\n2. Customer Login\n3. Admin Login\n4. Exit\nChoice: ";
        choice = readInt();
        if (choice == 1) 
        { 
            Customer c; 
            c.inputCustomer(); 
            customers.push_back(c); 
            saveData(); 
        }
        else if (choice == 2) 
        {
            string e, pw; 
            cout << "Email: "; 
            cin >> e; 
            cout << "Password: "; 
            cin >> pw;
            bool ok = false;
            for (auto& c : customers) 
                if (c.login(e, pw)) 
                { 
                    ok = true; customerMenu(c.getCustomerId()); break; 
                }
            if (!ok) cout << "Invalid Email or Password!\n";
        }
        else if (choice == 3) {
            string e, pw; 
            cout << "Admin Email: "; 
            cin >> e; 
            cout << "Password: "; 
            cin >> pw;
            if (admin.login(e, pw)) adminMenu(admin);
        }
    } while (choice != 4);
    saveData();
    return 0;
}
