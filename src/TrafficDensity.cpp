
#include "TrafficDensity.h"
#include <iostream>

using namespace std;

// FEATURE 16: Count vehicles expected to use a selected road next
int TrafficDensityManager::CountVehiclesForRoad(
    int sourceID,
    int destinationID,
    const VehicleManager& vehicleManager,
    RoadNetwork& network
) const {

    int vehicleCount = 0;

    VehicleNode* current = vehicleManager.head;

    while (current != nullptr) {

        // Only count vehicles that have an active route
        if (
            current->routeAssigned &&
            !current->arrived &&
            current->currentLocation == sourceID
        ) {

            // Find the next location on the vehicle's route
            int nextLocation = network.GetNextLocation(
                current->currentLocation,
                current->destinationLocation
            );

            // Check whether the next road matches the selected road
            if (nextLocation == destinationID) {
                vehicleCount++;
            }
        }

        current = current->next;
    }

    return vehicleCount;
}

// FEATURE 16: Display traffic density for a selected road
bool TrafficDensityManager::DisplayRoadDensity(
    int sourceID,
    int destinationID,
    const VehicleManager& vehicleManager,
    RoadNetwork& network
) const {

    // Validate source location
    if (!network.SearchLocation(sourceID)) {
        cout << "\nSource Location Does Not Exist!" << endl;
        return false;
    }

    // Validate destination location
    if (!network.SearchLocation(destinationID)) {
        cout << "\nDestination Location Does Not Exist!" << endl;
        return false;
    }

    if (sourceID == destinationID) {
        cout << "\nSource And Destination Cannot Be The Same!"
             << endl;
        return false;
    }

    // Count vehicles expected to use this road next
    int density = CountVehiclesForRoad(
        sourceID,
        destinationID,
        vehicleManager,
        network
    );

    cout << "\n========== TRAFFIC DENSITY ==========" << endl;

    cout << "Road: "
         << sourceID << " -> " << destinationID << endl;

    cout << "Vehicles Expected On This Road: "
         << density << endl;

    if (density == 0) {
        cout << "Traffic Status: NO UPCOMING VEHICLES" << endl;
    }
    else {
        cout << "Traffic Status: VEHICLES APPROACHING" << endl;
    }

    cout << "=====================================" << endl;

    return true;
}
