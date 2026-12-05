#include "PricingEngine.h"
#include "Utils.h"
#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

PricingEngine::PricingEngine() {
    normalRate = 10.0;
    peakRate = 15.0;
    offPeakRate = 8.0;
}

void PricingEngine::setRate(double normal, double peak, double off) {
    normalRate = normal;
    peakRate = peak;
    offPeakRate = off;
}

double PricingEngine::calculateCharge(double energyConsumed, int timeType) {
    double rate;
    if (timeType == 1) {
        rate = normalRate;
    } else if (timeType == 2) {
        rate = peakRate;
    } else {
        rate = offPeakRate;
    }
    return energyConsumed * rate;
}

int PricingEngine::detectTimeType(const string& timeStr) const {
    int hour = Utils::extractHour(timeStr);
    // Peak hours: 08:00-11:59 and 17:00-21:59
    if ((hour >= 8 && hour <= 11) || (hour >= 17 && hour <= 21)) {
        return 2; // Peak
    }
    // Off-peak hours: 22:00-07:59
    if (hour >= 22 || hour <= 7) {
        return 3; // Off-Peak
    }
    // Standard hours: 12:00-16:59
    return 1; // Normal
}

string PricingEngine::getTimeTypeName(int timeType) const {
    if (timeType == 2) return "Peak Hours";
    if (timeType == 3) return "Off-Peak Hours";
    return "Normal Hours";
}

double PricingEngine::getSpeedMultiplier(const string& speedCategory) const {
    if (speedCategory == "Super-Fast") return 1.5;
    if (speedCategory == "Fast") return 1.25;
    return 1.0;
}

double PricingEngine::calculateBill(double energyConsumed, const string& speedCategory,
                                    int timeType, const string& priorityTier) const {
    double baseRate = normalRate;
    if (timeType == 2) baseRate = peakRate;
    else if (timeType == 3) baseRate = offPeakRate;

    double multiplier = getSpeedMultiplier(speedCategory);
    double amount = energyConsumed * baseRate * multiplier;

    // 10% discount for VIP customers
    if (priorityTier == "VIP") {
        amount *= 0.90;
    }
    return amount;
}

double PricingEngine::getNormalRate() const {
    return normalRate;
}

double PricingEngine::getPeakRate() const {
    return peakRate;
}

double PricingEngine::getOffPeakRate() const {
    return offPeakRate;
}

void PricingEngine::loadRates() {
    Utils::ensureDataDirectory();
    ifstream in("data/pricing.dat");
    if (!in.is_open()) {
        return;
    }
    string line;
    if (getline(in, line) && !line.empty()) {
        vector<string> parts = Utils::splitLine(line, '|');
        if (parts.size() >= 3) {
            normalRate = stod(parts[0]);
            peakRate = stod(parts[1]);
            offPeakRate = stod(parts[2]);
        }
    }
    in.close();
}

void PricingEngine::saveRates() const {
    Utils::ensureDataDirectory();
    ofstream out("data/pricing.dat", ios::trunc);
    if (!out.is_open()) {
        return;
    }
    out << normalRate << "|" << peakRate << "|" << offPeakRate << '\n';
    out.close();
}
