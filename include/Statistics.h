#ifndef STATISTICS_H
#define STATISTICS_H

const int MAX_VEHICLES = 500;

struct VehicleRecord {
    int id;
    bool arrived;
};

// Reports and Statistics module.
// Farhan's vehicle module calls registerVehicle() when a vehicle is added
// and removeVehicle() when it is removed.
class StatisticsManager {
private:
    VehicleRecord vehicles[MAX_VEHICLES];
    int count;          // vehicles currently in the simulation
    int everAdded;      // all vehicles ever added

    int findVehicle(int id) const;

public:
    StatisticsManager();

    bool registerVehicle(int id);
    bool removeVehicle(int id);
    bool markArrived(int id);         // called when a vehicle reaches its destination

    int getTotalVehicles() const;     // Feature 9: Total Vehicles
    void showTotalVehicles() const;

    int getArrivedCount() const;      // Feature 10: Vehicles Arrived
    void showVehiclesArrived() const;
};

#endif