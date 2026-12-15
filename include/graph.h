#ifndef GRAPH_H
#define GRAPH_H

#include "Location.h"
#include "roadinfo.h"
class Graph{
    private:
    int totalLocation;
    public:
    Location*head;
    Graph();
    bool addLocation(int id , std::string&name);
    void displayGraph();
    bool RemoveLocation(int id);
    bool addRoad(int sourceID , int destinationID , double distance,
    int Limit , bool isbiDirectional);
    bool RemoveRoad(int sourceID , int DestinationID,RoadInfo&info);
    void OpenRoad(int sourceID , int destinationID);
    void closeRoad(int sourceID , int destinationID);
    void updateDistance(int sourceID , int destinationID , double newDistance);
    int getRoad() const;
    Location* FindLocation(int id);
    void updateSpeedLimit(int sourceId , int destinationID , int Limit);
    void UpdateRoadstatus(int sourceid , int destinationID , bool open);
    void SearchRoad(int sourceID , int destinationID);
    void CountRoads();
    void CountLocations();
    void DisplayAllInfo();
    ~Graph();
};
#endif