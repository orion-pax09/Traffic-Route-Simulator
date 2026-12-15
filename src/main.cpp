
#include <iostream>
#include <string>

#include "RoadNetwork.h"
#include "Vehicle.h"
#include "WaitingTime.h"
#include "TravelTime.h"
#include "Statistics.h"
#include "SimulationClock.h"
#include "TrafficSignal.h"
#include "Congestion.h"
#include "TrafficDensity.h"
#include "VehicleWaiting.h"
#include "BusiestJunction.h"
#include "SimulationController.h"
#include "TrafficIntegrationController.h"

using namespace std;

// ============================================
// INPUT HELPERS
// ============================================

int getInt(const string& message) {
    int value;

    while (true) {
        cout << message;

        if (cin >> value) {
            return value;
        }

        cout << "Invalid input. Enter a number.\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

double getDouble(const string& message) {
    double value;

    while (true) {
        cout << message;

        if (cin >> value) {
            return value;
        }

        cout << "Invalid input. Enter a numeric value.\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

int getID(const string& message) {
    while (true) {
        int id = getInt(message);

        if (id >= 0 && id < 100) {
            return id;
        }

        cout << "ID must be between 0 and 99.\n";
    }
}

void showResult(bool result) {
    if (result) {
        cout << "\nOperation successful.\n";
    } else {
        cout << "\nOperation failed.\n";
    }
}

// ============================================
// 1. ROAD NETWORK MENU
// ============================================

void roadNetworkMenu(RoadNetwork& network) {
    int choice;

    do {
        cout << "\n========== ROAD NETWORK MANAGEMENT ==========\n";
        cout << "1. Add Location\n";
        cout << "2. Remove Location\n";
        cout << "3. Add Road\n";
        cout << "4. Remove Road\n";
        cout << "5. Display Road Network\n";
        cout << "6. Undo Last Road Operation\n";
        cout << "7. Search Location\n";
        cout << "8. Update Road Distance\n";
        cout << "9. Update Speed Limit\n";
        cout << "10. Close Road\n";
        cout << "11. Open Road\n";
        cout << "12. Display Network Statistics\n";
        cout << "0. Back\n";

        choice = getInt("Enter choice: ");

        switch (choice) {
        case 1: {
            int id = getID("Location ID: ");
            string name;

            cout << "Location Name: ";
            cin >> ws;
            getline(cin, name);

            network.AddLocation(id, name);
            break;
        }

        case 2:
            network.RemoveLocation(getID("Location ID: "));
            break;

        case 3: {
            int source = getID("Source Location ID: ");
            int destination = getID("Destination Location ID: ");
            double distance = getDouble("Distance (km): ");
            int speed = getInt("Speed Limit: ");
            int bidirectional = getInt("Bidirectional? (1 Yes / 0 No): ");

            network.AddRoad(
                source,
                destination,
                distance,
                speed,
                bidirectional == 1
            );
            break;
        }

        case 4:
            network.RemoveRoad(
                getID("Source ID: "),
                getID("Destination ID: ")
            );
            break;

        case 5:
            network.DisplayGraph();
            break;

        case 6:
            network.UndoLastOperation();
            break;

        case 7:
            network.SearchLocation(getID("Location ID: "));
            break;

        case 8:
            network.UpdateDistance(
                getID("Source ID: "),
                getID("Destination ID: "),
                getDouble("New Distance: ")
            );
            break;

        case 9:
            network.UpdateSpeedLimit(
                getID("Source ID: "),
                getID("Destination ID: "),
                getInt("New Speed Limit: ")
            );
            break;

        case 10:
            network.CloseRoad(
                getID("Source ID: "),
                getID("Destination ID: ")
            );
            break;

        case 11:
            network.OpenRoad(
                getID("Source ID: "),
                getID("Destination ID: ")
            );
            break;

        case 12:
            network.DisplayStatistics();
            break;

        case 0:
            break;

        default:
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

// ============================================
// 2. ROUTE MANAGEMENT MENU
// ============================================

void routeMenu(RoadNetwork& network) {
    int choice;

    do {
        cout << "\n========== ROUTE MANAGEMENT ==========\n";
        cout << "1. Shortest Route (Dijkstra)\n";
        cout << "2. Reachable Locations (BFS)\n";
        cout << "3. Explore Network (DFS)\n";
        cout << "4. Alternative Route\n";
        cout << "5. Route Distance\n";
        cout << "6. Estimated Travel Time\n";
        cout << "7. Route Details\n";
        cout << "8. Network Connectivity Check\n";
        cout << "0. Back\n";

        choice = getInt("Enter choice: ");

        switch (choice) {
        case 1:
            network.FindshortestRoute(
                getID("Source ID: "),
                getID("Destination ID: ")
            );
            break;

        case 2:
            network.FindReachableLocations(
                getID("Starting Location ID: ")
            );
            break;

        case 3:
            network.ExploreNetwork(
                getID("Starting Location ID: ")
            );
            break;

        case 4:
            network.AlternativeRoute(
                getID("Source ID: "),
                getID("Destination ID: "),
                getID("Avoid Road Source ID: "),
                getID("Avoid Road Destination ID: ")
            );
            break;

        case 5: {
            double distance = network.RouteDistance(
                getID("Source ID: "),
                getID("Destination ID: ")
            );

            if (distance >= 0) {
                cout << "Route Distance: " << distance << " km\n";
            }
            break;
        }

        case 6: {
            double time = network.EstimationTime(
                getID("Source ID: "),
                getID("Destination ID: ")
            );

            if (time >= 0) {
                cout << "Estimated Travel Time: "
                     << time << " hours\n";
            }
            break;
        }

        case 7:
            network.RouteDetails(
                getID("Source ID: "),
                getID("Destination ID: ")
            );
            break;

        case 8: {
            bool connected = network.CheckConnectivity(
                getID("Starting Location ID: ")
            );

            cout << (connected
                ? "Network is connected.\n"
                : "Network is not fully connected.\n");
            break;
        }

        case 0:
            break;

        default:
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

// ============================================
// 3. VEHICLE MANAGEMENT MENU
// ============================================

void vehicleMenu(
    VehicleManager& vehicles,
    SimulationController& controller,
    RoadNetwork& network
) {
    int choice;

    do {
        cout << "\n========== VEHICLE MANAGEMENT ==========\n";
        cout << "1. Add Vehicle\n";
        cout << "2. Remove Vehicle\n";
        cout << "3. Vehicle Information\n";
        cout << "4. Assign Route\n";
        cout << "5. Move Vehicle\n";
        cout << "6. Add Vehicle to Junction Queue\n";
        cout << "7. Process Junction Queue\n";
        cout << "8. Display Junction Queue\n";
        cout << "9. Add Vehicle to Priority Queue\n";
        cout << "10. Process Highest Priority Vehicle\n";
        cout << "11. Display Priority Queue\n";
        cout << "12. Track Vehicle Status\n";
        cout << "13. Complete Road Traversal\n";
        cout << "14. Display Active Road Occupancy\n";
        cout << "0. Back\n";

        choice = getInt("Enter choice: ");

        switch (choice) {
        case 1: {
            int id = getInt("Vehicle ID: ");
            string type;

            cout << "Vehicle Type (Car/Bus/Motorcycle/Ambulance): ";
            cin >> type;

            int location = getID("Current Location ID: ");

            showResult(controller.AddVehicle(
                id, type, location, network
            ));
            break;
        }

        case 2:
            showResult(controller.RemoveVehicle(
                getInt("Vehicle ID: ")
            ));
            break;

        case 3:
            vehicles.DisplayVehicleInformation(
                getInt("Vehicle ID: ")
            );
            break;

        case 4:
            showResult(controller.AssignRoute(
                getInt("Vehicle ID: "),
                getID("Destination ID: "),
                network
            ));
            break;

        case 5:
            showResult(controller.MoveVehicle(
                getInt("Vehicle ID: "),
                network
            ));
            break;

        case 6:
            showResult(controller.AddVehicleToJunctionQueue(
                getInt("Vehicle ID: "),
                getID("Junction ID: "),
                network
            ));
            break;

        case 7:
            showResult(controller.ProcessNextVehicle(
                getID("Junction ID: ")
            ));
            break;

        case 8:
            vehicles.DisplayJunctionQueue(
                getID("Junction ID: ")
            );
            break;

        case 9:
            showResult(vehicles.AddVehicleToPriorityQueue(
                getInt("Vehicle ID: ")
            ));
            break;

        case 10:
            showResult(vehicles.ProcessHighestPriorityVehicle());
            break;

        case 11:
            vehicles.DisplayPriorityQueue();
            break;

        case 12:
            vehicles.TrackVehicleStatus(
                getInt("Vehicle ID: ")
            );
            break;

        case 13:
            showResult(controller.CompleteRoadTraversal(
                getInt("Vehicle ID: ")
            ));
            break;

        case 14:
            controller.DisplayActiveRoads();
            break;

        case 0:
            break;

        default:
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

// ============================================
// 4. TRAFFIC SIGNAL MENU
// ============================================

void signalMenu(
    TrafficSignalManager& signals,
    TrafficIntegrationController& traffic,
    RoadNetwork& network
) {
    int choice;

    do {
        cout << "\n========== TRAFFIC SIGNAL MANAGEMENT ==========\n";
        cout << "1. Install Traffic Light\n";
        cout << "2. Display Traffic Light\n";
        cout << "3. Display All Traffic Lights\n";
        cout << "4. Manually Change Signal\n";
        cout << "5. Advance Automatic Signals\n";
        cout << "6. Display Signal Timer\n";
        cout << "7. Display All Signal Timers\n";
        cout << "8. Manage Junction\n";
        cout << "9. Display Managed Junctions\n";
        cout << "10. Emergency Signal Override\n";
        cout << "0. Back\n";

        choice = getInt("Enter choice: ");

        switch (choice) {
        case 1:
            showResult(traffic.InstallTrafficLight(
                getID("Junction ID: ")
            ));
            break;

        case 2:
            signals.DisplayTrafficLight(
                getID("Junction ID: ")
            );
            break;

        case 3:
            signals.DisplayAllTrafficLights();
            break;

        case 4: {
            int junction = getID("Junction ID: ");

            cout << "1. RED\n";
            cout << "2. YELLOW\n";
            cout << "3. GREEN\n";

            int color = getInt("Select Color: ");

            if (color == 1) {
                showResult(traffic.ChangeSignal(
                    junction, SignalColor::RED
                ));
            } else if (color == 2) {
                showResult(traffic.ChangeSignal(
                    junction, SignalColor::YELLOW
                ));
            } else if (color == 3) {
                showResult(traffic.ChangeSignal(
                    junction, SignalColor::GREEN
                ));
            } else {
                cout << "Invalid signal color.\n";
            }
            break;
        }

        case 5:
            traffic.AdvanceTime(
                getInt("Number of Seconds: ")
            );
            break;

        case 6:
            signals.DisplaySignalTimer(
                getID("Junction ID: ")
            );
            break;

        case 7:
            signals.DisplayAllSignalTimers();
            break;

        case 8:
            signals.ManageJunction(
                getID("Junction ID: "),
                network
            );
            break;

        case 9:
            signals.DisplayAllManagedJunctions();
            break;

        case 10: {
            int junction = getID("Junction ID: ");
            string type;

            cout << "Vehicle Type: ";
            cin >> type;

            showResult(traffic.ActivateEmergencyOverride(
                junction, type
            ));
            break;
        }

        case 0:
            break;

        default:
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

// ============================================
// 5. CONGESTION MANAGEMENT MENU
// ============================================

void congestionMenu(
    TrafficIntegrationController& traffic,
    TrafficDensityManager& density,
    VehicleManager& vehicles,
    RoadNetwork& network
) {
    int choice;

    do {
        cout << "\n========== CONGESTION MANAGEMENT ==========\n";
        cout << "1. Set Road Capacity\n";
        cout << "2. Record Vehicle Entry\n";
        cout << "3. Record Vehicle Exit\n";
        cout << "4. Display Road Congestion\n";
        cout << "5. Congestion Alerts\n";
        cout << "6. Busiest Road\n";
        cout << "7. Road Usage Report\n";
        cout << "8. Sort Roads by Congestion (Merge Sort)\n";
        cout << "9. Congestion-Aware Rerouting\n";
        cout << "10. Vehicle-Based Road Density\n";
        cout << "0. Back\n";

        choice = getInt("Enter choice: ");

        switch (choice) {
        case 1:
            showResult(traffic.ConfigureRoadCapacity(
                getID("Source ID: "),
                getID("Destination ID: "),
                getInt("Road Capacity: ")
            ));
            break;

        case 2:
            showResult(traffic.RecordVehicleEntry(
                getID("Source ID: "),
                getID("Destination ID: ")
            ));
            break;

        case 3:
            showResult(traffic.RecordVehicleExit(
                getID("Source ID: "),
                getID("Destination ID: ")
            ));
            break;

        case 4:
            traffic.DisplayRoadCongestion(
                getID("Source ID: "),
                getID("Destination ID: ")
            );
            break;

        case 5:
            traffic.DisplayCongestionAlerts();
            break;

        case 6:
            traffic.DisplayBusiestRoad();
            break;

        case 7:
            traffic.DisplayRoadUsage();
            break;

        case 8:
            traffic.DisplayRoadsSortedByCongestion();
            break;

        case 9:
            traffic.SuggestCongestionAwareRoute(
                getID("Source ID: "),
                getID("Destination ID: ")
            );
            break;

        case 10:
            density.DisplayRoadDensity(
                getID("Source ID: "),
                getID("Destination ID: "),
                vehicles,
                network
            );
            break;

        case 0:
            break;

        default:
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

// ============================================
// 6. REPORTS AND STATISTICS MENU
// ============================================

void reportsMenu(
    StatisticsManager& statistics,
    WaitingTimeManager& waiting,
    TravelTimeManager& travel,
    VehicleWaitingManager& vehicleWaiting,
    VehicleManager& vehicles,
    BusiestJunctionManager& busiest
) {
    int choice;

    do {
        cout << "\n========== TRAFFIC REPORTS ==========\n";
        cout << "1. Total Vehicles\n";
        cout << "2. Vehicles Arrived\n";
        cout << "3. Traffic Statistics Summary\n";
        cout << "4. Vehicles Waiting\n";
        cout << "5. Average Waiting Time at Junction\n";
        cout << "6. All Junction Waiting Statistics\n";
        cout << "7. Busiest Junctions (Quick Sort)\n";
        cout << "8. Average Travel Time\n";
        cout << "9. Individual Travel Records\n";
        cout << "0. Back\n";

        choice = getInt("Enter choice: ");

        switch (choice) {
        case 1:
            statistics.showTotalVehicles();
            break;

        case 2:
            statistics.showVehiclesArrived();
            break;

        case 3:
            statistics.showTrafficStatisticsSummary();
            break;

        case 4:
            vehicleWaiting.DisplayVehiclesWaiting(vehicles);
            break;

        case 5:
            waiting.DisplayAverageWaitingTime(
                getID("Junction ID: ")
            );
            break;

        case 6:
            waiting.DisplayAllWaitingStatistics();
            break;

        case 7:
            busiest.DisplayBusiestJunctions(waiting);
            break;

        case 8:
            travel.DisplayAverageTravelTime();
            break;

        case 9:
            travel.DisplayTravelRecords();
            break;

        case 0:
            break;

        default:
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

// ============================================
// 7. SIMULATION CLOCK MENU
// ============================================

void clockMenu(TrafficIntegrationController& traffic) {
    int choice;

    do {
        cout << "\n========== SIMULATION CLOCK ==========\n";
        cout << "1. Advance One Step\n";
        cout << "2. Advance Multiple Steps\n";
        cout << "3. Display Current Time\n";
        cout << "0. Back\n";

        choice = getInt("Enter choice: ");

        switch (choice) {
        case 1:
            traffic.AdvanceOneSecond();
            break;

        case 2: {
            int seconds = getInt("Number of Seconds: ");

            if (seconds <= 0) {
                cout << "Seconds must be greater than zero.\n";
            } else {
                traffic.AdvanceTime(seconds);
            }
            break;
        }

        case 3:
            traffic.DisplaySimulationTime();
            break;

        case 0:
            break;

        default:
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

// ============================================
// MAIN FUNCTION
// ============================================

int main() {
    // Core project modules
    RoadNetwork network;

    VehicleManager vehicles;
    WaitingTimeManager waiting;
    TravelTimeManager travel;
    StatisticsManager statistics;

    TrafficSignalManager signals;
    SimulationClock clock;

    CongestionManager congestion;
    TrafficDensityManager density;

    VehicleWaitingManager vehicleWaiting;
    BusiestJunctionManager busiest;

    // Vehicle integration controller
    SimulationController vehicleController(
       vehicles,
    waiting,
    travel,
    statistics,
    clock,
    congestion
    );

    // Traffic integration controller
    TrafficIntegrationController trafficController(
        network,
        signals,
        clock,
        congestion
    );

    int choice;

    do {
        cout << "\n";
        cout << "============================================\n";
        cout << "          TRAFFIC ROUTE SIMULATOR            \n";
        cout << "============================================\n";

        cout << "1. Road Network Management\n";
        cout << "2. Route Management\n";
        cout << "3. Vehicle Management\n";
        cout << "4. Traffic Signal Management\n";
        cout << "5. Congestion Management\n";
        cout << "6. Traffic Reports and Statistics\n";
        cout << "7. Simulation Clock\n";
        cout << "0. Exit\n";

        choice = getInt("\nEnter your choice: ");

        switch (choice) {
        case 1:
            roadNetworkMenu(network);
            break;

        case 2:
            routeMenu(network);
            break;

        case 3:
            vehicleMenu(
                vehicles,
                vehicleController,
                network
            );
            break;

        case 4:
            signalMenu(
                signals,
                trafficController,
                network
            );
            break;

        case 5:
            congestionMenu(
                trafficController,
                density,
                vehicles,
                network
            );
            break;

        case 6:
            reportsMenu(
                statistics,
                waiting,
                travel,
                vehicleWaiting,
                vehicles,
                busiest
            );
            break;

        case 7:
            clockMenu(trafficController);
            break;

        case 0:
            cout << "\nExiting Traffic Route Simulator...\n";
            cout << "Thank you for using the simulator!\n";
            break;

        default:
            cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 0);

    return 0;
}
