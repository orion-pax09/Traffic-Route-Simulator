#ifndef HASHTABLE_H
#define HASHTABLE_H
struct hash{
    int data;
    hash*next;
};
class HASHTable{
    private:
    hash*node;
    static const int size = 100;
    hash* Table[size];
    int index(int K){
        return K % size;
    }
    public:
    HASHTable();
    void insert(int K);
    bool search(int k);
    bool remove(int K);
    ~HASHTable();
    
};
#endif