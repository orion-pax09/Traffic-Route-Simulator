
#include "SimulationClock.h"
#include <iostream>
#include <iomanip>

using namespace std;

// Constructor: simulation starts at 00:00:00
SimulationClock::SimulationClock() {
    totalSeconds = 0;
}

// Advance simulation by one second
void SimulationClock::AdvanceOneStep(
    TrafficSignalManager& signalManager
) {
    totalSeconds++;

    // Update all automatic traffic signals by one second
    signalManager.AdvanceAutomaticSignals(1);

    cout << "\nSimulation time advanced by one second." << endl;

    DisplayClock();
}

// Advance simulation by multiple seconds
void SimulationClock::AdvanceMultipleSteps(
    int numberOfSteps,
    TrafficSignalManager& signalManager
) {
    if (numberOfSteps <= 0) {
        cout << "Number of steps must be greater than zero." << endl;
        return;
    }

    cout << "\nStarting simulation clock..." << endl;

    for (int i = 0; i < numberOfSteps; i++) {
        totalSeconds++;

        // Update traffic signals for every second
        signalManager.AdvanceAutomaticSignals(1);
    }

    cout << "\nSimulation advanced by "
         << numberOfSteps << " seconds." << endl;

    DisplayClock();
}

// Display current simulation time
void SimulationClock::DisplayClock() const {
    long long hours = totalSeconds / 3600;
    long long minutes = (totalSeconds % 3600) / 60;
    long long seconds = totalSeconds % 60;

    cout << "\n========== SIMULATION CLOCK ==========" << endl;

    cout << "Current Time: "
         << setfill('0')
         << setw(2) << hours << ":"
         << setw(2) << minutes << ":"
         << setw(2) << seconds
         << setfill(' ') << endl;

    cout << "Total Elapsed Seconds: "
         << totalSeconds << endl;

    cout << "======================================" << endl;
}

// Return total elapsed simulation seconds
long long SimulationClock::GetTotalSeconds() const {
    return totalSeconds;
}
