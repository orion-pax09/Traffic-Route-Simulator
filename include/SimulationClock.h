
#ifndef SIMULATION_CLOCK_H
#define SIMULATION_CLOCK_H

#include "TrafficSignal.h"

class SimulationClock {
private:
    long long totalSeconds;

public:
    SimulationClock();

    // Feature 15: Simulation Clock
    void AdvanceOneStep(TrafficSignalManager& signalManager);
    void AdvanceMultipleSteps(
        int numberOfSteps,
        TrafficSignalManager& signalManager
    );

    void DisplayClock() const;
    long long GetTotalSeconds() const;
};

#endif
