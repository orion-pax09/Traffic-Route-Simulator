
#ifndef TRAFFIC_DENSITY_H
#define TRAFFIC_DENSITY_H

#include "Vehicle.h"
#include "RoadNetwork.h"

class TrafficDensityManager {
public:
    // FEATURE 16: Traffic Density

    int CountVehiclesForRoad(
        int sourceID,
        int destinationID,
        const VehicleManager& vehicleManager,
        RoadNetwork& network
    ) const;

    bool DisplayRoadDensity(
        int sourceID,
        int destinationID,
        const VehicleManager& vehicleManager,
        RoadNetwork& network
    ) const;
};

#endif
