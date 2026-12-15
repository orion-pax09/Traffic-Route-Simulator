#include "Statistics.h"
#include <iostream>

StatisticsManager::StatisticsManager() : count(0), everAdded(0) {}

int StatisticsManager::findVehicle(int id) const {
    for (int i = 0; i < count; i++) {
        if (vehicles[i].id == id) return i;
    }
    return -1;
}

bool StatisticsManager::registerVehicle(int id) {
    if (id < 0 || count == MAX_VEHICLES || findVehicle(id) != -1) return false;
    vehicles[count].id = id;
    vehicles[count].arrived = false;
    count++;
    everAdded++;
    return true;
}

bool StatisticsManager::removeVehicle(int id) {
    int i = findVehicle(id);
    if (i == -1) return false;
    for (int j = i; j < count - 1; j++) vehicles[j] = vehicles[j + 1];
    count--;
    return true;
}

bool StatisticsManager::markArrived(int id) {
    int i = findVehicle(id);
    if (i == -1 || vehicles[i].arrived) return false;
    vehicles[i].arrived = true;
    return true;
}

int StatisticsManager::getTotalVehicles() const {
    return count;
}

void StatisticsManager::showTotalVehicles() const {
    std::cout << "Vehicles in simulation now: " << count << "\n"
              << "Vehicles added so far: " << everAdded << "\n";
}

int StatisticsManager::getArrivedCount() const {
    int n = 0;
    for (int i = 0; i < count; i++) {
        if (vehicles[i].arrived) n++;
    }
    return n;
}

void StatisticsManager::showVehiclesArrived() const {
    int n = getArrivedCount();
    std::cout << "Vehicles arrived: " << n << " of " << count << "\n";
    if (n == 0) return;
    std::cout << "Arrived vehicle IDs:";
    for (int i = 0; i < count; i++) {
        if (vehicles[i].arrived) std::cout << " " << vehicles[i].id;
    }
    std::cout << "\n";
}