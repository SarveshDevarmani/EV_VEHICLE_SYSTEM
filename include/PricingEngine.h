#ifndef PRICINGENGINE_H
#define PRICINGENGINE_H

#include <string>

using namespace std;

class PricingEngine {
private:
    double normalRate;
    double peakRate;
    double offPeakRate;

public:
    PricingEngine();

    void setRate(double normal, double peak, double off);
    double calculateCharge(double energyConsumed, int timeType);
    double calculateBill(double energyConsumed, const string& speedCategory,
                         int timeType, const string& priorityTier = "Normal") const;

    int detectTimeType(const string& timeStr) const;
    string getTimeTypeName(int timeType) const;
    double getSpeedMultiplier(const string& speedCategory) const;

    double getNormalRate() const;
    double getPeakRate() const;
    double getOffPeakRate() const;

    void loadRates();
    void saveRates() const;
};

#endif
