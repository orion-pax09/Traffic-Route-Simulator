#ifndef QUEUE_H
#define QUEUE_H
struct QueueNode{
    int data;
    QueueNode*next;
};
class Queue{
    private:
    QueueNode*front;
    QueueNode*rear;
    int data;
    public:
    QueueNode*Q;
    Queue();
    void Enqueue(int sourceID);
    void Dequeue();
    int peek();
    bool IsEmpty();
    bool isFull();
};
#endif