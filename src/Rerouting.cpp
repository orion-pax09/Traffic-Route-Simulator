#include "Rerouting.h"
#include "Road.h"
#include "Minheap.h"
#include <iostream>
#include <limits>

Rerouting::Rerouting(Graph* g, CongestionManager* cm) : graph(g), congestion(cm) {}

double Rerouting::multiplier(int src, int dest) const {
    double density = congestion->getDensity(src, dest);
    if (density < 0) return 1.0;      // road not tracked by congestion module
    if (density >= 75) return 3.0;    // HIGH
    if (density >= 40) return 1.5;    // MEDIUM
    return 1.0;                       // LOW
}

Road* Rerouting::findRoad(int src, int dest) const {
    Location* loc = graph->FindLocation(src);
    if (loc == nullptr) return nullptr;
    Road* r = loc->roadHead;
    while (r != nullptr && r->getDestinsationId() != dest) r = r->next;
    return r;
}

Rerouting::Result Rerouting::run(int sourceID, int destinationID, bool useCongestion) const {
    Result res;
    res.found = false;
    res.count = 0;
    res.distance = 0;
    res.cost = 0;

    const double INF = std::numeric_limits<double>::infinity();
    double dist[100];
    int prev[100];
    for (int i = 0; i < 100; i++) { dist[i] = INF; prev[i] = -1; }

    dist[sourceID] = 0;
    MinHeap pq;
    Node start;
    start.vertex = sourceID;
    start.distance = 0;
    pq.insert(start);

    while (!pq.IsEmpty()) {
        Node cur = pq.extractHeap();
        if (cur.distance > dist[cur.vertex]) continue;     // outdated entry
        if (cur.vertex == destinationID) break;

        Location* loc = graph->FindLocation(cur.vertex);
        if (loc == nullptr) continue;

        for (Road* r = loc->roadHead; r != nullptr; r = r->next) {
            if (!r->getroadStatus()) continue;             // closed road
            int next = r->getDestinsationId();
            if (next < 0 || next >= 100 || graph->FindLocation(next) == nullptr) continue;

            double w = r->getDIstance();
            if (useCongestion) w *= multiplier(cur.vertex, next);

            if (dist[cur.vertex] + w < dist[next]) {
                if (pq.isFull()) continue;                 // heap limit of 100 entries
                dist[next] = dist[cur.vertex] + w;
                prev[next] = cur.vertex;
                Node n;
                n.vertex = next;
                n.distance = dist[next];
                pq.insert(n);
            }
        }
    }

    if (dist[destinationID] == INF) return res;

    // rebuild path backwards, then reverse it
    int tmp[100];
    int n = 0;
    for (int v = destinationID; v != -1 && n < 100; v = prev[v]) tmp[n++] = v;
    res.count = n;
    for (int i = 0; i < n; i++) res.path[i] = tmp[n - 1 - i];

    res.cost = dist[destinationID];
    for (int i = 0; i + 1 < res.count; i++) {
        Road* r = findRoad(res.path[i], res.path[i + 1]);
        if (r != nullptr) res.distance += r->getDIstance();
    }
    res.found = true;
    return res;
}

void Rerouting::printPath(const Result& r) const {
    for (int i = 0; i < r.count; i++) {
        Location* loc = graph->FindLocation(r.path[i]);
        std::cout << (loc ? loc->getName() : "?") << "(" << r.path[i] << ")";
        if (i + 1 < r.count) std::cout << " -> ";
    }
    std::cout << "\n";
}

void Rerouting::suggestRoute(int sourceID, int destinationID) const {
    if (sourceID < 0 || sourceID >= 100 || destinationID < 0 || destinationID >= 100) {
        std::cout << "Invalid. The ID location is out of boundary\n";
        return;
    }
    if (graph->FindLocation(sourceID) == nullptr) {
        std::cout << "Source location not found\n";
        return;
    }
    if (graph->FindLocation(destinationID) == nullptr) {
        std::cout << "Destination location not found\n";
        return;
    }
    if (sourceID == destinationID) {
        std::cout << "Source and destination are the same location\n";
        return;
    }

    Result normal = run(sourceID, destinationID, false);
    if (!normal.found) {
        std::cout << "No open route exists between these locations\n";
        return;
    }
    Result smart = run(sourceID, destinationID, true);

    std::cout << "\n===== CONGESTION-AWARE ROUTE =====\n";
    std::cout << "Shortest route (ignoring traffic):\n  ";
    printPath(normal);
    std::cout << "  Distance: " << normal.distance << " km\n";

    std::cout << "Best route (considering traffic):\n  ";
    printPath(smart);
    std::cout << "  Distance: " << smart.distance << " km\n";

    bool same = normal.count == smart.count;
    for (int i = 0; same && i < normal.count; i++) same = normal.path[i] == smart.path[i];

    if (same) {
        std::cout << "Result: Traffic does not change the best route.\n";
    } else {
        std::cout << "Result: REROUTED to avoid congestion (+"
                  << smart.distance - normal.distance << " km).\n";
    }
    std::cout << "==================================\n";
}