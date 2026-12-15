
#include <iostream>
#include "Queue.h"

using namespace std;

// Constructor
Queue::Queue() {
    front = nullptr;
    rear = nullptr;
    Q = nullptr;
}

// Destructor
Queue::~Queue() {
    while (!IsEmpty()) {
        Dequeue();
    }
}

// Insert vehicle at rear
void Queue::Enqueue(int vehicleID) {

    QueueNode* newNode = new QueueNode;

    newNode->data = vehicleID;
    newNode->next = nullptr;

    if (front == nullptr) {
        front = newNode;
        rear = newNode;
    }
    else {
        rear->next = newNode;
        rear = newNode;
    }
}

// Check whether queue is empty
bool Queue::IsEmpty() {
    return front == nullptr;
}

// Remove vehicle from front
void Queue::Dequeue() {

    if (IsEmpty()) {
        cout << "Queue is empty!" << endl;
        return;
    }

    QueueNode* temp = front;

    front = front->next;

    if (front == nullptr) {
        rear = nullptr;
    }

    delete temp;
}

// Get first vehicle ID
int Queue::peek() {

    if (IsEmpty()) {
        return -1;
    }

    return front->data;
}

// Linked queue has no fixed capacity
bool Queue::isFull() {
    return false;
}

// Check whether vehicle already exists
bool Queue::Contains(int vehicleID) {

    QueueNode* current = front;

    while (current != nullptr) {

        if (current->data == vehicleID) {
            return true;
        }

        current = current->next;
    }

    return false;
}

// Display waiting vehicles
void Queue::Display() {

    if (IsEmpty()) {
        cout << "No vehicles are waiting at this junction."
             << endl;
        return;
    }

    QueueNode* current = front;

    cout << "Waiting Vehicle IDs: ";

    while (current != nullptr) {

        cout << current->data;

        if (current->next != nullptr) {
            cout << " -> ";
        }

        current = current->next;
    }

    cout << endl;
}
