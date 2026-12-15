
#include "Statistics.h"
#include <iostream>

using namespace std;

StatisticsManager::StatisticsManager()
    : count(0), everAdded(0) {
}

int StatisticsManager::findVehicle(int id) const {
    for (int i = 0; i < count; i++) {
        if (vehicles[i].id == id) {
            return i;
        }
    }

    return -1;
}

bool StatisticsManager::registerVehicle(int id) {
    if (id < 0 || count == MAX_VEHICLES ||
        findVehicle(id) != -1) {
        return false;
    }

    vehicles[count].id = id;
    vehicles[count].arrived = false;

    count++;
    everAdded++;

    return true;
}

bool StatisticsManager::removeVehicle(int id) {
    int i = findVehicle(id);

    if (i == -1) {
        return false;
    }

    for (int j = i; j < count - 1; j++) {
        vehicles[j] = vehicles[j + 1];
    }

    count--;

    return true;
}

bool StatisticsManager::markArrived(int id) {
    int i = findVehicle(id);

    if (i == -1 || vehicles[i].arrived) {
        return false;
    }

    vehicles[i].arrived = true;

    return true;
}

// FEATURE 9: TOTAL VEHICLES

int StatisticsManager::getTotalVehicles() const {
    return count;
}

void StatisticsManager::showTotalVehicles() const {
    cout << "Vehicles in simulation now: "
         << count << "\n";

    cout << "Vehicles added so far: "
         << everAdded << "\n";
}

// FEATURE 10: VEHICLES ARRIVED

int StatisticsManager::getArrivedCount() const {
    int n = 0;

    for (int i = 0; i < count; i++) {
        if (vehicles[i].arrived) {
            n++;
        }
    }

    return n;
}

void StatisticsManager::showVehiclesArrived() const {
    int n = getArrivedCount();

    cout << "Vehicles arrived: "
         << n << " of " << count << "\n";

    if (n == 0) {
        return;
    }

    cout << "Arrived vehicle IDs:";

    for (int i = 0; i < count; i++) {
        if (vehicles[i].arrived) {
            cout << " " << vehicles[i].id;
        }
    }

    cout << "\n";
}

// FEATURE 23: TRAFFIC STATISTICS SUMMARY

void StatisticsManager::showTrafficStatisticsSummary() const {

    int arrived = getArrivedCount();
    int active = count - arrived;

    cout << "\n";
    cout << "========================================\n";
    cout << "       TRAFFIC STATISTICS SUMMARY       \n";
    cout << "========================================\n";

    cout << "Total Vehicles Added: "
         << everAdded << "\n";

    cout << "Vehicles Currently Registered: "
         << count << "\n";

    cout << "Vehicles Arrived: "
         << arrived << "\n";

    cout << "Vehicles Not Yet Arrived: "
         << active << "\n";

    cout << "----------------------------------------\n";

    if (count > 0) {
        double arrivalPercentage =
            (static_cast<double>(arrived) / count) * 100.0;

        cout << "Arrival Percentage: "
             << arrivalPercentage << "%\n";
    }
    else {
        cout << "Arrival Percentage: 0%\n";
    }

    cout << "========================================\n";
}
