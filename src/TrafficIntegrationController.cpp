
#include "TrafficIntegrationController.h"
#include "Rerouting.h"
#include <iostream>

using namespace std;

TrafficIntegrationController::TrafficIntegrationController(
    RoadNetwork& roadNetwork,
    TrafficSignalManager& signals,
    SimulationClock& clock,
    CongestionManager& congestion
)
    : network(roadNetwork),
      signalManager(signals),
      simulationClock(clock),
      congestionManager(congestion) {
}

// ---------------- TRAFFIC SIGNALS ----------------

bool TrafficIntegrationController::InstallTrafficLight(int junctionID) {
    return signalManager.AddTrafficLight(junctionID, network);
}

bool TrafficIntegrationController::ChangeSignal(
    int junctionID,
    SignalColor color
) {
    return signalManager.ChangeSignalManually(junctionID, color);
}

bool TrafficIntegrationController::ActivateEmergencyOverride(
    int junctionID,
    const string& vehicleType
) {
    return signalManager.EmergencySignalOverride(
        junctionID,
        vehicleType
    );
}

// ---------------- SIMULATION CLOCK ----------------

void TrafficIntegrationController::AdvanceOneSecond() {
    simulationClock.AdvanceOneStep(signalManager);
}

void TrafficIntegrationController::AdvanceTime(int seconds) {
    simulationClock.AdvanceMultipleSteps(seconds, signalManager);
}

void TrafficIntegrationController::DisplaySimulationTime() const {
    simulationClock.DisplayClock();
}

// ---------------- ROAD CAPACITY ----------------

bool TrafficIntegrationController::ConfigureRoadCapacity(
    int sourceID,
    int destinationID,
    int capacity
) {
    if (sourceID == destinationID ||
        !network.SearchLocation(sourceID) ||
        !network.SearchLocation(destinationID)) {
        cout << "Invalid source or destination location.\n";
        return false;
    }

    if (capacity <= 0) {
        cout << "Road capacity must be greater than zero.\n";
        return false;
    }

    return congestionManager.setCapacity(
        sourceID,
        destinationID,
        capacity
    );
}

// ---------------- ROAD ENTRY / EXIT ----------------

bool TrafficIntegrationController::RecordVehicleEntry(
    int sourceID,
    int destinationID
) {
    if (congestionManager.vehicleEntered(sourceID, destinationID)) {
        cout << "Vehicle entry recorded successfully.\n";

        if (congestionManager.isCongested(sourceID, destinationID)) {
            cout << "CONGESTION ALERT: Road is HIGHLY congested!\n";
        }

        return true;
    }

    cout << "Entry failed. Road may not be configured or may be full.\n";
    return false;
}

bool TrafficIntegrationController::RecordVehicleExit(
    int sourceID,
    int destinationID
) {
    if (congestionManager.vehicleLeft(sourceID, destinationID)) {
        cout << "Vehicle exit recorded successfully.\n";
        return true;
    }

    cout << "Exit failed. Road may not exist or may have no vehicles.\n";
    return false;
}

// ---------------- CONGESTION INFORMATION ----------------

void TrafficIntegrationController::DisplayRoadCongestion(
    int sourceID,
    int destinationID
) const {
    double density =
        congestionManager.getDensity(sourceID, destinationID);

    if (density < 0) {
        cout << "No capacity information found for this road.\n";
        return;
    }

    cout << "\n========== ROAD CONGESTION ==========\n";
    cout << "Road: " << sourceID << " -> " << destinationID << '\n';
    cout << "Traffic Density: " << density << "%\n";
    cout << "Congestion Level: "
         << congestionManager.getLevel(sourceID, destinationID)
         << '\n';

    cout << "Congestion Detected: "
         << (congestionManager.isCongested(sourceID, destinationID)
                 ? "YES" : "NO")
         << '\n';

    cout << "=====================================\n";
}

void TrafficIntegrationController::DisplayCongestionAlerts() const {
    congestionManager.showAlerts();
}

void TrafficIntegrationController::DisplayBusiestRoad() const {
    congestionManager.showBusiestRoad();
}

void TrafficIntegrationController::DisplayRoadUsage() const {
    congestionManager.showUsageReport();
}

void TrafficIntegrationController::DisplayRoadsSortedByCongestion() const {
    congestionManager.showSortedByCongestion();
}

// ---------------- CONGESTION-AWARE REROUTING ----------------

void TrafficIntegrationController::SuggestCongestionAwareRoute(
    int sourceID,
    int destinationID
) const {
    Rerouting rerouting(network.GetGraph(), &congestionManager);

    rerouting.suggestRoute(sourceID, destinationID);
}
