#include "WaitingTime.h"
#include <iostream>

using namespace std;

WaitingTimeManager::WaitingTimeManager() {
}

// ============================================
// FIND VEHICLE RECORD
// ============================================

int WaitingTimeManager::FindVehicleRecord(int vehicleID) const {

    for (int i = 0; i < static_cast<int>(records.size()); i++) {

        if (records[i].vehicleID == vehicleID &&
            records[i].isWaiting) {
            return i;
        }
    }

    return -1;
}

// ============================================
// FEATURE 22: START WAITING
// ============================================

bool WaitingTimeManager::StartWaiting(
    int vehicleID,
    int junctionID,
    long long currentTime
) {

    if (vehicleID <= 0 || junctionID <= 0 || currentTime < 0) {
        cout << "\nInvalid Waiting Information!\n";
        return false;
    }

    if (FindVehicleRecord(vehicleID) != -1) {
        cout << "\nVehicle Is Already Being Tracked!\n";
        return false;
    }

    WaitingRecord record;

    record.vehicleID = vehicleID;
    record.junctionID = junctionID;
    record.startTime = currentTime;
    record.waitingDuration = 0;
    record.isWaiting = true;

    records.push_back(record);

    cout << "\nWaiting Time Tracking Started!\n";
    cout << "Vehicle ID: " << vehicleID << endl;
    cout << "Junction ID: " << junctionID << endl;

    return true;
}

// ============================================
// STOP WAITING
// ============================================

bool WaitingTimeManager::StopWaiting(
    int vehicleID,
    long long currentTime
) {

    int index = FindVehicleRecord(vehicleID);

    if (index == -1) {
        cout << "\nNo Active Waiting Record Found!\n";
        return false;
    }

    if (currentTime < records[index].startTime) {
        cout << "\nInvalid Current Time!\n";
        return false;
    }

    records[index].waitingDuration =
        currentTime - records[index].startTime;

    records[index].isWaiting = false;

    cout << "\nWaiting Time Recorded Successfully!\n";
    cout << "Vehicle ID: " << vehicleID << endl;
    cout << "Waiting Duration: "
         << records[index].waitingDuration
         << " seconds\n";

    return true;
}

// ============================================
// GET AVERAGE WAITING TIME
// ============================================

double WaitingTimeManager::GetAverageWaitingTime(
    int junctionID
) const {

    long long totalWaitingTime = 0;
    int completedVehicles = 0;

    for (const WaitingRecord& record : records) {

        if (record.junctionID == junctionID &&
            !record.isWaiting) {

            totalWaitingTime += record.waitingDuration;
            completedVehicles++;
        }
    }

    if (completedVehicles == 0) {
        return 0.0;
    }

    return static_cast<double>(totalWaitingTime) /
           completedVehicles;
}

// ============================================
// DISPLAY AVERAGE WAITING TIME
// ============================================

void WaitingTimeManager::DisplayAverageWaitingTime(
    int junctionID
) const {

    double average = GetAverageWaitingTime(junctionID);

    cout << "\n========== AVERAGE WAITING TIME ==========\n";
    cout << "Junction ID: " << junctionID << endl;
    cout << "Average Waiting Time: "
         << average << " seconds\n";
    cout << "==========================================\n";
}

// ============================================
// DISPLAY ALL JUNCTION STATISTICS
// ============================================

void WaitingTimeManager::DisplayAllWaitingStatistics() const {

    vector<JunctionWaitingStats> statistics =
        GetAllJunctionStatistics();

    cout << "\n========== JUNCTION WAITING STATISTICS ==========\n";

    if (statistics.empty()) {
        cout << "No Waiting Records Available.\n";
        cout << "=================================================\n";
        return;
    }

    for (const JunctionWaitingStats& stat : statistics) {

        cout << "\nJunction ID: " << stat.junctionID << endl;
        cout << "Completed Vehicles: "
             << stat.completedVehicles << endl;
        cout << "Total Waiting Time: "
             << stat.totalWaitingTime << " seconds\n";
        cout << "Average Waiting Time: "
             << stat.averageWaitingTime << " seconds\n";
    }

    cout << "=================================================\n";
}

// ============================================
// GET ALL JUNCTION STATISTICS
// ============================================

vector<JunctionWaitingStats>
WaitingTimeManager::GetAllJunctionStatistics() const {

    vector<JunctionWaitingStats> statistics;

    for (const WaitingRecord& record : records) {

        if (record.isWaiting) {
            continue;
        }

        int index = -1;

        for (int i = 0; i < static_cast<int>(statistics.size()); i++) {

            if (statistics[i].junctionID == record.junctionID) {
                index = i;
                break;
            }
        }

        if (index == -1) {

            JunctionWaitingStats stat;

            stat.junctionID = record.junctionID;
            stat.completedVehicles = 1;
            stat.totalWaitingTime = record.waitingDuration;
            stat.averageWaitingTime =
                static_cast<double>(record.waitingDuration);

            statistics.push_back(stat);
        }
        else {

            statistics[index].completedVehicles++;

            statistics[index].totalWaitingTime +=
                record.waitingDuration;

            statistics[index].averageWaitingTime =
                static_cast<double>(
                    statistics[index].totalWaitingTime
                ) / statistics[index].completedVehicles;
        }
    }

    return statistics;
}