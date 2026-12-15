
#ifndef SIMULATION_CONTROLLER_H
#define SIMULATION_CONTROLLER_H

#include <string>
#include <vector>

#include "Vehicle.h"
#include "WaitingTime.h"
#include "TravelTime.h"
#include "Statistics.h"
#include "SimulationClock.h"
#include "Congestion.h"

struct ActiveRoadRecord {
    int vehicleID;
    int sourceID;
    int destinationID;
};

class SimulationController {
private:
    VehicleManager& vehicleManager;
    WaitingTimeManager& waitingManager;
    TravelTimeManager& travelManager;
    StatisticsManager& statisticsManager;
    SimulationClock& simulationClock;
    CongestionManager& congestionManager;

    std::vector<ActiveRoadRecord> activeRoads;

    int FindActiveRoad(int vehicleID) const;

public:
    SimulationController(
        VehicleManager& vehicles,
        WaitingTimeManager& waiting,
        TravelTimeManager& travel,
        StatisticsManager& statistics,
        SimulationClock& clock,
        CongestionManager& congestion
    );

    bool AddVehicle(
        int id,
        const std::string& type,
        int locationID,
        RoadNetwork& network
    );

    bool RemoveVehicle(int id);

    bool AssignRoute(
        int vehicleID,
        int destinationID,
        RoadNetwork& network
    );

    bool MoveVehicle(
        int vehicleID,
        RoadNetwork& network
    );

    // Mark the current road traversal as completed.
    bool CompleteRoadTraversal(int vehicleID);

    bool AddVehicleToJunctionQueue(
        int vehicleID,
        int junctionID,
        RoadNetwork& network
    );

    bool ProcessNextVehicle(int junctionID);

    void DisplayActiveRoads() const;
};

#endif
