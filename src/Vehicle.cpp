
#include "Vehicle.h"
#include <iostream>

using namespace std;

// ============================================
// VEHICLE NODE CONSTRUCTOR
// ============================================

VehicleNode::VehicleNode(
    int id,
    const string& type,
    int location
) {
    vehicleID = id;
    vehicleType = type;
    currentLocation = location;
    destinationLocation = -1;
    priorityLevel = 1;
    routeAssigned = false;
    arrived = false;
    next = nullptr;
}

// ============================================
// JUNCTION QUEUE NODE CONSTRUCTOR
// ============================================

JunctionQueueNode::JunctionQueueNode(int id) {
    junctionID = id;
    next = nullptr;
}

// ============================================
// VEHICLE MANAGER CONSTRUCTOR
// ============================================

VehicleManager::VehicleManager() {
    head = nullptr;
    junctionHead = nullptr;
    nextArrivalOrder = 0;
}

// ============================================
// FIND VEHICLE
// ============================================

VehicleNode* VehicleManager::FindVehicle(int id) const {

    VehicleNode* current = head;

    while (current != nullptr) {
        if (current->vehicleID == id) {
            return current;
        }

        current = current->next;
    }

    return nullptr;
}

// ============================================
// FIND JUNCTION QUEUE
// ============================================

JunctionQueueNode* VehicleManager::FindJunctionQueue(
    int junctionID
) const {

    JunctionQueueNode* current = junctionHead;

    while (current != nullptr) {
        if (current->junctionID == junctionID) {
            return current;
        }

        current = current->next;
    }

    return nullptr;
}

// ============================================
// GET PRIORITY LEVEL
// ============================================

int VehicleManager::GetPriorityLevel(
    const string& vehicleType
) const {

    if (vehicleType == "Ambulance") {
        return 3;
    }

    if (vehicleType == "Bus") {
        return 2;
    }

    return 1;
}

// ============================================
// CHECK PRIORITY QUEUE
// ============================================

bool VehicleManager::HasVehicleInPriorityQueue(
    int vehicleID
) const {

    for (const PriorityEntry& entry : priorityHeap) {
        if (entry.vehicleID == vehicleID) {
            return true;
        }
    }

    return false;
}

// ============================================
// SWAP PRIORITY ENTRIES
// ============================================

void VehicleManager::SwapPriorityEntries(
    int first,
    int second
) {

    PriorityEntry temp = priorityHeap[first];
    priorityHeap[first] = priorityHeap[second];
    priorityHeap[second] = temp;
}

// ============================================
// HEAPIFY UP
// ============================================

void VehicleManager::HeapifyUp(int index) {

    while (index > 0) {

        int parent = (index - 1) / 2;

        bool higherPriority =
            priorityHeap[index].priorityLevel >
            priorityHeap[parent].priorityLevel;

        bool samePriorityEarlier =
            priorityHeap[index].priorityLevel ==
                priorityHeap[parent].priorityLevel &&
            priorityHeap[index].arrivalOrder <
                priorityHeap[parent].arrivalOrder;

        if (higherPriority || samePriorityEarlier) {
            SwapPriorityEntries(index, parent);
            index = parent;
        }
        else {
            break;
        }
    }
}

// ============================================
// HEAPIFY DOWN
// ============================================

void VehicleManager::HeapifyDown(int index) {

    int size = static_cast<int>(priorityHeap.size());

    while (true) {

        int highest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;

        if (left < size) {

            bool leftHigher =
                priorityHeap[left].priorityLevel >
                priorityHeap[highest].priorityLevel;

            bool leftEarlier =
                priorityHeap[left].priorityLevel ==
                    priorityHeap[highest].priorityLevel &&
                priorityHeap[left].arrivalOrder <
                    priorityHeap[highest].arrivalOrder;

            if (leftHigher || leftEarlier) {
                highest = left;
            }
        }

        if (right < size) {

            bool rightHigher =
                priorityHeap[right].priorityLevel >
                priorityHeap[highest].priorityLevel;

            bool rightEarlier =
                priorityHeap[right].priorityLevel ==
                    priorityHeap[highest].priorityLevel &&
                priorityHeap[right].arrivalOrder <
                    priorityHeap[highest].arrivalOrder;

            if (rightHigher || rightEarlier) {
                highest = right;
            }
        }

        if (highest == index) {
            break;
        }

        SwapPriorityEntries(index, highest);
        index = highest;
    }
}

// ============================================
// DESTRUCTOR
// ============================================

VehicleManager::~VehicleManager() {

    VehicleNode* currentVehicle = head;

    while (currentVehicle != nullptr) {
        VehicleNode* temp = currentVehicle;
        currentVehicle = currentVehicle->next;
        delete temp;
    }

    head = nullptr;

    JunctionQueueNode* currentJunction = junctionHead;

    while (currentJunction != nullptr) {
        JunctionQueueNode* temp = currentJunction;
        currentJunction = currentJunction->next;
        delete temp;
    }

    junctionHead = nullptr;
}

// ============================================
// FEATURE 1: ADD VEHICLE
// ============================================

bool VehicleManager::AddVehicle(
    int id,
    const string& type,
    int locationID,
    RoadNetwork& network
) {

    if (id <= 0) {
        cout << "\nInvalid Vehicle ID!\n";
        return false;
    }

    if (FindVehicle(id) != nullptr) {
        cout << "\nVehicle ID Already Exists!\n";
        return false;
    }

    if (
        type != "Car" &&
        type != "Bus" &&
        type != "Motorcycle" &&
        type != "Ambulance"
    ) {
        cout << "\nInvalid Vehicle Type!\n";
        return false;
    }

    if (!network.SearchLocation(locationID)) {
        cout << "\nLocation Does Not Exist!\n";
        return false;
    }

    VehicleNode* newVehicle =
        new VehicleNode(id, type, locationID);

    newVehicle->priorityLevel = GetPriorityLevel(type);
    newVehicle->next = head;
    head = newVehicle;

    cout << "\nVehicle Added Successfully!\n";
    cout << "Vehicle ID: " << id << endl;
    cout << "Vehicle Type: " << type << endl;
    cout << "Current Location: " << locationID << endl;
    cout << "Priority Level: " << newVehicle->priorityLevel << endl;

    return true;
}

// ============================================
// FEATURE 2: REMOVE VEHICLE
// ============================================

bool VehicleManager::RemoveVehicle(int id) {

    VehicleNode* current = head;
    VehicleNode* previous = nullptr;

    while (current != nullptr) {

        if (current->vehicleID == id) {

            JunctionQueueNode* junction = junctionHead;

            while (junction != nullptr) {

                if (junction->vehicleQueue.Contains(id)) {
                    cout << "\nVehicle Is Waiting In A Junction Queue.\n";
                    return false;
                }

                junction = junction->next;
            }

            if (HasVehicleInPriorityQueue(id)) {
                cout << "\nVehicle Is Waiting In Priority Queue.\n";
                return false;
            }

            if (previous == nullptr) {
                head = current->next;
            }
            else {
                previous->next = current->next;
            }

            delete current;

            cout << "\nVehicle Removed Successfully!\n";
            return true;
        }

        previous = current;
        current = current->next;
    }

    cout << "\nVehicle ID Not Found!\n";
    return false;
}

// ============================================
// FEATURE 3: VEHICLE INFORMATION
// ============================================

bool VehicleManager::DisplayVehicleInformation(int id) const {

    VehicleNode* current = FindVehicle(id);

    if (current == nullptr) {
        cout << "\nVehicle ID Not Found!\n";
        return false;
    }

    cout << "\n========== VEHICLE INFORMATION ==========\n";

    cout << "Vehicle ID: " << current->vehicleID << endl;
    cout << "Vehicle Type: " << current->vehicleType << endl;
    cout << "Current Location: " << current->currentLocation << endl;
    cout << "Priority Level: " << current->priorityLevel << endl;

    if (current->routeAssigned) {
        cout << "Destination: " << current->destinationLocation << endl;
        cout << "Status: "
             << (current->arrived ? "Arrived" : "On Route")
             << endl;
    }
    else {
        cout << "Route Status: Not Assigned\n";
    }

    cout << "=========================================\n";

    return true;
}

// ============================================
// FEATURE 4: ASSIGN ROUTE
// ============================================

bool VehicleManager::AssignRoute(
    int vehicleID,
    int destinationID,
    RoadNetwork& network
) {

    VehicleNode* current = FindVehicle(vehicleID);

    if (current == nullptr) {
        cout << "\nVehicle Not Found!\n";
        return false;
    }

    if (!network.SearchLocation(destinationID)) {
        cout << "\nDestination Location Not Found!\n";
        return false;
    }

    if (current->currentLocation == destinationID) {
        cout << "\nVehicle Is Already At Destination!\n";
        return false;
    }

    double distance = network.RouteDistance(
        current->currentLocation,
        destinationID
    );

    if (distance < 0) {
        cout << "\nNo Valid Route Available!\n";
        return false;
    }

    current->destinationLocation = destinationID;
    current->routeAssigned = true;
    current->arrived = false;

    cout << "\n========== ROUTE ASSIGNED ==========\n";
    cout << "Vehicle ID: " << vehicleID << endl;
    cout << "Starting Location: " << current->currentLocation << endl;
    cout << "Destination: " << destinationID << endl;
    cout << "Shortest Distance: " << distance << " km" << endl;
    cout << "====================================\n";

    return true;
}

// ============================================
// FEATURE 5: VEHICLE MOVEMENT
// ============================================

bool VehicleManager::MoveVehicle(
    int vehicleID,
    RoadNetwork& network
) {

    VehicleNode* current = FindVehicle(vehicleID);

    if (current == nullptr) {
        cout << "\nVehicle ID Not Found!\n";
        return false;
    }

    if (!current->routeAssigned) {
        cout << "\nNo Route Assigned To This Vehicle!\n";
        return false;
    }

    if (current->arrived) {
        cout << "\nVehicle Has Already Arrived!\n";
        return false;
    }

    int nextLocation = network.GetNextLocation(
        current->currentLocation,
        current->destinationLocation
    );

    if (nextLocation == -1) {
        cout << "\nNo Valid Route Available!\n";
        return false;
    }

    int previousLocation = current->currentLocation;
    current->currentLocation = nextLocation;

    cout << "\n========== VEHICLE MOVEMENT ==========\n";
    cout << "Vehicle ID: " << current->vehicleID << endl;
    cout << "Previous Location: " << previousLocation << endl;
    cout << "Current Location: " << current->currentLocation << endl;

    if (current->currentLocation == current->destinationLocation) {
        current->arrived = true;
        cout << "\nDestination Reached Successfully!\n";
    }
    else {
        cout << "\nVehicle Is Moving Toward Destination!\n";
    }

    cout << "======================================\n";

    return true;
}

// ============================================
// FEATURE 6: ADD VEHICLE TO JUNCTION QUEUE
// ============================================

bool VehicleManager::AddVehicleToJunctionQueue(
    int vehicleID,
    int junctionID,
    RoadNetwork& network
) {

    VehicleNode* vehicle = FindVehicle(vehicleID);

    if (vehicle == nullptr) {
        cout << "\nVehicle Not Found!\n";
        return false;
    }

    if (!network.SearchLocation(junctionID)) {
        cout << "\nJunction Location Does Not Exist!\n";
        return false;
    }

    if (vehicle->currentLocation != junctionID) {
        cout << "\nVehicle Is Not Present At This Junction!\n";
        return false;
    }

    if (vehicle->arrived) {
        cout << "\nVehicle Has Already Arrived!\n";
        return false;
    }

    JunctionQueueNode* junction = junctionHead;

    while (junction != nullptr) {

        if (junction->vehicleQueue.Contains(vehicleID)) {
            cout << "\nVehicle Is Already Waiting In A Queue!\n";
            return false;
        }

        junction = junction->next;
    }

    junction = FindJunctionQueue(junctionID);

    if (junction == nullptr) {
        junction = new JunctionQueueNode(junctionID);
        junction->next = junctionHead;
        junctionHead = junction;
    }

    junction->vehicleQueue.Enqueue(vehicleID);

    cout << "\nVehicle Added To Junction Queue Successfully!\n";
    cout << "Junction ID: " << junctionID << endl;
    cout << "Vehicle ID: " << vehicleID << endl;

    return true;
}

// ============================================
// FEATURE 6: PROCESS NEXT VEHICLE
// ============================================

bool VehicleManager::ProcessNextVehicle(int junctionID) {

    JunctionQueueNode* junction =
        FindJunctionQueue(junctionID);

    if (junction == nullptr || junction->vehicleQueue.IsEmpty()) {
        cout << "\nNo Vehicles Waiting At This Junction!\n";
        return false;
    }

    int vehicleID = junction->vehicleQueue.peek();
    VehicleNode* vehicle = FindVehicle(vehicleID);

    junction->vehicleQueue.Dequeue();

    if (vehicle == nullptr) {
        cout << "\nVehicle Record Not Found. Queue Entry Removed.\n";
        return false;
    }

    cout << "\n========== JUNCTION QUEUE ==========\n";
    cout << "Junction ID: " << junctionID << endl;
    cout << "Next Vehicle To Proceed: " << vehicleID << endl;
    cout << "Vehicle Type: " << vehicle->vehicleType << endl;
    cout << "Vehicle Removed From Waiting Queue.\n";
    cout << "====================================\n";

    return true;
}

// ============================================
// FEATURE 6: DISPLAY JUNCTION QUEUE
// ============================================

void VehicleManager::DisplayJunctionQueue(int junctionID) const {

    JunctionQueueNode* junction =
        FindJunctionQueue(junctionID);

    cout << "\n========== JUNCTION QUEUE ==========\n";
    cout << "Junction ID: " << junctionID << endl;

    if (junction == nullptr) {
        cout << "No Queue Exists For This Junction.\n";
        cout << "====================================\n";
        return;
    }

    junction->vehicleQueue.Display();

    cout << "====================================\n";
}

// ============================================
// FEATURE 7: ADD VEHICLE TO PRIORITY QUEUE
// ============================================

bool VehicleManager::AddVehicleToPriorityQueue(int vehicleID) {

    VehicleNode* vehicle = FindVehicle(vehicleID);

    if (vehicle == nullptr) {
        cout << "\nVehicle ID Not Found!\n";
        return false;
    }

    if (HasVehicleInPriorityQueue(vehicleID)) {
        cout << "\nVehicle Is Already In Priority Queue!\n";
        return false;
    }

    PriorityEntry entry;

    entry.vehicleID = vehicleID;
    entry.priorityLevel = vehicle->priorityLevel;
    entry.arrivalOrder = nextArrivalOrder++;

    priorityHeap.push_back(entry);

    HeapifyUp(static_cast<int>(priorityHeap.size()) - 1);

    cout << "\nVehicle Added To Priority Queue Successfully!\n";
    cout << "Vehicle ID: " << vehicleID << endl;
    cout << "Priority Level: " << vehicle->priorityLevel << endl;

    return true;
}

// ============================================
// FEATURE 7: PROCESS HIGHEST PRIORITY VEHICLE
// ============================================

bool VehicleManager::ProcessHighestPriorityVehicle() {

    if (priorityHeap.empty()) {
        cout << "\nPriority Queue Is Empty!\n";
        return false;
    }

    PriorityEntry highest = priorityHeap[0];

    priorityHeap[0] = priorityHeap.back();
    priorityHeap.pop_back();

    if (!priorityHeap.empty()) {
        HeapifyDown(0);
    }

    VehicleNode* vehicle = FindVehicle(highest.vehicleID);

    if (vehicle == nullptr) {
        cout << "\nVehicle Record Not Found!\n";
        return false;
    }

    cout << "\n======= PRIORITY VEHICLE PROCESSED =======\n";
    cout << "Vehicle ID: " << vehicle->vehicleID << endl;
    cout << "Vehicle Type: " << vehicle->vehicleType << endl;
    cout << "Priority Level: " << vehicle->priorityLevel << endl;
    cout << "==========================================\n";

    return true;
}

// ============================================
// FEATURE 7: DISPLAY PRIORITY QUEUE
// ============================================

void VehicleManager::DisplayPriorityQueue() const {

    if (priorityHeap.empty()) {
        cout << "\nPriority Queue Is Empty!\n";
        return;
    }

    cout << "\n========== VEHICLE PRIORITY QUEUE ==========\n";

    for (const PriorityEntry& entry : priorityHeap) {

        VehicleNode* vehicle = FindVehicle(entry.vehicleID);

        if (vehicle == nullptr) {
            continue;
        }

        cout << "Vehicle ID: " << vehicle->vehicleID << endl;
        cout << "Vehicle Type: " << vehicle->vehicleType << endl;
        cout << "Priority Level: " << vehicle->priorityLevel << endl;
        cout << "-------------------------------------------\n";
    }

    cout << "============================================\n";
}

// ============================================
// FEATURE 8: TRACK VEHICLE STATUS
// ============================================

bool VehicleManager::TrackVehicleStatus(int vehicleID) const {

    // Find vehicle record
    VehicleNode* vehicle = FindVehicle(vehicleID);

    if (vehicle == nullptr) {
        cout << "\nVehicle ID Not Found!\n";
        return false;
    }

    // Determine junction waiting status
    bool isWaitingAtJunction = false;
    int waitingJunctionID = -1;

    JunctionQueueNode* junction = junctionHead;

    while (junction != nullptr) {

        if (junction->vehicleQueue.Contains(vehicleID)) {
            isWaitingAtJunction = true;
            waitingJunctionID = junction->junctionID;
            break;
        }

        junction = junction->next;
    }

    // Determine priority queue status
    bool isInPriorityQueue =
        HasVehicleInPriorityQueue(vehicleID);

    // Display tracking information
    cout << "\n========== VEHICLE STATUS TRACKING ==========\n";

    cout << "Vehicle ID: "
         << vehicle->vehicleID << endl;

    cout << "Vehicle Type: "
         << vehicle->vehicleType << endl;

    cout << "Current Location: "
         << vehicle->currentLocation << endl;

    cout << "Priority Level: "
         << vehicle->priorityLevel << endl;

    if (vehicle->priorityLevel == 3) {
        cout << "Priority Category: HIGH (Emergency)\n";
    }
    else if (vehicle->priorityLevel == 2) {
        cout << "Priority Category: MEDIUM\n";
    }
    else {
        cout << "Priority Category: NORMAL\n";
    }

    cout << "\n---------- ROUTE INFORMATION ----------\n";

    if (vehicle->routeAssigned) {

        cout << "Route Assigned: Yes\n";

        cout << "Destination: "
             << vehicle->destinationLocation << endl;

        if (vehicle->arrived) {
            cout << "Movement Status: ARRIVED\n";
        }
        else {
            cout << "Movement Status: ON ROUTE\n";
        }
    }
    else {
        cout << "Route Assigned: No\n";
        cout << "Movement Status: NOT STARTED\n";
    }

    cout << "\n---------- QUEUE INFORMATION ----------\n";

    if (isWaitingAtJunction) {

        cout << "Junction Queue Status: WAITING\n";

        cout << "Waiting Junction ID: "
             << waitingJunctionID << endl;
    }
    else {
        cout << "Junction Queue Status: NOT WAITING\n";
    }

    if (isInPriorityQueue) {
        cout << "Priority Queue Status: WAITING FOR PRIORITY PROCESSING\n";
    }
    else {
        cout << "Priority Queue Status: NOT IN PRIORITY QUEUE\n";
    }

    cout << "=============================================\n";

    return true;
}
