// 1. User selects Add Road in main.cpp
// 2. RoadNetwork calls Graph.addRoad()
// 3. If successful, RoadNetwork creates UndoRecord
// 4. RoadNetwork calls UndoManager.push(record)
// 5. User selects Undo
// 6. UndoManager reads the top record
// 7. UndoManager calls Graph.RemoveRoad()
// 8. UndoManager calls pop() to delete the record


#include <iostream>
#include "UndoManager.h"
UndoManager::UndoManager(Graph*g){
    top = nullptr;
    graph = g;

}
UndoManager::~UndoManager(){
    while (top != nullptr){
        pop();
    }
}
void UndoManager::push(UndoRecord record){
    UndoNode*newNode = new UndoNode;
    newNode->data = record;
    newNode->next = top;
    top = newNode;
}
void UndoManager::pop(){
    if (top == nullptr){
        std::cout <<"Record is empty"<<std::endl;
        return;
    }
    UndoNode*temp = top;
    top = top->next;
    delete temp;
}
bool UndoManager::Isempty(){
    return top == nullptr;
}
bool UndoManager::isFull(){
    return false;
}
void UndoManager::Undo(){
    if (top==nullptr){
        std::cout << "Record is empty"<<std::endl;
        return;
    }
    UndoRecord record = top->data;
    std::cout << "\nUndo Operation"<<std::endl;
    std::cout<< "Road: "<<record.sourceID<<" -> "<<record.destinationID<<std::endl;
    switch (record.type) {
    case ADD_ROAD: {
        RoadInfo info{};
        if (!graph->RemoveRoad(record.sourceID, record.destinationID, info)){
            return;
        }
        break;
    }
    case REMOVE_ROAD: {
        bool success  = graph->addRoad(record.sourceID,
            record.destinationID,record.oldDistance,record.oldSpeedlimit,record.isBiDirectional);
        if (!success) {
            return;
        }
        graph->UpdateRoadstatus(record.sourceID, record.destinationID, record.oldstatus);
        break;
    }
    case UPDATE_SPEEDLIMIT:
        graph->updateSpeedLimit(record.sourceID, record.destinationID, record.oldSpeedlimit);
        break;
    case UPDATE_DISTANCE:
        graph->updateDistance(record.sourceID, record.destinationID, record.oldDistance);
        break;
    case UPDATE_ROADSTATUS:
        graph->UpdateRoadstatus(record.sourceID, record.destinationID, record.oldstatus);
        break;
    default:
        break;
    }
    pop();
}