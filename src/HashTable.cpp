#include <iostream>
#include "HashTable.h"


HASHTable::HASHTable(){
    for (int i = 0 ; i < 100 ; i++){
        Table[i] = nullptr;
    }

}

void HASHTable::insert(int K){
    int i = index(K);
    if (search(K)){
        return;
    }
    hash*newNode = new hash;
    newNode->data = K;
    newNode->next = Table[i];
    Table[i] = newNode;
}
bool HASHTable::search(int K){
    int i = index(K);
    hash*temp = Table[i];
    while (temp!=nullptr&&temp->data!=K){
        temp = temp->next;
    }
    if (temp==nullptr){
        return false;
    }
    else{
        return true;
    }
}
bool HASHTable::remove(int K){
    int i = index(K);
    hash*temp = Table[i];
    hash*prev = nullptr;
    while (temp!=nullptr&&temp->data!=K)
    {
        prev = temp;
        temp=temp->next;
    }
    if (temp==nullptr){
        return false;
    }
    if (prev == nullptr){
        Table[i] = temp->next;
    }
    else{
        prev->next = temp->next;
    }
    delete temp;
    return true;
}
HASHTable::~HASHTable(){
    for (int i = 0 ; i < 100 ; i++){
        hash*temp=Table[i];
        while (temp!=nullptr){
            hash*nextnode = temp->next;
            delete temp;
            temp = nextnode;
        }
        Table[i] = nullptr;
    }
}