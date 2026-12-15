
#include "TrafficSignal.h"
#include <iostream>
#include <algorithm>
#include <cctype>

using namespace std;

// TrafficSignalNode constructor
TrafficSignalNode::TrafficSignalNode(int id) {
    junctionID = id;
    currentColor = SignalColor::RED;
    remainingSeconds = 30;
    next = nullptr;
}

// TrafficSignalManager constructor
TrafficSignalManager::TrafficSignalManager() {
    head = nullptr;
}

// Destructor
TrafficSignalManager::~TrafficSignalManager() {
    TrafficSignalNode* current = head;

    while (current != nullptr) {
        TrafficSignalNode* temp = current;
        current = current->next;
        delete temp;
    }

    head = nullptr;
}

// Find signal by junction ID
TrafficSignalNode* TrafficSignalManager::FindSignal(int junctionID) const {
    TrafficSignalNode* current = head;

    while (current != nullptr) {
        if (current->junctionID == junctionID) {
            return current;
        }

        current = current->next;
    }

    return nullptr;
}

// Convert signal color into text
string TrafficSignalManager::GetColorName(SignalColor color) const {
    switch (color) {
        case SignalColor::RED:
            return "RED";

        case SignalColor::YELLOW:
            return "YELLOW";

        case SignalColor::GREEN:
            return "GREEN";

        default:
            return "UNKNOWN";
    }
}

// Return duration for each signal color
int TrafficSignalManager::GetDuration(SignalColor color) const {
    switch (color) {
        case SignalColor::RED:
            return 30;

        case SignalColor::GREEN:
            return 30;

        case SignalColor::YELLOW:
            return 5;

        default:
            return 30;
    }
}

// Switch signal to the next color
void TrafficSignalManager::SwitchToNextColor(TrafficSignalNode* signal) {
    if (signal == nullptr) {
        return;
    }

    switch (signal->currentColor) {
        case SignalColor::RED:
            signal->currentColor = SignalColor::GREEN;
            break;

        case SignalColor::GREEN:
            signal->currentColor = SignalColor::YELLOW;
            break;

        case SignalColor::YELLOW:
            signal->currentColor = SignalColor::RED;
            break;
    }

    signal->remainingSeconds = GetDuration(signal->currentColor);
}

// Feature 9: Add traffic light
bool TrafficSignalManager::AddTrafficLight(
    int junctionID,
    RoadNetwork& network
) {
    if (junctionID < 0) {
        cout << "Invalid junction ID!" << endl;
        return false;
    }

    if (!network.SearchLocation(junctionID)) {
        cout << "Junction does not exist in the road network!" << endl;
        return false;
    }

    if (FindSignal(junctionID) != nullptr) {
        cout << "Traffic light already exists at this junction!" << endl;
        return false;
    }

    TrafficSignalNode* newSignal = new TrafficSignalNode(junctionID);

    newSignal->next = head;
    head = newSignal;

    cout << "Traffic light added successfully at Junction "
         << junctionID << "." << endl;

    cout << "Initial Signal: RED" << endl;
    cout << "Initial Duration: 30 seconds" << endl;

    return true;
}

// Feature 9: Display one traffic light
bool TrafficSignalManager::DisplayTrafficLight(int junctionID) const {
    TrafficSignalNode* signal = FindSignal(junctionID);

    if (signal == nullptr) {
        cout << "No traffic light found at Junction "
             << junctionID << "." << endl;
        return false;
    }

    cout << "\n----- Traffic Signal Information -----" << endl;
    cout << "Junction ID: " << signal->junctionID << endl;
    cout << "Signal Color: "
         << GetColorName(signal->currentColor) << endl;
    cout << "Remaining Time: "
         << signal->remainingSeconds << " seconds" << endl;

    return true;
}

// Feature 9: Display all traffic lights
void TrafficSignalManager::DisplayAllTrafficLights() const {
    if (head == nullptr) {
        cout << "No traffic lights are currently installed." << endl;
        return;
    }

    TrafficSignalNode* current = head;

    cout << "\n----- All Traffic Signals -----" << endl;

    while (current != nullptr) {
        cout << "Junction " << current->junctionID
             << " : " << GetColorName(current->currentColor)
             << " | Remaining: " << current->remainingSeconds
             << " seconds" << endl;

        current = current->next;
    }
}

// Get current signal color
SignalColor TrafficSignalManager::GetSignalColor(int junctionID) const {
    TrafficSignalNode* signal = FindSignal(junctionID);

    if (signal == nullptr) {
        return SignalColor::RED;
    }

    return signal->currentColor;
}

// Check whether traffic light exists
bool TrafficSignalManager::HasTrafficLight(int junctionID) const {
    return FindSignal(junctionID) != nullptr;
}

// Feature 10: Manually change signal
bool TrafficSignalManager::ChangeSignalManually(
    int junctionID,
    SignalColor newColor
) {
    TrafficSignalNode* signal = FindSignal(junctionID);

    if (signal == nullptr) {
        cout << "Error: No traffic light installed at Junction "
             << junctionID << "." << endl;
        return false;
    }

    if (newColor != SignalColor::RED &&
        newColor != SignalColor::YELLOW &&
        newColor != SignalColor::GREEN) {

        cout << "Error: Invalid signal color!" << endl;
        return false;
    }

    if (signal->currentColor == newColor) {
        cout << "Junction " << junctionID
             << " signal is already "
             << GetColorName(newColor) << "." << endl;

        return true;
    }

    SignalColor oldColor = signal->currentColor;

    signal->currentColor = newColor;
    signal->remainingSeconds = GetDuration(newColor);

    cout << "\nTraffic signal changed manually!" << endl;
    cout << "Junction ID: " << junctionID << endl;
    cout << "Previous Signal: " << GetColorName(oldColor) << endl;
    cout << "New Signal: " << GetColorName(newColor) << endl;
    cout << "Duration: " << signal->remainingSeconds
         << " seconds" << endl;

    return true;
}

// Feature 11: Automatically advance traffic signals
void TrafficSignalManager::AdvanceAutomaticSignals(int elapsedSeconds) {
    if (elapsedSeconds <= 0) {
        cout << "Elapsed time must be greater than zero." << endl;
        return;
    }

    if (head == nullptr) {
        cout << "No traffic lights are available for automatic switching."
             << endl;
        return;
    }

    TrafficSignalNode* current = head;

    cout << "\n----- Automatic Signal Update -----" << endl;

    while (current != nullptr) {
        int oldRemaining = current->remainingSeconds;

        current->remainingSeconds -= elapsedSeconds;

        while (current->remainingSeconds <= 0) {
            int extraTime = -current->remainingSeconds;

            SwitchToNextColor(current);

            current->remainingSeconds -= extraTime;
        }

        cout << "Junction " << current->junctionID
             << ": " << GetColorName(current->currentColor)
             << " | Remaining: " << current->remainingSeconds
             << " seconds";

        if (elapsedSeconds >= oldRemaining) {
            cout << " | Signal switched automatically";
        }

        cout << endl;

        current = current->next;
    }
}

// Feature 12: Display timer for one junction
bool TrafficSignalManager::DisplaySignalTimer(int junctionID) const {
    TrafficSignalNode* signal = FindSignal(junctionID);

    if (signal == nullptr) {
        cout << "No traffic light found at Junction "
             << junctionID << "." << endl;
        return false;
    }

    cout << "\n----- Traffic Signal Timer -----" << endl;
    cout << "Junction ID: " << signal->junctionID << endl;
    cout << "Current Signal: "
         << GetColorName(signal->currentColor) << endl;
    cout << "Remaining Time: "
         << signal->remainingSeconds << " seconds" << endl;

    return true;
}

// Feature 12: Display timers for all junctions
void TrafficSignalManager::DisplayAllSignalTimers() const {
    if (head == nullptr) {
        cout << "No traffic signal timers are available." << endl;
        return;
    }

    TrafficSignalNode* current = head;

    cout << "\n----- All Traffic Signal Timers -----" << endl;

    while (current != nullptr) {
        cout << "Junction ID: " << current->junctionID << endl;
        cout << "Signal: "
             << GetColorName(current->currentColor) << endl;
        cout << "Time Remaining: "
             << current->remainingSeconds << " seconds" << endl;
        cout << "-----------------------------------" << endl;

        current = current->next;
    }
}

// Feature 13: Manage one junction
bool TrafficSignalManager::ManageJunction(
    int junctionID,
    RoadNetwork& network
) const {
    if (junctionID < 0 || !network.SearchLocation(junctionID)) {
        cout << "Error: Junction does not exist in the road network."
             << endl;
        return false;
    }

    cout << "\n========== JUNCTION MANAGEMENT ==========" << endl;
    cout << "Junction ID: " << junctionID << endl;
    cout << "Road Network Status: Junction exists" << endl;

    TrafficSignalNode* signal = FindSignal(junctionID);

    if (signal == nullptr) {
        cout << "Traffic Light: Not installed" << endl;
        cout << "Signal Status: Unavailable" << endl;
    }
    else {
        cout << "Traffic Light: Installed" << endl;
        cout << "Current Signal: "
             << GetColorName(signal->currentColor) << endl;
        cout << "Remaining Signal Time: "
             << signal->remainingSeconds << " seconds" << endl;
    }

    cout << "=========================================" << endl;

    return true;
}

// Feature 13: Display all managed junctions
void TrafficSignalManager::DisplayAllManagedJunctions() const {
    if (head == nullptr) {
        cout << "No junctions are currently managed by traffic signals."
             << endl;
        return;
    }

    TrafficSignalNode* current = head;

    cout << "\n========== MANAGED JUNCTIONS ==========" << endl;

    while (current != nullptr) {
        cout << "Junction ID: " << current->junctionID << endl;
        cout << "Signal: "
             << GetColorName(current->currentColor) << endl;
        cout << "Remaining Time: "
             << current->remainingSeconds << " seconds" << endl;
        cout << "--------------------------------------" << endl;

        current = current->next;
    }
}

// Feature 14: Emergency Signal Override
bool TrafficSignalManager::EmergencySignalOverride(
    int junctionID,
    const string& vehicleType
) {
    // Convert vehicle type to uppercase
    string normalizedType = vehicleType;

    transform(
        normalizedType.begin(),
        normalizedType.end(),
        normalizedType.begin(),
        [](unsigned char character) {
            return static_cast<char>(toupper(character));
        }
    );

    // Only ambulances can activate emergency override
    if (normalizedType != "AMBULANCE") {
        cout << "Emergency override denied!" << endl;
        cout << "Only ambulances are allowed to activate this feature."
             << endl;
        return false;
    }

    // Find the traffic signal
    TrafficSignalNode* signal = FindSignal(junctionID);

    if (signal == nullptr) {
        cout << "No traffic light found at Junction "
             << junctionID << "." << endl;
        return false;
    }

    SignalColor previousColor = signal->currentColor;

    // Change signal to GREEN
    signal->currentColor = SignalColor::GREEN;

    // Reset green signal timer
    signal->remainingSeconds = GetDuration(SignalColor::GREEN);

    cout << "\n========== EMERGENCY OVERRIDE ==========" << endl;
    cout << "Emergency Vehicle: AMBULANCE" << endl;
    cout << "Junction ID: " << junctionID << endl;
    cout << "Previous Signal: " << GetColorName(previousColor) << endl;
    cout << "New Signal: GREEN" << endl;
    cout << "Green Duration: "
         << signal->remainingSeconds << " seconds" << endl;
    cout << "Emergency override activated successfully!" << endl;
    cout << "========================================" << endl;

    return true;
}
