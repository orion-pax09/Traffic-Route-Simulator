
#include "httplib.h"

#include "RoadNetwork.h"
#include "graph.h"
#include "Location.h"
#include "Road.h"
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

#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <stdexcept>

using namespace std;

// ==========================================
// SHARED C++ SIMULATION OBJECTS
// ==========================================

RoadNetwork network;

VehicleManager vehicles;
WaitingTimeManager waiting;
TravelTimeManager travel;
StatisticsManager statistics;
TrafficSignalManager signals;
SimulationClock clockManager;
CongestionManager congestion;
TrafficDensityManager density;
VehicleWaitingManager vehicleWaiting;
BusiestJunctionManager busiest;

SimulationController vehicleController(
    vehicles,
    waiting,
    travel,
    statistics,
    clockManager,
    congestion
);

TrafficIntegrationController trafficController(
    network,
    signals,
    clockManager,
    congestion
);

// IDs of vehicles created through the web dashboard.
// VehicleManager does not expose a public list iterator.
vector<int> webVehicleIDs;

// ==========================================
// JSON HELPERS
// ==========================================

string escapeJSON(const string& value) {
    ostringstream out;

    for (unsigned char c : value) {
        switch (c) {
            case '"':  out << "\\\""; break;
            case '\\': out << "\\\\"; break;
            case '\n': out << "\\n"; break;
            case '\r': out << "\\r"; break;
            case '\t': out << "\\t"; break;
            default:
                if (c < 32) out << ' ';
                else out << c;
        }
    }

    return out.str();
}

string responseJSON(
    bool success,
    const string& message,
    const string& output = ""
) {
    return string("{\"success\":") +
        (success ? "true" : "false") +
        ",\"message\":\"" + escapeJSON(message) +
        "\",\"output\":\"" + escapeJSON(output) + "\"}";
}

int getInt(
    const httplib::Request& request,
    const string& key,
    int fallback = -1
) {
    try {
        if (!request.has_param(key)) return fallback;
        return stoi(request.get_param_value(key));
    }
    catch (...) {
        return fallback;
    }
}

double getDouble(
    const httplib::Request& request,
    const string& key,
    double fallback = 0
) {
    try {
        if (!request.has_param(key)) return fallback;
        return stod(request.get_param_value(key));
    }
    catch (...) {
        return fallback;
    }
}

string getString(
    const httplib::Request& request,
    const string& key,
    const string& fallback = ""
) {
    return request.has_param(key)
        ? request.get_param_value(key)
        : fallback;
}

// Capture output printed by existing C++ display functions.
template <typename Function>
string captureOutput(Function function) {
    ostringstream output;
    streambuf* previous = cout.rdbuf(output.rdbuf());

    try {
        function();
    }
    catch (...) {
        cout.rdbuf(previous);
        throw;
    }

    cout.rdbuf(previous);
    return output.str();
}

// ==========================================
// NETWORK DATA
// ==========================================

string getNetworkJSON() {
    Graph* graph = network.GetGraph();

    ostringstream out;

    out << "{\"locations\":[";
    bool first = true;

    for (
        Location* location = graph->head;
        location != nullptr;
        location = location->next
    ) {
        if (!first) out << ",";
        first = false;

        out << "{\"id\":" << location->getID()
            << ",\"name\":\"" << escapeJSON(location->getName())
            << "\"}";
    }

    out << "],\"roads\":[";
    first = true;

    for (
        Location* location = graph->head;
        location != nullptr;
        location = location->next
    ) {
        for (
            Road* road = location->roadHead;
            road != nullptr;
            road = road->next
        ) {
            if (!first) out << ",";
            first = false;

            out << "{\"from\":" << location->getID()
                << ",\"to\":" << road->getDestinsationId()
                << ",\"distance\":" << road->getDIstance()
                << ",\"speed\":" << road->getSpeedLimit()
                << ",\"open\":"
                << (road->getroadStatus() ? "true" : "false")
                << ",\"bidirectional\":"
                << (road->getbiDirectional() ? "true" : "false")
                << "}";
        }
    }

    out << "]}";
    return out.str();
}

// ==========================================
// SHORTEST ROUTE DATA
// ==========================================

string getRouteJSON(int source, int destination) {
    Graph* graph = network.GetGraph();

    if (
        graph->FindLocation(source) == nullptr ||
        graph->FindLocation(destination) == nullptr
    ) {
        return responseJSON(false, "Source or destination does not exist.");
    }

    vector<int> path;
    int current = source;

    path.push_back(current);

    // GetNextLocation returns the next vertex in Dijkstra's path.
    for (int count = 0; count < 100 && current != destination; count++) {
        int next = network.GetNextLocation(current, destination);

        if (next == -1 || next == current) {
            break;
        }

        path.push_back(next);
        current = next;
    }

    if (path.back() != destination) {
        return responseJSON(false, "No route is available.");
    }

    double distance = network.RouteDistance(source, destination);

    ostringstream out;
    out << "{\"success\":true,\"path\":[";

    for (size_t i = 0; i < path.size(); i++) {
        if (i) out << ",";
        out << path[i];
    }

    out << "],\"distance\":" << distance << "}";

    return out.str();
}

// ==========================================
// VEHICLE DATA
// ==========================================

string getVehiclesJSON() {
    ostringstream out;

    out << "{\"vehicles\":[";
    bool first = true;

    for (int id : webVehicleIDs) {
        int current = vehicles.GetVehicleCurrentLocation(id);
        int destination = vehicles.GetVehicleDestination(id);

        if (current < 0) continue;

        if (!first) out << ",";
        first = false;

        out << "{\"id\":" << id
            << ",\"location\":" << current
            << ",\"destination\":" << destination
            << ",\"arrived\":"
            << (vehicles.IsVehicleArrived(id) ? "true" : "false")
            << "}";
    }

    out << "]}";
    return out.str();
}

// ==========================================
// SERVER
// ==========================================

int main() {
    httplib::Server server;

    server.set_default_headers({
        {"Access-Control-Allow-Origin", "*"},
        {"Access-Control-Allow-Methods", "GET, POST, OPTIONS"},
        {"Access-Control-Allow-Headers", "Content-Type"}
    });

    server.Options(
        R"(/api/.*)",
        [](const httplib::Request&, httplib::Response& response) {
            response.status = 204;
        }
    );

    // --------------------------------------
    // HEALTH
    // --------------------------------------

    server.Get("/api/health",
        [](const httplib::Request&, httplib::Response& response) {
            response.set_content(
                responseJSON(true, "C++ backend connected."),
                "application/json"
            );
        }
    );

    // --------------------------------------
    // NETWORK
    // --------------------------------------

    server.Get("/api/network",
        [](const httplib::Request&, httplib::Response& response) {
            response.set_content(getNetworkJSON(), "application/json");
        }
    );

    // --------------------------------------
    // ADD LOCATION
    // --------------------------------------

    server.Post("/api/location",
        [](const httplib::Request& request, httplib::Response& response) {
            int id = getInt(request, "id");
            string name = getString(request, "name");

            if (id < 0 || id > 99 || name.empty()) {
                response.status = 400;
                response.set_content(
                    responseJSON(false, "Enter a valid ID and location name."),
                    "application/json"
                );
                return;
            }

            if (network.GetGraph()->FindLocation(id) != nullptr) {
                response.status = 409;
                response.set_content(
                    responseJSON(false, "Location ID already exists."),
                    "application/json"
                );
                return;
            }

            network.AddLocation(id, name);

            bool added =
                network.GetGraph()->FindLocation(id) != nullptr;

            response.set_content(
                responseJSON(added, added ? "Location added." : "Could not add location."),
                "application/json"
            );
        }
    );

    // --------------------------------------
    // ADD ROAD
    // --------------------------------------

    server.Post("/api/road",
        [](const httplib::Request& request, httplib::Response& response) {
            int from = getInt(request, "from");
            int to = getInt(request, "to");
            int speed = getInt(request, "speed");
            double distance = getDouble(request, "distance");

            string direction = getString(request, "bidirectional");
            bool bidirectional =
                direction == "true" || direction == "1";

            Graph* graph = network.GetGraph();

            if (
                from == to ||
                distance <= 0 ||
                speed <= 0 ||
                graph->FindLocation(from) == nullptr ||
                graph->FindLocation(to) == nullptr
            ) {
                response.status = 400;
                response.set_content(
                    responseJSON(false, "Check source, destination, distance and speed."),
                    "application/json"
                );
                return;
            }

            network.AddRoad(from, to, distance, speed, bidirectional);

            // New roads need a capacity record before vehicle movement can begin.
            // Start with 10 vehicles; users can adjust this in Congestion Management.
            if (congestion.getDensity(from, to) < 0) {
                congestion.setCapacity(from, to, 10);
            }
            if (bidirectional && congestion.getDensity(to, from) < 0) {
                congestion.setCapacity(to, from, 10);
            }

            response.set_content(
                responseJSON(true, "Road added."),
                "application/json"
            );
        }
    );

    // --------------------------------------
    // ROUTE
    // --------------------------------------

    server.Post("/api/route",
        [](const httplib::Request& request, httplib::Response& response) {
            int from = getInt(request, "from");
            int to = getInt(request, "to");

            response.set_content(
                getRouteJSON(from, to),
                "application/json"
            );
        }
    );

    // --------------------------------------
    // VEHICLE LIST
    // --------------------------------------

    server.Get("/api/vehicles",
        [](const httplib::Request&, httplib::Response& response) {
            response.set_content(getVehiclesJSON(), "application/json");
        }
    );

    // --------------------------------------
    // ALL OTHER ACTIONS
    // --------------------------------------

    server.Post("/api/action",
        [](const httplib::Request& request, httplib::Response& response) {
            string action = getString(request, "action");

            int id = getInt(request, "id");
            int from = getInt(request, "from");
            int to = getInt(request, "to");
            int value = getInt(request, "value");
            int capacity = getInt(request, "capacity");

            double distance = getDouble(request, "distance");

            bool success = true;
            string message = "Operation completed.";
            string output;

            try {
                output = captureOutput([&]() {

                    // ROAD NETWORK

                    if (action == "remove_location")
                        network.RemoveLocation(id);

                    else if (action == "remove_road")
                        network.RemoveRoad(from, to);

                    else if (action == "undo")
                        network.UndoLastOperation();

                    else if (action == "update_distance")
                        network.UpdateDistance(from, to, distance);

                    else if (action == "update_speed")
                        network.UpdateSpeedLimit(from, to, value);

                    else if (action == "close_road")
                        network.CloseRoad(from, to);

                    else if (action == "open_road")
                        network.OpenRoad(from, to);

                    // ROUTE ALGORITHMS

                    else if (action == "dijkstra")
                        network.FindshortestRoute(from, to);

                    else if (action == "bfs")
                        network.FindReachableLocations(from);

                    else if (action == "dfs")
                        network.ExploreNetwork(from);

                    else if (action == "alternative")
                        network.AlternativeRoute(
                            from,
                            to,
                            getInt(request, "avoid_from"),
                            getInt(request, "avoid_to")
                        );

                    else if (action == "route_details")
                        network.RouteDetails(from, to);

                    else if (action == "route_distance")
                        cout << "Distance: "
                             << network.RouteDistance(from, to) << " km\n";

                    else if (action == "route_time")
                        cout << "Estimated time: "
                             << network.EstimationTime(from, to) << " hours\n";

                    else if (action == "connectivity")
                        cout << (
                            network.CheckConnectivity(from)
                            ? "Network is connected.\n"
                            : "Network is not fully connected.\n"
                        );

                    // VEHICLES

                    else if (action == "add_vehicle") {
                        string type = getString(request, "type", "Car");

                        success = vehicleController.AddVehicle(
                            id, type, from, network
                        );

                        if (success &&
                            find(webVehicleIDs.begin(), webVehicleIDs.end(), id)
                            == webVehicleIDs.end()) {
                            webVehicleIDs.push_back(id);
                        }
                    }

                    else if (action == "remove_vehicle") {
                        success = vehicleController.RemoveVehicle(id);

                        if (success) {
                            webVehicleIDs.erase(
                                remove(webVehicleIDs.begin(), webVehicleIDs.end(), id),
                                webVehicleIDs.end()
                            );
                        }
                    }

                    else if (action == "assign_route")
                        success = vehicleController.AssignRoute(id, to, network);

                    else if (action == "move_vehicle")
                        success = vehicleController.MoveVehicle(id, network);

                    else if (action == "complete_traversal")
                        success = vehicleController.CompleteRoadTraversal(id);

                    else if (action == "queue_vehicle")
                        success = vehicleController.AddVehicleToJunctionQueue(
                            id, from, network
                        );

                    else if (action == "process_queue")
                        success = vehicleController.ProcessNextVehicle(from);

                    else if (action == "vehicle_info")
                        success = vehicles.DisplayVehicleInformation(id);

                    else if (action == "vehicle_status")
                        success = vehicles.TrackVehicleStatus(id);

                    else if (action == "active_roads")
                        vehicleController.DisplayActiveRoads();

                    // SIGNALS

                    else if (action == "install_signal")
                        success = trafficController.InstallTrafficLight(id);

                    else if (action == "signal_red")
                        success = trafficController.ChangeSignal(id, SignalColor::RED);

                    else if (action == "signal_yellow")
                        success = trafficController.ChangeSignal(id, SignalColor::YELLOW);

                    else if (action == "signal_green")
                        success = trafficController.ChangeSignal(id, SignalColor::GREEN);

                    else if (action == "emergency")
                        success = trafficController.ActivateEmergencyOverride(
                            id, getString(request, "type", "Ambulance")
                        );

                    else if (action == "all_signals")
                        signals.DisplayAllTrafficLights();

                    else if (action == "signal_timer")
                        signals.DisplaySignalTimer(id);

                    // CONGESTION

                    else if (action == "set_capacity")
                        success = trafficController.ConfigureRoadCapacity(
                            from, to, capacity
                        );

                    else if (action == "vehicle_entry")
                        success = trafficController.RecordVehicleEntry(from, to);

                    else if (action == "vehicle_exit")
                        success = trafficController.RecordVehicleExit(from, to);

                    else if (action == "road_congestion")
                        trafficController.DisplayRoadCongestion(from, to);

                    else if (action == "congestion_alerts")
                        trafficController.DisplayCongestionAlerts();

                    else if (action == "busiest_road")
                        trafficController.DisplayBusiestRoad();

                    else if (action == "road_usage")
                        trafficController.DisplayRoadUsage();

                    else if (action == "sort_congestion")
                        trafficController.DisplayRoadsSortedByCongestion();

                    else if (action == "congestion_route")
                        trafficController.SuggestCongestionAwareRoute(from, to);

                    // CLOCK

                    else if (action == "advance_time")
                        trafficController.AdvanceTime(value);

                    else if (action == "clock")
                        trafficController.DisplaySimulationTime();

                    // REPORTS

                    else if (action == "total_vehicles")
                        statistics.showTotalVehicles();

                    else if (action == "arrived_vehicles")
                        statistics.showVehiclesArrived();

                    else if (action == "statistics")
                        statistics.showTrafficStatisticsSummary();

                    else if (action == "waiting_vehicles")
                        vehicleWaiting.DisplayVehiclesWaiting(vehicles);

                    else if (action == "waiting_stats")
                        waiting.DisplayAllWaitingStatistics();

                    else if (action == "busiest_junctions")
                        busiest.DisplayBusiestJunctions(waiting);

                    else if (action == "travel_average")
                        travel.DisplayAverageTravelTime();

                    else if (action == "travel_records")
                        travel.DisplayTravelRecords();

                    else if (action == "network_stats")
                        network.DisplayStatistics();

                    else {
                        success = false;
                        message = "Unknown action.";
                    }
                });
            }
            catch (const exception& error) {
                success = false;
                message = error.what();
            }

            if (!success && message == "Operation completed.")
                message = "Operation failed. Check IDs and values.";

            response.set_content(
                responseJSON(success, message, output),
                "application/json"
            );
        }
    );

    // --------------------------------------
    // HOST FRONTEND FROM SAME SERVER
    // --------------------------------------

    if (!server.set_mount_point("/", "./frontend")) {
        cerr << "Could not mount ./frontend folder.\n";
        return 1;
    }

    cout << "\n========================================\n";
    cout << "       TRAFFIC ROUTE SIMULATOR\n";
    cout << "========================================\n";
    cout << "Dashboard: http://localhost:8080/\n";
    cout << "API:       http://localhost:8080/api/health\n";
    cout << "Status:    Running\n";
    cout << "========================================\n";

    server.listen("0.0.0.0", 8080);

    return 0;
}
