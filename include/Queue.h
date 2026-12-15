
#ifndef QUEUE_H
#define QUEUE_H

struct QueueNode {
    int data;
    QueueNode* next;
};

class Queue {
private:
    QueueNode* front;
    QueueNode* rear;

public:
    QueueNode* Q;

    Queue();

    ~Queue();

    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    void Enqueue(int vehicleID);

    void Dequeue();

    int peek();

    bool IsEmpty();

    bool isFull();

    bool Contains(int vehicleID);

    void Display();
};

#endif
