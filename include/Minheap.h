#ifndef MINHEAP_H
#define MINHEAP_H
struct Node{
    int vertex;
    double distance;
};
class MinHeap{
    private:
    int size;
    Node Heap[100];
    int capacity;
    public:
    void swap(Node&a , Node&b);
    void HeapUp(int index);
    MinHeap();
    void insert(Node newnode);
    Node extractHeap();
    bool IsEmpty();
    bool isFull();
    void HeapifyDown(int index);
};
#endif