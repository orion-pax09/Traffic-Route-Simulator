#ifndef REROUTING_H
#define REROUTING_H

#include "graph.h"
#include "Congestion.h"

// Feature 5: Congestion-Aware Rerouting
// Dijkstra where each road's weight = distance * congestion multiplier.
//   LOW (below 40%)     -> x1.0
//   MEDIUM (40% to 75%) -> x1.5
//   HIGH (75% and up)   -> x3.0
// Closed roads are skipped. Roads with no congestion data count as LOW.
class Rerouting {
private:
    Graph* graph;
    CongestionManager* congestion;

    struct Result {
        bool found;
        int path[100];
        int count;
        double distance;   // real distance in km
        double cost;       // weighted cost used by Dijkstra
    };

    double multiplier(int src, int dest) const;
    Road* findRoad(int src, int dest) const;
    Result run(int sourceID, int destinationID, bool useCongestion) const;
    void printPath(const Result& r) const;

public:
    Rerouting(Graph* g, CongestionManager* cm);

    // Prints the normal shortest route, the congestion-aware route,
    // and tells whether traffic caused a different route to be chosen.
    void suggestRoute(int sourceID, int destinationID) const;
};

#endif