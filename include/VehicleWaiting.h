#ifndef VEHICLE_WAITING_H
#define VEHICLE_WAITING_H

#include "Vehicle.h"

class VehicleWaitingManager {
public:

    // FEATURE 26: Total Vehicles Waiting
    int GetTotalWaitingVehicles(
        const VehicleManager& vehicleManager
    ) const;

    // Count waiting vehicles at a specific junction
    int GetWaitingVehiclesAtJunction(
        int junctionID,
        const VehicleManager& vehicleManager
    ) const;

    // Display all waiting vehicles
    void DisplayVehiclesWaiting(
        const VehicleManager& vehicleManager
    ) const;
};

#endif