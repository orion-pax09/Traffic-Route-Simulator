#ifndef UNDOMANAGER_H
#define UNDOMANAGER_H
#include "graph.h"
enum OperationType{
    ADD_ROAD,
    REMOVE_ROAD,
    UPDATE_SPEEDLIMIT,
    UPDATE_ROADSTATUS,
    UPDATE_DISTANCE
};
struct  UndoRecord
{
    OperationType type;
    int sourceID;
    int destinationID;
    double oldDistance;
    int oldSpeedlimit;
    bool oldstatus;
    bool isBiDirectional;
};
struct UndoNode{
    UndoRecord data;
    UndoNode*next;
};
class UndoManager{
    private:
    UndoNode*top;
    Graph*graph;
    public:
    UndoManager(Graph*g);
    void push(UndoRecord record);
    // to remove the latest record
    void pop();
    // reverse the last operation and remove its record
    void Undo();
    ~UndoManager();
    bool Isempty();
    bool isFull();
};
#endif