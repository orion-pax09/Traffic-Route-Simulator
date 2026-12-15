#include "CongestionMenu.h"
#include <cstdlib>
#include <iostream>
#include <limits>

// keeps asking until a whole number >= minValue is typed
static int readInt(const char* prompt, int minValue) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value && value >= minValue &&
            (std::cin.peek() == '\n' || std::cin.peek() == EOF)) {
            return value;
        }
        if (std::cin.eof()) std::exit(0);
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter a whole number of at least " << minValue << ".\n";
    }
}

static void readRoad(int& src, int& dest) {
    src = readInt("Source location ID: ", 0);
    dest = readInt("Destination location ID: ", 0);
}

void runCongestionMenu(CongestionManager& cm, Rerouting* rerouting, StatisticsManager* stats) {
    while (true) {
        std::cout << "\n===== CONGESTION MANAGEMENT =====\n"
                  << "1. Set road capacity (adds road if new)\n"
                  << "2. Vehicle enters a road\n"
                  << "3. Vehicle leaves a road\n"
                  << "4. Check road (density, level, detection)\n"
                  << "5. Congestion alerts\n"
                  << "6. Busiest road\n"
                  << "7. Road usage report\n"
                  << "8. Sort roads by congestion\n";
        if (rerouting != nullptr) std::cout << "9. Congestion-aware route\n";
        if (stats != nullptr) std::cout << "10. Register vehicle\n"
                                        << "11. Remove vehicle\n"
                                        << "12. Total vehicles\n"
                                        << "13. Mark vehicle arrived\n"
                                        << "14. Vehicles arrived\n";
        std::cout << "0. Exit\n";
        int choice = readInt("Choice: ", 0);
        if (choice == 0) return;

        int src, dest;
        switch (choice) {
        case 1: {
            readRoad(src, dest);
            if (src == dest) { std::cout << "Source and destination cannot be same.\n"; break; }
            int capacity = readInt("Capacity (vehicles): ", 1);
            if (cm.setCapacity(src, dest, capacity)) std::cout << "Capacity saved.\n";
            else std::cout << "Failed: capacity below current vehicles, or road limit reached.\n";
            break;
        }
        case 2:
            readRoad(src, dest);
            if (cm.vehicleEntered(src, dest)) {
                std::cout << "Vehicle added.\n";
                if (cm.isCongested(src, dest)) std::cout << "ALERT: this road is now congested!\n";
            } else std::cout << "Failed: road not found or road is full.\n";
            break;
        case 3:
            readRoad(src, dest);
            if (cm.vehicleLeft(src, dest)) std::cout << "Vehicle removed.\n";
            else std::cout << "Failed: road not found or already empty.\n";
            break;
        case 4:
            readRoad(src, dest);
            if (cm.getDensity(src, dest) < 0) { std::cout << "Road not found.\n"; break; }
            std::cout << "Density: " << cm.getDensity(src, dest) << "%\n"
                      << "Level: " << cm.getLevel(src, dest) << "\n"
                      << "Congested: " << (cm.isCongested(src, dest) ? "Yes" : "No") << "\n";
            break;
        case 5: cm.showAlerts(); break;
        case 6: cm.showBusiestRoad(); break;
        case 7: cm.showUsageReport(); break;
        case 8: cm.showSortedByCongestion(); break;
        case 9:
            if (rerouting == nullptr) { std::cout << "Invalid choice.\n"; break; }
            readRoad(src, dest);
            rerouting->suggestRoute(src, dest);
            break;
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
            if (stats == nullptr) { std::cout << "Invalid choice.\n"; break; }
            if (choice == 12) { stats->showTotalVehicles(); break; }
            if (choice == 14) { stats->showVehiclesArrived(); break; }
            {
                int id = readInt("Vehicle ID: ", 0);
                if (choice == 10) {
                    if (stats->registerVehicle(id)) std::cout << "Vehicle registered.\n";
                    else std::cout << "Failed: ID already exists or vehicle limit reached.\n";
                } else if (choice == 13) {
                    if (stats->markArrived(id)) std::cout << "Vehicle marked as arrived.\n";
                    else std::cout << "Failed: vehicle not found or already arrived.\n";
                } else {
                    if (stats->removeVehicle(id)) std::cout << "Vehicle removed.\n";
                    else std::cout << "Vehicle not found.\n";
                }
            }
            break;
        default: std::cout << "Invalid choice.\n";
        }
    }
}