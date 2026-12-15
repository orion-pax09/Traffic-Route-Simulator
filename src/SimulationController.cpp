
#include "SimulationController.h"

#include <iostream>

using namespace std;

SimulationController::SimulationController(
    VehicleManager& vehicles,
    WaitingTimeManager& waiting,
    TravelTimeManager& travel,
    StatisticsManager& statistics,
    SimulationClock& clock,
    CongestionManager& congestion
)
    : vehicleManager(vehicles),
      waitingManager(waiting),
      travelManager(travel),
      statisticsManager(statistics),
      simulationClock(clock),
      congestionManager(congestion) {
}

// Find active road record for a vehicle.
int SimulationController::FindActiveRoad(int vehicleID) const {
    for (int i = 0; i < static_cast<int>(activeRoads.size()); ++i) {
        if (activeRoads[i].vehicleID == vehicleID) {
            return i;
        }
    }

    return -1;
}

// Add vehicle and register statistics.
bool SimulationController::AddVehicle(
    int id,
    const string& type,
    int locationID,
    RoadNetwork& network
) {
    if (!vehicleManager.AddVehicle(id, type, locationID, network)) {
        return false;
    }

    if (!statisticsManager.registerVehicle(id)) {
        cout << "Statistics registration failed. Rolling back vehicle addition.\n";
        vehicleManager.RemoveVehicle(id);
        return false;
    }

    return true;
}

// Remove vehicle and update statistics.
bool SimulationController::RemoveVehicle(int id) {
    if (FindActiveRoad(id) != -1) {
        cout << "Vehicle is currently occupying a road. Complete its traversal first.\n";
        return false;
    }

    if (!vehicleManager.RemoveVehicle(id)) {
        return false;
    }

    statisticsManager.removeVehicle(id);
    return true;
}

// Assign route and start journey timer.
bool SimulationController::AssignRoute(
    int vehicleID,
    int destinationID,
    RoadNetwork& network
) {
    if (FindActiveRoad(vehicleID) != -1) {
        cout << "Complete the current road traversal before assigning another route.\n";
        return false;
    }

    if (!vehicleManager.AssignRoute(vehicleID, destinationID, network)) {
        return false;
    }

    if (!travelManager.StartJourney(
            vehicleID,
            simulationClock.GetTotalSeconds())) {
        cout << "Warning: Journey timer could not start.\n";
        return false;
    }

    return true;
}

// Move vehicle and register road occupancy.
bool SimulationController::MoveVehicle(
    int vehicleID,
    RoadNetwork& network
) {
    if (FindActiveRoad(vehicleID) != -1) {
        cout << "Vehicle is already occupying a road. Complete its traversal first.\n";
        return false;
    }

    const int sourceID =
        vehicleManager.GetVehicleCurrentLocation(vehicleID);

    const int finalDestination =
        vehicleManager.GetVehicleDestination(vehicleID);

    if (sourceID == -1 || finalDestination == -1) {
        cout << "Vehicle not found or no route assigned.\n";
        return false;
    }

    const int nextLocation =
        network.GetNextLocation(sourceID, finalDestination);

    if (nextLocation == -1) {
        cout << "No valid next location found.\n";
        return false;
    }

    // Reserve road capacity before moving.
    if (!congestionManager.vehicleEntered(sourceID, nextLocation)) {
        cout << "Road entry rejected. Configure road capacity or check available capacity.\n";
        return false;
    }

    // Release reserved capacity if movement fails.
    if (!vehicleManager.MoveVehicle(vehicleID, network)) {
        congestionManager.vehicleLeft(sourceID, nextLocation);
        return false;
    }

    activeRoads.push_back({vehicleID, sourceID, nextLocation});

    cout << "\nRoad occupancy registered.\n";
    cout << "Vehicle ID: " << vehicleID << '\n';
    cout << "Road: " << sourceID << " -> " << nextLocation << '\n';

    // Complete journey statistics if destination is reached.
    if (vehicleManager.IsVehicleArrived(vehicleID)) {
        const long long now = simulationClock.GetTotalSeconds();

        travelManager.CompleteJourney(vehicleID, now);
        statisticsManager.markArrived(vehicleID);
    }

    return true;
}

// Release road capacity.
bool SimulationController::CompleteRoadTraversal(int vehicleID) {
    const int index = FindActiveRoad(vehicleID);

    if (index == -1) {
        cout << "No active road traversal found for this vehicle.\n";
        return false;
    }

    const ActiveRoadRecord record = activeRoads[index];

    if (!congestionManager.vehicleLeft(
            record.sourceID,
            record.destinationID)) {
        cout << "Could not release road occupancy.\n";
        return false;
    }

    activeRoads.erase(activeRoads.begin() + index);

    cout << "\nRoad traversal completed.\n";
    cout << "Vehicle ID: " << vehicleID << '\n';
    cout << "Released road: " << record.sourceID
         << " -> " << record.destinationID << '\n';

    return true;
}

// Add vehicle to junction queue and start waiting timer.
bool SimulationController::AddVehicleToJunctionQueue(
    int vehicleID,
    int junctionID,
    RoadNetwork& network
) {
    if (!vehicleManager.AddVehicleToJunctionQueue(
            vehicleID, junctionID, network)) {
        return false;
    }

    if (!waitingManager.StartWaiting(
            vehicleID,
            junctionID,
            simulationClock.GetTotalSeconds())) {
        cout << "Warning: Vehicle is queued, but waiting-time tracking did not start.\n";
    }

    return true;
}

// Process next vehicle and stop waiting timer.
bool SimulationController::ProcessNextVehicle(int junctionID) {
    const int vehicleID =
        vehicleManager.PeekNextQueuedVehicleID(junctionID);

    if (vehicleID == -1) {
        cout << "No vehicles waiting at this junction.\n";
        return false;
    }

    if (!vehicleManager.ProcessNextVehicle(junctionID)) {
        return false;
    }

    if (!waitingManager.StopWaiting(
            vehicleID,
            simulationClock.GetTotalSeconds())) {
        cout << "Warning: Vehicle was processed, but no waiting-time record was found.\n";
    }

    return true;
}

// Display active road occupancy.
void SimulationController::DisplayActiveRoads() const {
    cout << "\n========== ACTIVE ROAD OCCUPANCY ==========\n";

    if (activeRoads.empty()) {
        cout << "No vehicles are currently occupying roads.\n";
        cout << "============================================\n";
        return;
    }

    for (const ActiveRoadRecord& record : activeRoads) {
        cout << "Vehicle ID: " << record.vehicleID
             << " | Road: " << record.sourceID
             << " -> " << record.destinationID << '\n';
    }

    cout << "============================================\n";
}
