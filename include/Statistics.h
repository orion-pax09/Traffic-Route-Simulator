
#ifndef STATISTICS_H
#define STATISTICS_H

const int MAX_VEHICLES = 500;

struct VehicleRecord {
    int id;
    bool arrived;
};

class StatisticsManager {
private:
    VehicleRecord vehicles[MAX_VEHICLES];
    int count;
    int everAdded;

    int findVehicle(int id) const;

public:
    StatisticsManager();

    bool registerVehicle(int id);
    bool removeVehicle(int id);
    bool markArrived(int id);

    // FEATURE 9: Total Vehicles
    int getTotalVehicles() const;
    void showTotalVehicles() const;

    // FEATURE 10: Vehicles Arrived
    int getArrivedCount() const;
    void showVehiclesArrived() const;

    // FEATURE 23: Traffic Statistics Summary
    void showTrafficStatisticsSummary() const;
};

#endif
