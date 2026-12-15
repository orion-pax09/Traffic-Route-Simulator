
#include "TravelTime.h"
#include <iostream>
#include <iomanip>

using namespace std;

TravelTimeManager::TravelTimeManager() {
}

// ============================================
// FIND VEHICLE RECORD
// ============================================

int TravelTimeManager::FindVehicleRecord(int vehicleID) const {

    for (int i = 0; i < static_cast<int>(records.size()); i++) {

        if (records[i].vehicleID == vehicleID &&
            !records[i].completed) {

            return i;
        }
    }

    return -1;
}

// ============================================
// START JOURNEY
// ============================================

bool TravelTimeManager::StartJourney(
    int vehicleID,
    long long currentTime
) {

    if (vehicleID <= 0 || currentTime < 0) {
        cout << "\nInvalid Vehicle ID Or Time!\n";
        return false;
    }

    if (FindVehicleRecord(vehicleID) != -1) {
        cout << "\nVehicle Journey Is Already Active!\n";
        return false;
    }

    TravelRecord record;

    record.vehicleID = vehicleID;
    record.startTime = currentTime;
    record.endTime = 0;
    record.travelDuration = 0;
    record.completed = false;

    records.push_back(record);

    cout << "\nJourney Tracking Started Successfully!\n";
    cout << "Vehicle ID: " << vehicleID << endl;
    cout << "Start Time: " << currentTime << " seconds\n";

    return true;
}

// ============================================
// COMPLETE JOURNEY
// ============================================

bool TravelTimeManager::CompleteJourney(
    int vehicleID,
    long long currentTime
) {

    int index = FindVehicleRecord(vehicleID);

    if (index == -1) {
        cout << "\nNo Active Journey Found For This Vehicle!\n";
        return false;
    }

    if (currentTime < records[index].startTime) {
        cout << "\nInvalid Completion Time!\n";
        return false;
    }

    records[index].endTime = currentTime;

    records[index].travelDuration =
        currentTime - records[index].startTime;

    records[index].completed = true;

    cout << "\nJourney Completed Successfully!\n";
    cout << "Vehicle ID: " << vehicleID << endl;
    cout << "Travel Duration: "
         << records[index].travelDuration
         << " seconds\n";

    return true;
}

// ============================================
// GET AVERAGE TRAVEL TIME
// ============================================

double TravelTimeManager::GetAverageTravelTime() const {

    long long totalTravelTime = 0;
    int completedJourneys = 0;

    for (const TravelRecord& record : records) {

        if (record.completed) {

            totalTravelTime += record.travelDuration;
            completedJourneys++;
        }
    }

    if (completedJourneys == 0) {
        return 0.0;
    }

    return static_cast<double>(totalTravelTime) /
           completedJourneys;
}

// ============================================
// FEATURE 29: DISPLAY AVERAGE TRAVEL TIME
// ============================================

void TravelTimeManager::DisplayAverageTravelTime() const {

    long long totalTravelTime = 0;
    int completedJourneys = 0;

    for (const TravelRecord& record : records) {

        if (record.completed) {
            totalTravelTime += record.travelDuration;
            completedJourneys++;
        }
    }

    cout << "\n========== AVERAGE TRAVEL TIME ==========\n";

    if (completedJourneys == 0) {

        cout << "No Completed Journeys Available.\n";
    }
    else {

        cout << "Completed Journeys: "
             << completedJourneys << endl;

        cout << "Total Travel Time: "
             << totalTravelTime << " seconds\n";

        cout << fixed << setprecision(2);

        cout << "Average Travel Time: "
             << GetAverageTravelTime()
             << " seconds\n";
    }

    cout << "=========================================\n";
}

// ============================================
// DISPLAY INDIVIDUAL TRAVEL RECORDS
// ============================================

void TravelTimeManager::DisplayTravelRecords() const {

    cout << "\n========== VEHICLE TRAVEL RECORDS ==========\n";

    if (records.empty()) {
        cout << "No Travel Records Available.\n";
        cout << "============================================\n";
        return;
    }

    for (const TravelRecord& record : records) {

        cout << "\nVehicle ID: " << record.vehicleID << endl;

        cout << "Start Time: "
             << record.startTime << " seconds\n";

        if (record.completed) {

            cout << "End Time: "
                 << record.endTime << " seconds\n";

            cout << "Travel Duration: "
                 << record.travelDuration << " seconds\n";

            cout << "Status: COMPLETED\n";
        }
        else {
            cout << "Status: JOURNEY IN PROGRESS\n";
        }

        cout << "--------------------------------------------\n";
    }

    cout << "============================================\n";
}
