#include "Edge.h"
#include "MinHeap.h"
#include "GraphAnalyzer.h"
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


// minHeap classes moved to MinHeap.h/cpp


void djikstra(int **adjMatrix, int startNode)
{
    minHeap* minheap = new minHeap(numVert);
    // Allocations handled in MinHeap constructor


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
    cout << endl;

    //Task 4: Crucial Proteins
    GraphAnalyzer analyzer(adjmatrix, numOfVertices);
    analyzer.performCentralityAnalysis();
    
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



    





