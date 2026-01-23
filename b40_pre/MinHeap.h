#ifndef MINHEAP_H
#define MINHEAP_H

#include <iostream>
#include <climits>

using namespace std;

class minHeapNode
{
    public:
    minHeapNode(int n, int d): num(n), distance(d){}
    int num;
    int distance;
};

class minHeap
{
    public:
    minHeap(int cap);
    ~minHeap();
    void decreaseDistOfNode(int num, int newDist);
    void minHeapify(int index);
    minHeapNode* removeMin();
    void printHeap();
    minHeapNode **heap;
    int *indexOfNodes;
    int capacity;
    int size;
};

#endif
