#include "Minheap.h"
#include <iostream>
MinHeap::MinHeap(){
    size = 0;
    capacity = 100;
}
void MinHeap::swap(Node&a , Node&b){
    Node temp = a;
    a = b;
    b = temp;
}
void MinHeap::HeapUp(int index){
    while (index > 0){
        int parent = (index-1)/2;
        if (Heap[parent].distance > Heap[index].distance){
            swap(Heap[parent] , Heap[index]);
        }
        index = parent;
    }
}
void MinHeap::insert(Node newnode){
    if (size == capacity){
        std::cout << "Size is full"<<std::endl;
        return;
    }
    Heap[size] = newnode;
    size++;
    MinHeap::HeapUp(size-1);
}
void MinHeap::HeapifyDown(int index) {
    while (2 * index + 1 < size) {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int smallest = left;
        if (right < size &&
            Heap[right].distance < Heap[left].distance) {
            smallest = right;
        }
        if (Heap[index].distance <= Heap[smallest].distance) {
            break;
        }
        swap(Heap[index], Heap[smallest]);
        index = smallest;
    }
}
Node MinHeap::extractHeap(){
    Node min = Heap[0];
    Heap[0] = Heap[size-1];
    size--;
    MinHeap::HeapifyDown(0);
    return min;
}
bool MinHeap::IsEmpty(){
    return size == 0;
}
bool MinHeap::isFull(){
    return size == capacity;
}