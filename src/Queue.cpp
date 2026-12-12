#include <iostream>
#include "Queue.h"
Queue::Queue(){
    front = nullptr;
    rear = nullptr;
}
void Queue::Enqueue(int sourceID){
    QueueNode*newNode = new QueueNode;
    newNode->data = sourceID;
    newNode->next = nullptr;
    if (front==nullptr){
        front = newNode;
        rear = newNode;
    }
    else{
        rear->next = newNode;
        rear = newNode;
    }
}
bool Queue::IsEmpty(){
    return front == nullptr;
}
void Queue::Dequeue(){
    if (IsEmpty()){
        std::cout << "Queue is empty"<<std::endl;
        return;
    }
    QueueNode*temp = front;
    front = front->next;
    if (front==nullptr){
        rear = nullptr;
    }
    delete temp;
}
int Queue::peek(){
    if (IsEmpty()){
        return -1;
    }
    return front->data;
}
