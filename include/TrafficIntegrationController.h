
#ifndef TRAFFIC_INTEGRATION_CONTROLLER_H
#define TRAFFIC_INTEGRATION_CONTROLLER_H

#include "RoadNetwork.h"
#include "TrafficSignal.h"
#include "SimulationClock.h"
#include "Congestion.h"

class TrafficIntegrationController {
private:
    RoadNetwork& network;
    TrafficSignalManager& signalManager;
    SimulationClock& simulationClock;
    CongestionManager& congestionManager;

public:
    TrafficIntegrationController(
        RoadNetwork& roadNetwork,
        TrafficSignalManager& signals,
        SimulationClock& clock,
        CongestionManager& congestion
    );

    // Traffic signals
    bool InstallTrafficLight(int junctionID);
    bool ChangeSignal(int junctionID, SignalColor color);
    bool ActivateEmergencyOverride(
        int junctionID,
        const std::string& vehicleType
    );

    // Simulation clock
    void AdvanceOneSecond();
    void AdvanceTime(int seconds);
    void DisplaySimulationTime() const;

    // Road capacity and congestion
    bool ConfigureRoadCapacity(
        int sourceID,
        int destinationID,
        int capacity
    );

    bool RecordVehicleEntry(int sourceID, int destinationID);
    bool RecordVehicleExit(int sourceID, int destinationID);

    void DisplayRoadCongestion(int sourceID, int destinationID) const;
    void DisplayCongestionAlerts() const;
    void DisplayBusiestRoad() const;
    void DisplayRoadUsage() const;
    void DisplayRoadsSortedByCongestion() const;

    // Congestion-aware rerouting
    void SuggestCongestionAwareRoute(
        int sourceID,
        int destinationID
    ) const;
};

#endif
