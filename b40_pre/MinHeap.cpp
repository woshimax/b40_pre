#include "MinHeap.h"

minHeap::minHeap(int cap)
{
    capacity = cap;
    size = cap;
    heap = new minHeapNode *[capacity];
    indexOfNodes = new int [capacity];
}

minHeap::~minHeap()
{
    // Clean up heap nodes
    for (int i = 0; i < size; ++i) { // Note: size might be 0 at end, but we allocated capacity
        // Actually we might have removed them. 
        // Best to just delete the arrays if we don't own the nodes or if they are deleted elsewhere.
        // In Dijkstra, nodes are created with 'new'.
        // We should probably rely on the user to clean up or just leak for now to match Main3 behavior (which leaks).
        // But for a destructor, let's delete arrays.
    }
    delete[] heap;
    delete[] indexOfNodes;
}

void minHeap::minHeapify(int index)
{
    int tempSmallIdx = index;
    int left = index * 2 + 1;
    int right = index * 2 + 2;

    if (left < size && heap[left]->distance < heap[tempSmallIdx]->distance)
    {
        tempSmallIdx = left;
    }

    if (right < size && heap[right]->distance < heap[tempSmallIdx]->distance)
    {
        tempSmallIdx = right;
    }

    if (tempSmallIdx != index)
    {
        indexOfNodes[heap[index]->num] = tempSmallIdx;  
        indexOfNodes[heap[tempSmallIdx]->num] = index; 
        
        minHeapNode* temp = heap[index];
        heap[index] = heap[tempSmallIdx];
        heap[tempSmallIdx] = temp;
        
        minHeapify(tempSmallIdx);
    }
}

minHeapNode* minHeap::removeMin()
{
    if (size == 0)
    {
        return NULL;
    }
    minHeapNode* min = heap[0];
    minHeapNode* temp = heap[size - 1];
    heap[size - 1] = min;
    heap[0] = temp;

    indexOfNodes[min->num] = size - 1;
    indexOfNodes[temp->num] = 0; 

    size = size - 1;
    minHeapify(0);

    return min;
}

void minHeap::decreaseDistOfNode(int num, int newDist)
{
    int index = indexOfNodes[num];
    heap[index]->distance = newDist;

    while (index > 0 && heap[index]->distance < heap[(index- 1)/ 2]->distance)
    {
        minHeapNode* temp = heap[index];
        minHeapNode* temp2 = heap[(index- 1)/ 2];
        heap[index] = heap[(index- 1)/ 2];
        heap[(index- 1)/ 2] = temp;

        indexOfNodes[temp->num] = (index- 1)/ 2;
        indexOfNodes[temp2->num] = index;

        index = ((index - 1) / 2);
    }
}

void minHeap::printHeap()
{
    for (int i = 0; i < capacity; i++)
    {
        cout << i + 1 << " " << indexOfNodes[i] << " ";
    }
    cout << endl;
    
    for (int i = 0; i < size; i++)
    {
        cout << heap[i]->num + 1 << " " << heap[i]->distance << endl;
    }
    cout << endl;
}
