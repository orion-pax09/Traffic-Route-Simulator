#include "RoadNetwork.h"
#include "HashTable.h"
#include "Road.h"
#include <iostream>
void RoadNetwork::ShowNetwork(){
    std::cout << "================= Current Network ================="<<std::endl;
    graph.DisplayAllInfo();
    std::cout << "==================================================="<<std::endl;
}
RoadNetwork::RoadNetwork():routealgo(&graph) , undomanager(&graph){
}
void RoadNetwork::AddLocation(int id , std::string name){
    bool success = graph.addLocation(id , name);
    if (success){
        hash.insert(id);
    }
    ShowNetwork();
}
void RoadNetwork::RemoveRoad(int sourceID, int destinationID) {
    RoadInfo info{};
    bool success = graph.RemoveRoad(sourceID, destinationID, info);
    if (success) {
        UndoRecord record{};
        record.type = REMOVE_ROAD;
        record.sourceID = sourceID;
        record.destinationID = destinationID;
        record.oldDistance = info.distance;
        record.oldSpeedlimit = info.SpeedLimit;
        record.oldstatus = info.IsOpen;
        record.isBiDirectional = info.IsBidirectional;
        undomanager.push(record);
        std::cout << "Undo record saved" << std::endl;
    }
    ShowNetwork();
    
}
void RoadNetwork::RemoveLocation(int sourceID){
    bool success = graph.RemoveLocation(sourceID);
    if (success){
        hash.remove(sourceID);
    }
    ShowNetwork();
    
}
void RoadNetwork::AddRoad(int sourceID , int DestinationID ,  double distance , int Limit , bool isBidirectional ){
    UndoRecord record{};
    record.type = ADD_ROAD;
    record.sourceID = sourceID;
    record.destinationID = DestinationID;
    bool success = graph.addRoad(sourceID , DestinationID , distance , Limit , isBidirectional);
    if (success){
        undomanager.push(record);
        std::cout << "Undo record saved."<<std::endl;
    }
    ShowNetwork();
    
}
void RoadNetwork::FindshortestRoute(int sourceID , int destinationID){
    routealgo.Dijkstra(sourceID , destinationID);
}
void RoadNetwork::UndoLastOperation(){
    undomanager.Undo();
    ShowNetwork();
}
void RoadNetwork::DisplayGraph(){
    ShowNetwork();
}
bool RoadNetwork::SearchLocation(int sourceID){
    if (hash.search(sourceID)){
        std::cout << "Location found in HashTable"<<std::endl;
        return true;
    }
    std::cout << "Location not found"<<std::endl;
    return false;
}
void RoadNetwork::UpdateDistance(int sourceID, int destinationID, double distance){
    Location* source = graph.FindLocation(sourceID);
    if (source == nullptr) {
        return;
    }
    Road* road = source->roadHead;
    while (road != nullptr && road->getDestinsationId() != destinationID) {
        road = road->next;
    }
    if (road == nullptr) {
        return;
    }
    UndoRecord record{};
    record.type = UPDATE_DISTANCE;
    record.sourceID = sourceID;
    record.destinationID = destinationID;
    record.oldDistance = road->getDIstance();
    graph.updateDistance(sourceID, destinationID, distance);
    undomanager.push(record);
    ShowNetwork();
    
}
void RoadNetwork::UpdateSpeedLimit(int sourceID, int destinationID, int limit){
    Location* source = graph.FindLocation(sourceID);
    if (source == nullptr) {
        return;
    }
    Road* road = source->roadHead;
    while (road != nullptr && road->getDestinsationId() != destinationID) {
        road = road->next;
    }
    if (road == nullptr) {
        return;
    }
    UndoRecord record{};
    record.type = UPDATE_SPEEDLIMIT;
    record.sourceID = sourceID;
    record.destinationID = destinationID;
    record.oldSpeedlimit = road->getSpeedLimit();
    graph.updateSpeedLimit(sourceID, destinationID, limit);
    undomanager.push(record);
    ShowNetwork();
    
}
void RoadNetwork::OpenRoad(int sourceID, int destinationID){
    Location*source = graph.FindLocation(sourceID);
    if (source==nullptr){
        return;
    }
    Road*road = source->roadHead;
    while (road!=nullptr&&road->getDestinsationId()!=destinationID){
        road = road->next;
    }
    if (road==nullptr){
        return;
    }
    if (road->getroadStatus()==true){
        std::cout << "Road is already opened"<<std::endl;
        return;
    }
    UndoRecord record{};
    record.type = UPDATE_ROADSTATUS;
    record.sourceID = sourceID;
    record.destinationID = destinationID;
    record.oldstatus = road->getroadStatus();
    road->setroadStatus(true);
    undomanager.push(record);
    std::cout << "Undo record saved"<<std::endl;
    ShowNetwork();
    
}
void RoadNetwork::CloseRoad(int sourceID, int destinationID){
    Location*source = graph.FindLocation(sourceID);
    if (source==nullptr){
        return;
    }
    Road*road = source->roadHead;
    while (road!=nullptr && road->getDestinsationId()!=destinationID){
        road = road->next;
    }
    if (road == nullptr){
        return;
    }
    if (road->getroadStatus()==false){
        std::cout << "Road is already closed."<<std::endl;
        return;
    }
    UndoRecord record{};
    record.type = UPDATE_ROADSTATUS;
    record.sourceID = sourceID;
    record.destinationID = destinationID;
    record.oldstatus = road->getroadStatus();
    road->setroadStatus(false);
    undomanager.push(record);
    std::cout << "Undo record saved."<<std::endl;
    ShowNetwork();

    
}

void RoadNetwork::RouteDetails(int sourceID, int destinationID) {
    routealgo.RouteDetails(sourceID, destinationID);
}

void RoadNetwork::DisplayStatistics() {
    std::cout << "\n========== NETWORK STATISTICS ==========\n";
    graph.DisplayAllInfo();
    std::cout << "=========================================\n";
}


// BFS
void RoadNetwork::FindReachableLocations(int sourceID) {
    routealgo.BFS(sourceID);
}

// DFS
void RoadNetwork::ExploreNetwork(int sourceID) {
    routealgo.DFS(sourceID);
}

// Alternative Route
void RoadNetwork::AlternativeRoute(int sourceID, int destinationID,
                                    int avoidSourceID, int avoidDestinationID) {
    routealgo.AlternativeRoute(sourceID, destinationID,
                               avoidSourceID, avoidDestinationID);
}

// Route Distance
double RoadNetwork::RouteDistance(int sourceID, int destinationID) {
    return routealgo.RouteDistance(sourceID, destinationID);
}

// Estimated Travel Time
double RoadNetwork::EstimationTime(int sourceID, int destinationID) {
    return routealgo.EstimationTime(sourceID, destinationID);
}

// Connectivity
bool RoadNetwork::CheckConnectivity(int sourceID) {
    return routealgo.CheckCOnnectivity(sourceID);
}
