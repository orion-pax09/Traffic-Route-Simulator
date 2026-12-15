
#ifndef ROUTEALGORITHM_H
#define ROUTEALGORITHM_H

#include <vector>
#include "graph.h"
#include "Minheap.h"

struct RouteResult {
    double Distance;
    int Path[100];
    int count;
};

class RouteAlgorithm {
private:
    Graph* graph;

    RouteResult RunDijkstra(
        int sourceID,
        int destinationID,
        int avoidSourceID,
        int avoidDestinationID,
        bool avoidRoad,
        bool avoidReverse
    );

public:
    RouteAlgorithm(Graph* g);

    void Dijkstra(int sourceID, int destinationID);

    int BFS(int sourceID);

    void DFS(int sourceID);

    void DFSHelpher(int currentID, std::vector<bool>& vis);

    void AlternativeRoute(
        int sourceID,
        int DestinationID,
        int avoidSourceID,
        int avoidDestinationID
    );

    double RouteDistance(int SourceID, int DestinationID);

    double EstimationTime(int sourceID, int DestinationID);

    void RouteDetails(int sourceID, int destinationID);

    bool CheckCOnnectivity(int SourceID);

    // FEATURE 5: Get next location from shortest path
    int GetNextLocation(int sourceID, int destinationID) {

        RouteResult route = RunDijkstra(
            sourceID,
            destinationID,
            -1,
            -1,
            false,
            false
        );

        if (route.Distance < 0 || route.count < 2) {
            return -1;
        }

        return route.Path[1];
    }
};

#endif
