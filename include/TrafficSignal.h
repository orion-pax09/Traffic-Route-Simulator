
#ifndef TRAFFIC_SIGNAL_H
#define TRAFFIC_SIGNAL_H

#include <string>
#include "RoadNetwork.h"

enum class SignalColor {
    RED,
    YELLOW,
    GREEN
};

struct TrafficSignalNode {
    int junctionID;
    SignalColor currentColor;
    int remainingSeconds;
    TrafficSignalNode* next;

    TrafficSignalNode(int id);
};

class TrafficSignalManager {
private:
    TrafficSignalNode* head;

    TrafficSignalNode* FindSignal(int junctionID) const;
    std::string GetColorName(SignalColor color) const;
    int GetDuration(SignalColor color) const;

    void SwitchToNextColor(TrafficSignalNode* signal);

public:
    TrafficSignalManager();
    ~TrafficSignalManager();

    TrafficSignalManager(const TrafficSignalManager&) = delete;
    TrafficSignalManager& operator=(const TrafficSignalManager&) = delete;

    // Feature 9: Traffic Lights
    bool AddTrafficLight(int junctionID, RoadNetwork& network);
    bool DisplayTrafficLight(int junctionID) const;
    void DisplayAllTrafficLights() const;
    SignalColor GetSignalColor(int junctionID) const;
    bool HasTrafficLight(int junctionID) const;

    // Feature 10: Manual Change Signal
    bool ChangeSignalManually(int junctionID, SignalColor newColor);

    // Feature 11: Automatic Signals
    void AdvanceAutomaticSignals(int elapsedSeconds);

    // Feature 12: Signal Timer
    bool DisplaySignalTimer(int junctionID) const;
    void DisplayAllSignalTimers() const;

    // Feature 13: Junction Management
    bool ManageJunction(int junctionID, RoadNetwork& network) const;
    void DisplayAllManagedJunctions() const;

    // Feature 14: Emergency Signal Override
    bool EmergencySignalOverride(
        int junctionID,
        const std::string& vehicleType
    );
};

#endif
