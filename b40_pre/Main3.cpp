#include "Edge.h"
#include <iostream>
#include <string>
#include <cmath>
#include <cstring>
#include <climits>
#include <stdio.h> 
#include <stdlib.h>
#include <fstream>
#include <sstream>
 
using namespace std;

int numVert;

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
    minHeap(int cap): capacity(cap), size(cap){}
    void decreaseDistOfNode(int num, int newDist);
    void minHeapify(int index);
    void add(minHeapNode* node);
    minHeapNode* removeMin();
    void printHeap();
    minHeapNode **heap;
    int *indexOfNodes;
    int capacity;
    int size;

    private:
    int numCurrNodes;
    
};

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
        //tempSmallIdx contains position of smaller node, which is to be the new position of the node at idx  
        indexOfNodes[heap[index]->num] = tempSmallIdx;  
        //smaller node will now occupy position that the node at index had
        indexOfNodes[heap[tempSmallIdx]->num] = index; 
        
        //swap elements in heap array
        minHeapNode* temp = heap[index];
        heap[index] = heap[tempSmallIdx];
        heap[tempSmallIdx] = temp;
        
        //recurse down, tempSmallIdx contains index of swapped node
        minHeapify(tempSmallIdx);

    }
}

minHeapNode* minHeap::removeMin()
{
    if (size == 0)
    {
        return NULL;
    }
    //extract minimum
    minHeapNode* min = heap[0];

    //swap min and last node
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
        //cout << heap[i]->num << " " << heap[i]->distance << endl;
    }
    cout << endl;
    
    for (int i = 0; i < size; i++)
    {
        cout << heap[i]->num + 1 << " " << heap[i]->distance << endl;
    }
    cout << endl;
}


void djikstra(int **adjMatrix, int startNode)
{
    minHeap* minheap = new minHeap(numVert);
    minheap->heap = new minHeapNode *[minheap->capacity];  
    minheap->indexOfNodes = new int [minheap->capacity];

    int *distArr = new int[numVert];

    for (int i = 0; i < numVert; i++)
    {
        minheap->heap[i] = new minHeapNode(i, INT_MAX); 
        minheap->indexOfNodes[i] = i;
        distArr[i] = INT_MAX;
    }

    minHeapNode* startnode = new minHeapNode(startNode, 0);
    minheap->heap[startNode] = startnode;
    minheap->decreaseDistOfNode(startNode, 0);


    while (minheap->size > 0)
    {
        minHeapNode* min = minheap->removeMin();
        
        distArr[min->num] = min->distance;

        for (int i = 0; i < numVert; i++)
        {
            
            if (minheap->indexOfNodes[i] < minheap->size && distArr[min->num] != INT_MAX && adjMatrix[min->num][i] == 1)
            {
                //cout << i << endl;
                int tempInd = minheap->indexOfNodes[i];
                //minheap->printHeap();
                if (min->distance + 1 < minheap->heap[tempInd]->distance)
                {
                    minheap->decreaseDistOfNode(i, min->distance + 1);
                }
                //minheap->printHeap();
                
            }
            
        }

    }

    for (int i = 0; i < numVert; i++)
    {
        cout << "  " << i + 1 << ": " << distArr[i] << endl;
    }
    
    //return 1;
}

int main()
{
    // start of the initial pipeline that loads the test case file stream from std::cin

    int numOfVertices;
    int numOfEdges;

    if(!std::cin.eof())
    {
        std::cin >> numOfVertices;
        std::cin >> numOfEdges;
        numVert = numOfVertices;
    }
    else
    {
        std::cout<<"Input not found!"<<std::endl;
        return NULL;
    }
    
    int** adjmatrix = new int *[numOfVertices];
    
    for (int i = 0; i < numOfVertices; i++)
    {
        adjmatrix[i] = new int[numOfVertices];

        for (int j = 0; j < numOfVertices; j++)
        {
           adjmatrix[i][j] = 0;
        }
    }

    while(!std::cin.eof())
    {
        int startVertice;
        int endVertice;
        std::cin >> startVertice;
        std::cin >> endVertice;
        //cout << startVertice << " " << endVertice << endl;
        Edge* newEdge = new Edge(startVertice, endVertice);
        adjmatrix[endVertice - 1][startVertice - 1] = 1;
        adjmatrix[startVertice - 1][endVertice - 1] = 1;
        // Here is where you load up the Graph object
    }

    // And here is where you start working on the three tasks
    
    //Task 1
    
    cout << "The adjacency matrix of G:" << endl;
    for (int i = 0; i < numOfVertices; i++)
    {
        for (int j = 0; j < numOfVertices; j++)
        {
            cout << adjmatrix[i][j] << " ";
        }
        cout << endl;
    }
    cout << endl;
    
    //Task 2
    cout << "The odd degree vertices in G:" << endl;
    linkedList list;
    for (int i = 0; i < numOfVertices; i++)
    {
        int count = 0;
        for (int j = 0; j < numOfVertices; j++)
        { 
            if (adjmatrix[i][j] == 1)
            {
                count++;
            }  
        }

        if (count % 2 == 1)
        {
            list.insertTail(i + 1);
        }
        
    }


    cout << "O = { ";
    list.printList();
    cout << "}" << endl << endl;

    //Task 3    
    node* temp = list.head;
    while (temp != NULL)
    {
        cout << "Single source shortest path lengths from node " << temp->data << endl;
        djikstra(adjmatrix, temp->data - 1);

        temp = temp->next;
    }
    
    
    return 0;
}




/*
    minHeap* minheap = new minHeap(numOfVertices);
    minheap->heap = new minHeapNode *[minheap->capacity];  
    minheap->indexOfNodes = new int [minheap->capacity];
    for (int i = 0; i < minheap->capacity; i++)
    {
        minHeapNode* tempNode = new minHeapNode(i, i);
        
        minheap->heap[i] = tempNode;
        minheap->indexOfNodes[i] = i;
        
    } 
    //minheap->heap[1] = new minHeapNode(1, 5);
    minheap->printHeap();
    //minHeapNode* bruh = minheap->removeMin();
    cout << endl;
    //minheap->minHeapify(1);
    minheap->decreaseDistOfNode(6, 1);
    minheap->printHeap();
    cout << endl;
    /*
    minheap->printHeap();
    minHeapNode* bruh = minheap->removeMin();
    cout << endl;
    minheap->printHeap();
    bruh = minheap->removeMin();
    cout << endl;
    minheap->printHeap();
    bruh = minheap->removeMin();
    cout << endl;
    minheap->printHeap();
    bruh = minheap->removeMin();
    */



    





