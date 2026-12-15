#include "VehicleWaiting.h"
#include <iostream>

using namespace std;

// ============================================
// FEATURE 26: TOTAL VEHICLES WAITING
// ============================================

int VehicleWaitingManager::GetTotalWaitingVehicles(
    const VehicleManager& vehicleManager
) const {

    int totalWaiting = 0;

    VehicleNode* vehicle = vehicleManager.head;

    while (vehicle != nullptr) {

        JunctionQueueNode* junction =
            vehicleManager.junctionHead;

        bool isWaiting = false;

        while (junction != nullptr) {

            if (junction->vehicleQueue.Contains(
                vehicle->vehicleID
            )) {
                isWaiting = true;
                break;
            }

            junction = junction->next;
        }

        if (isWaiting) {
            totalWaiting++;
        }

        vehicle = vehicle->next;
    }

    return totalWaiting;
}

// ============================================
// COUNT VEHICLES AT A SPECIFIC JUNCTION
// ============================================

int VehicleWaitingManager::GetWaitingVehiclesAtJunction(
    int junctionID,
    const VehicleManager& vehicleManager
) const {

    JunctionQueueNode* junction =
        vehicleManager.junctionHead;

    while (junction != nullptr) {

        if (junction->junctionID == junctionID) {
            break;
        }

        junction = junction->next;
    }

    if (junction == nullptr) {
        return 0;
    }

    int waitingCount = 0;

    VehicleNode* vehicle = vehicleManager.head;

    while (vehicle != nullptr) {

        if (junction->vehicleQueue.Contains(
            vehicle->vehicleID
        )) {
            waitingCount++;
        }

        vehicle = vehicle->next;
    }

    return waitingCount;
}

// ============================================
// DISPLAY VEHICLES WAITING
// ============================================

void VehicleWaitingManager::DisplayVehiclesWaiting(
    const VehicleManager& vehicleManager
) const {

    cout << "\n";
    cout << "========================================\n";
    cout << "          VEHICLES WAITING              \n";
    cout << "========================================\n";

    int totalWaiting =
        GetTotalWaitingVehicles(vehicleManager);

    cout << "Total Vehicles Waiting: "
         << totalWaiting << endl;

    if (totalWaiting == 0) {

        cout << "\nNo Vehicles Are Waiting At Junctions.\n";
        cout << "========================================\n";

        return;
    }

    JunctionQueueNode* junction =
        vehicleManager.junctionHead;

    while (junction != nullptr) {

        int junctionCount =
            GetWaitingVehiclesAtJunction(
                junction->junctionID,
                vehicleManager
            );

        if (junctionCount > 0) {

            cout << "\nJunction ID: "
                 << junction->junctionID << endl;

            cout << "Waiting Vehicles: "
                 << junctionCount << endl;

            cout << "Vehicle IDs: ";

            VehicleNode* vehicle = vehicleManager.head;

            while (vehicle != nullptr) {

                if (junction->vehicleQueue.Contains(
                    vehicle->vehicleID
                )) {
                    cout << vehicle->vehicleID << " ";
                }

                vehicle = vehicle->next;
            }

            cout << endl;
        }

        junction = junction->next;
    }

    cout << "========================================\n";
}