
#ifndef TRAVEL_TIME_H
#define TRAVEL_TIME_H

#include <vector>

struct TravelRecord {
    int vehicleID;
    long long startTime;
    long long endTime;
    long long travelDuration;
    bool completed;
};

class TravelTimeManager {
private:
    std::vector<TravelRecord> records;

    int FindVehicleRecord(int vehicleID) const;

public:
    TravelTimeManager();

    // Start recording a vehicle's journey
    bool StartJourney(int vehicleID, long long currentTime);

    // Record when the vehicle reaches its destination
    bool CompleteJourney(int vehicleID, long long currentTime);

    // Calculate average travel time
    double GetAverageTravelTime() const;

    // Display average travel time
    void DisplayAverageTravelTime() const;

    // Display individual vehicle travel records
    void DisplayTravelRecords() const;
};

#endif
