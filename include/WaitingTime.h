#ifndef WAITING_TIME_H
#define WAITING_TIME_H

#include <vector>

struct WaitingRecord {
    int vehicleID;
    int junctionID;
    long long startTime;
    long long waitingDuration;
    bool isWaiting;
};

struct JunctionWaitingStats {
    int junctionID;
    int completedVehicles;
    long long totalWaitingTime;
    double averageWaitingTime;
};

class WaitingTimeManager {
private:
    std::vector<WaitingRecord> records;

    int FindVehicleRecord(int vehicleID) const;

public:
    WaitingTimeManager();

    // FEATURE 22: Start waiting time
    bool StartWaiting(
        int vehicleID,
        int junctionID,
        long long currentTime
    );

    // Stop waiting and calculate duration
    bool StopWaiting(
        int vehicleID,
        long long currentTime
    );

    // Get average waiting time for a junction
    double GetAverageWaitingTime(int junctionID) const;

    // Display average waiting time
    void DisplayAverageWaitingTime(int junctionID) const;

    // Display all junction waiting statistics
    void DisplayAllWaitingStatistics() const;

    // Get statistics for future Feature 28
    std::vector<JunctionWaitingStats> GetAllJunctionStatistics() const;
};

#endif