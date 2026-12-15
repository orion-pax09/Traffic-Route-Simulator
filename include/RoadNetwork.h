
#ifndef ROADNETWORK_H
#define ROADNETWORK_H

#include "graph.h"
#include "UndoManager.h"
#include "RouteAlgorithm.h"
#include "HashTable.h"

class RoadNetwork {
private:
    Graph graph;
    RouteAlgorithm routealgo;
    UndoManager undomanager;
    HASHTable hash;

    void ShowNetwork();

public:
    RoadNetwork();

    void AddLocation(int id, std::string name);

    void AddRoad(
        int sourceID,
        int destinationID,
        double distance,
        int Limit,
        bool isBidirectional
    );

    void RemoveLocation(int sourceID);

    void RemoveRoad(int sourceID, int destinationID);

    void FindshortestRoute(int sourceID, int destinationID);

    void FindReachableLocations(int sourceID);

    void ExploreNetwork(int sourceID);

    void AlternativeRoute(
        int sourceID,
        int destinationID,
        int avoidSourceID,
        int avoidDestinationID
    );

    double RouteDistance(int sourceID, int destinationID);

    double EstimationTime(int sourceID, int destinationID);

    void RouteDetails(int sourceID, int destinationID);

    bool CheckConnectivity(int sourceID);

    void UndoLastOperation();

    bool SearchLocation(int sourceID);

    void UpdateDistance(
        int sourceID,
        int destinationID,
        double distance
    );

    void UpdateSpeedLimit(
        int sourceID,
        int destinationID,
        int limit
    );

    void OpenRoad(int sourceID, int destinationID);

    void CloseRoad(int sourceID, int destinationID);

    void DisplayRoute(int sourceID, int destinationID);

    void DisplayGraph();

    void DisplayStatistics();

    // FEATURE 5: Get next location
    int GetNextLocation(int sourceID, int destinationID) {
        return routealgo.GetNextLocation(sourceID, destinationID);
    }

    // Gives the rerouting module access to the road graph.
        Graph* GetGraph() {
        return &graph;
    }
};

#endif
