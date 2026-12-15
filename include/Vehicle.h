
#ifndef VEHICLE_H
#define VEHICLE_H

#include <string>
#include <vector>

#include "RoadNetwork.h"
#include "Queue.h"

class TrafficDensityManager;

struct VehicleNode {
    int vehicleID;
    std::string vehicleType;
    int currentLocation;
    int destinationLocation;
    int priorityLevel;
    bool routeAssigned;
    bool arrived;
    VehicleNode* next;

    VehicleNode(int id, const std::string& type, int location);
};

struct JunctionQueueNode {
    int junctionID;
    Queue vehicleQueue;
    JunctionQueueNode* next;

    JunctionQueueNode(int id);
};

struct PriorityEntry {
    int vehicleID;
    int priorityLevel;
    unsigned long long arrivalOrder;
};

class VehicleManager {
private:
    VehicleNode* head;
    JunctionQueueNode* junctionHead;
    

    std::vector<PriorityEntry> priorityHeap;
    unsigned long long nextArrivalOrder;

    VehicleNode* FindVehicle(int id) const;

    JunctionQueueNode* FindJunctionQueue(int junctionID) const;

    int GetPriorityLevel(const std::string& vehicleType) const;

    bool HasVehicleInPriorityQueue(int vehicleID) const;

    void HeapifyUp(int index);
    void HeapifyDown(int index);
    void SwapPriorityEntries(int first, int second);
friend class VehicleWaitingManager;
    friend class TrafficDensityManager;

public:
    VehicleManager();
    ~VehicleManager();

    VehicleManager(const VehicleManager&) = delete;
    VehicleManager& operator=(const VehicleManager&) = delete;

    // FEATURE 1: Add Vehicle
    bool AddVehicle(
        int id,
        const std::string& type,
        int locationID,
        RoadNetwork& network
    );

    // FEATURE 2: Remove Vehicle
    bool RemoveVehicle(int id);

    // FEATURE 3: Vehicle Information
    bool DisplayVehicleInformation(int id) const;

    // FEATURE 4: Assign Route
    bool AssignRoute(
        int vehicleID,
        int destinationID,
        RoadNetwork& network
    );

    // FEATURE 5: Vehicle Movement
    bool MoveVehicle(int vehicleID, RoadNetwork& network);

    // FEATURE 6: Junction Vehicle Queue
    bool AddVehicleToJunctionQueue(
        int vehicleID,
        int junctionID,
        RoadNetwork& network
    );

    bool ProcessNextVehicle(int junctionID);

    void DisplayJunctionQueue(int junctionID) const;

    // FEATURE 7: Vehicle Priority Levels
    bool AddVehicleToPriorityQueue(int vehicleID);

    bool ProcessHighestPriorityVehicle();

    void DisplayPriorityQueue() const;

    // FEATURE 8: Track Vehicle Status
    bool TrackVehicleStatus(int vehicleID) const;

    
    // Integration helpers used by SimulationController.
    int PeekNextQueuedVehicleID(int junctionID) {
        JunctionQueueNode* junction = FindJunctionQueue(junctionID);

        if (junction == nullptr || junction->vehicleQueue.IsEmpty()) {
            return -1;
        }

        return junction->vehicleQueue.peek();
    }

    bool IsVehicleArrived(int vehicleID) const {
        VehicleNode* vehicle = FindVehicle(vehicleID);
        return vehicle != nullptr && vehicle->arrived;
    }

    int GetVehicleCurrentLocation(int vehicleID) const {
        VehicleNode* vehicle = FindVehicle(vehicleID);

        if (vehicle == nullptr) {
            return -1;
        }

        return vehicle->currentLocation;
    }
    int GetVehicleDestination(int vehicleID) const {
        VehicleNode* vehicle = FindVehicle(vehicleID);

        if (vehicle == nullptr || !vehicle->routeAssigned) {
            return -1;
        }

        return vehicle->destinationLocation;
    }
};
    

#endif
