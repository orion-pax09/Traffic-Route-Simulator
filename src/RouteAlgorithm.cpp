#include <iostream>
#include <limits>
#include "RouteAlgorithm.h"
#include <vector>
#include "Queue.h"
#include "Road.h"

RouteAlgorithm::RouteAlgorithm(Graph* g) {
    graph = g;
}

void RouteAlgorithm::RouteDetails(int sourceID, int destinationID) {
    RouteResult route = RunDijkstra(sourceID, destinationID, -1, -1, false, false);

    if (route.Distance < 0) {
        return;
    }

    std::cout << "================= Route Details =================" << std::endl;

    for (int i = 0; i < route.count - 1; i++) {
        int path = route.Path[i];
        int dest = route.Path[i + 1];

        Location* source = graph->FindLocation(path);

        if (source == nullptr) {
            std::cout << "Source Location not found" << std::endl;
            return;
        }

        Road* roadtemp = source->roadHead;

        while (roadtemp != nullptr && roadtemp->getDestinsationId() != dest) {
            roadtemp = roadtemp->next;
        }

        if (roadtemp == nullptr) {
            std::cout << "Road not found" << std::endl;
            return;
        }

        std::cout << "Road toward destination ID: " << roadtemp->getDestinsationId() << std::endl;
        std::cout << "Road Speed Limit: " << roadtemp->getSpeedLimit() << std::endl;
        std::cout << "Road Status: "
                  << (roadtemp->getroadStatus() ? "Open" : "Closed") << std::endl;
        std::cout << "Distance: " << roadtemp->getDIstance() << std::endl;
        std::cout << (roadtemp->getbiDirectional() ? "Two-way" : "One-way") << std::endl;
    }
    std::cout << "Total Route distance: " << route.Distance << " km" << std::endl;
    std::cout << "=====================================================" << std::endl;
    double time = 0;
    for (int i = 0; i < route.count - 1; i++) {
        int path = route.Path[i];
        int dest = route.Path[i + 1];
        Location* source = graph->FindLocation(path);
        if (source == nullptr) {
            return;
        }
        Road* roadtemp = source->roadHead;
        while (roadtemp != nullptr && roadtemp->getDestinsationId() != dest) {
            roadtemp = roadtemp->next;
        }
        if (roadtemp == nullptr || roadtemp->getSpeedLimit() <= 0) {
            return;
        }
        time += roadtemp->getDIstance() / roadtemp->getSpeedLimit();
    }
    std::cout << "Estimated Travel Time: " << time << " hours" << std::endl;
    std::cout << "=====================================================" << std::endl;
}

double RouteAlgorithm::EstimationTime(int sourceID , int destinationID){
    if (sourceID < 0 || sourceID >= 100 || destinationID < 0 || destinationID >= 100){
        std::cout << "Invalid. The ID location is out of boundary"<<std::endl;
        return -1;
    }
    RouteResult route = RunDijkstra(sourceID, destinationID, -1, -1, false, false);
    if (route.Distance < 0) {
        return -1;
    }
    double Time=0;
    for (int i = 0 ; i < route.count-1 ; i++){
        int path = route.Path[i];
        int destination = route.Path[i+1];
        Location*source = graph->FindLocation(path);
        if (source==nullptr){
            std::cout << "Source Location not found"<<std::endl;
            return -1;
        }
        Road*roadtemp = source->roadHead;
        if (roadtemp==nullptr){
            std::cout << "Road not connected to source Location"<<std::endl;
            return -1;
        }
        while (roadtemp!=nullptr&&roadtemp->getDestinsationId()!=destination){
            roadtemp = roadtemp->next;
        }
        if (roadtemp==nullptr){
            std::cout << "Destination location not found"<<std::endl;
            return -1;
        }
        if (roadtemp->getSpeedLimit()<=0){
            std::cout << "Invalid Speed Limit"<<std::endl;
            return -1;
        }
        Time += roadtemp->getDIstance() / roadtemp->getSpeedLimit();
    }
    std::cout << "Estimated Travel Time in hours: " << Time << std::endl;
    return Time;
}
RouteResult RouteAlgorithm::RunDijkstra(int sourceID, int destinationID , int avoidSourceID , int avoidDestinationID ,bool avoidRoad , bool avoidReverse) {
        if (sourceID < 0 || sourceID >= 100 || destinationID < 0 || destinationID >=100){
        std::cout << "Invalid. The ID location is out of boundary"<<std::endl;
        return {-1, {}, 0};
    }
    Location*source = graph->FindLocation(sourceID);
    Location*destination = graph->FindLocation(destinationID);

    if (source== nullptr){
        std::cout << "Source Location not found"<<std::endl;
        return {-1, {}, 0};
    }
    if (destination==nullptr){
        std::cout << "Destination Location not found"<<std::endl;
        return {-1, {}, 0};
    }
    double dist[100];
    int prev[100];
    int path[100];
    int count = 0;
    // Step 1: Initialize arrays
    for (int i = 0; i < 100; i++) {
        dist[i] = std::numeric_limits<double>::infinity();
        prev[i] = -1;
    }

    dist[sourceID] = 0;
    MinHeap pq;
    Node start;
    start.vertex = sourceID;
    start.distance = 0;
    pq.insert(start);
    // Step 3: Process locations
    while (!pq.IsEmpty()) {
        Node current = pq.extractHeap();
        // Skip outdated entries
        if (current.distance > dist[current.vertex]) {
            continue;
        }
        // Find current location
        Location* currentLocation =
            graph->FindLocation(current.vertex);
        if (currentLocation == nullptr) {
            continue;
        }
        // Step 4: Traverse neighboring roads
        Road* road = currentLocation->roadHead;
        while (road != nullptr) {
            // Ignore closed roads
            if (!road->getroadStatus()) {
                road = road->next;
                continue;
            }
            int neighbor = road->getDestinsationId();
            if (neighbor <0 || neighbor >=100){
                road = road->next;
                continue;
            }
            if (graph->FindLocation(neighbor)==nullptr){
                road=road->next;
                continue;
            }
            // Skip selected road
            if (avoidRoad &&current.vertex == avoidSourceID && neighbor == avoidDestinationID) {
                road = road->next;
                    continue;
                }
            // Skip reverse direction if bidirectional
            if (avoidRoad && avoidReverse && current.vertex == avoidDestinationID && neighbor == avoidSourceID) {
                road = road->next;
                continue;
            }
            double newDistance =
                current.distance + road->getDIstance();
            // Step 5: Edge relaxation
            if (newDistance < dist[neighbor]) { //dist[0] was infinity
                dist[neighbor] = newDistance; // infinity is now updated to new shortest distance
                // Store previous location
                prev[neighbor] = current.vertex;
                // Insert improved distance into MinHeap
                Node next;
                next.vertex = neighbor;
                next.distance = newDistance;
                pq.insert(next);
            }
            road = road->next;
        }
    }
    // Step 6: Check destination
    if (dist[destinationID] ==
        std::numeric_limits<double>::infinity()) {
        std::cout << "No route available." << std::endl;
        return {-1, {}, 0};
    }
    // Step 7: Display shortest distance
    std::cout << "Shortest distance: "
              << dist[destinationID] << " km" << std::endl;
    // Step 8: Reconstruct path
    int current = destinationID;
    while (current != -1 && count < 100) {
        path[count] = current;
        count++;
        current = prev[current];
    }

    std::cout << "======================= SHORTEST PATH ======================="<<std::endl;
    for (int i = count -1 ; i >=0 ; i--) {
        Location*currentLocation = graph->FindLocation(path[i]);
        if (currentLocation!=nullptr){
            std::cout << currentLocation->getName() << "(ID: "<<currentLocation->getID() << ")";
        }
        if (i > 0) {
            std::cout << " -> ";
        }
    }
    std::cout << std::endl;
    RouteResult result{};
    result.Distance = dist[destinationID];
    result.count = count;
    for (int i = 0; i < count; ++i) {
        result.Path[i] = path[count - i - 1];
    }
    return result;
}
double RouteAlgorithm::RouteDistance(int sourceID , int destinationID){
    if (sourceID<0||sourceID>=100){
        std::cout << "Invalid Source Location ID"<<std::endl;
        return -1;
    }
    if (destinationID<0||destinationID>=100){
        std::cout << "Invalid destination Location ID"<<std::endl;
        return -1;
    }
    RouteResult route = RunDijkstra(sourceID,destinationID,-1,-1,false,false);
    if (route.Distance == -1){
        return -1;
    }
    std::cout << "Total Distance: "<<route.Distance<<" km"<<std::endl;
    return route.Distance;
}
bool RouteAlgorithm::CheckCOnnectivity(int sourceID){
    int visitedcount = BFS(sourceID);
    if (visitedcount==-1){
        return false;
    }
    int totalLocations = 0;
    for (Location* location = graph->head; location != nullptr; location = location->next) {
        ++totalLocations;
    }
    if (visitedcount == totalLocations){
        std::cout << "Network is connected"<<std::endl;
        return true;
    }
    std::cout << "Network is not connected"<<std::endl;
    return false;
}
int RouteAlgorithm::BFS(int sourceID){
    int totalvisited = 0;
    if (sourceID<0 || sourceID>=100){
        std::cout << "Invalid Source ID. Enter the 0-99"<<std::endl;
        return -1;
    }
    Location*source = graph->FindLocation(sourceID);
    if (source == nullptr){
        std::cout << "Source Location not found"<<std::endl;
        return -1;
    }
    //create vector array 100 of false 
    std::vector<bool>vis(100 , false);
    Queue Q;
    vis[sourceID] = true;
    Q.Enqueue(sourceID);
    while (!Q.IsEmpty()){
        int currentID = Q.peek();
        Q.Dequeue();
        totalvisited++;
        std::cout<< currentID<<" ";
        Location*current = graph->FindLocation(currentID);
        Road*temp = current->roadHead;
        while (temp!=nullptr){
            int neighbourID = temp->getDestinsationId();
            if (neighbourID>=0&&neighbourID<100 && temp->getroadStatus()&&!vis[neighbourID]&&graph->FindLocation(neighbourID)!=nullptr){
                vis[neighbourID] = true;
                Q.Enqueue(neighbourID);
            }
            temp = temp->next;
        }
    }
    std::cout << "Total Route visited from "<<sourceID<<": " <<totalvisited<<std::endl;
    return totalvisited;
}
void RouteAlgorithm::DFS(int sourceID){
        if (sourceID < 0 || sourceID >= 100){
        std::cout << "Invalid source location ID"<<std::endl;
        return;
    }
    std::vector<bool>vis(100,false);
    Location*source = graph->FindLocation(sourceID);
    if (source == nullptr){
        std::cout << "Source location not found"<<std::endl;
        return;
    }
    vis[sourceID] = true;
    DFSHelpher(sourceID , vis);
    std::cout << std::endl;
}
void RouteAlgorithm::DFSHelpher(int currentID , std::vector<bool>&vis){
    std::cout << currentID << " ";
    Location* current = graph->FindLocation(currentID);
    if (current == nullptr){
        return;
    }
    Road* road = current->roadHead;
    while (road != nullptr){
        int neighbourID = road->getDestinsationId();
        if (neighbourID >= 0 && neighbourID < 100 &&
            road->getroadStatus() && !vis[neighbourID]&&graph->FindLocation(neighbourID)!=nullptr){
            vis[neighbourID] = true;
            DFSHelpher(neighbourID, vis);
        }
        road = road->next;
    }
    
}
void RouteAlgorithm::Dijkstra(int sourceID , int destinationID){
    RunDijkstra(sourceID , destinationID,-1,-1,false,false);
}
void RouteAlgorithm::AlternativeRoute(int sourceID , int DestinationID , int avoidsourceID , int avoidDestinationID){
    if (sourceID<0||sourceID>=100||DestinationID <0||DestinationID>=100||avoidsourceID<0||avoidsourceID>=100 || avoidDestinationID<0||
        avoidDestinationID>=100){
        std::cout<< "Invalid Location ID"<<std::endl;
        return;
    }
    Location*source=graph->FindLocation(sourceID);
    Location*destination=graph->FindLocation(DestinationID);
    if (source==nullptr){
        std::cout << "Source location not found"<<std::endl;
        return;
    }
    if (destination==nullptr){
        std::cout << "Destination location not found"<<std::endl;
        return;
    }
    Location*avoidsource = graph->FindLocation(avoidsourceID);
    Location*avoiddest = graph->FindLocation(avoidDestinationID);
    if (avoidsource==nullptr||avoiddest==nullptr){
        std::cout << "Avoided road location not found"<<std::endl;
        return;
    }
    Road*avoidedROad = avoidsource->roadHead;
    while (avoidedROad!=nullptr){
        if (avoidedROad->getDestinsationId()==avoidDestinationID){
            break;
        }
        avoidedROad=avoidedROad->next;
    }
    if (avoidedROad==nullptr){
        std::cout << "The selected road does not exist"<<std::endl;
        return;
    }
    bool isreverse = avoidedROad->getbiDirectional();
    std::cout << "Finding alternative route...."<<std::endl;
    RunDijkstra(sourceID , DestinationID , avoidsourceID , avoidDestinationID , true , isreverse);
}
