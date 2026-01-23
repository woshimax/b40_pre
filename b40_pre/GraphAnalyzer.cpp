#include "GraphAnalyzer.h"

GraphAnalyzer::GraphAnalyzer(int** matrix, int v)
{
    adjMatrix = matrix;
    numVert = v;
    closenessCentrality = new double[numVert];
}

long long GraphAnalyzer::getSumOfShortestPaths(int startNode)
{
    minHeap* minheap = new minHeap(numVert);
    // heap and indexOfNodes are already allocated in constructor of minHeap

    int *distArr = new int[numVert];

    for (int i = 0; i < numVert; i++)
    {
        minheap->heap[i] = new minHeapNode(i, INT_MAX); 
        minheap->indexOfNodes[i] = i;
        distArr[i] = INT_MAX;
    }

    // Update start node
    // Note: minHeapNode was created with INT_MAX, we need to update it or replace it?
    // In Main3.cpp logic:
    // minHeapNode* startnode = new minHeapNode(startNode, 0);
    // minheap->heap[startNode] = startnode;
    // minheap->decreaseDistOfNode(startNode, 0);
    
    // We can just use decreaseDistOfNode if the node is already in the heap (which it is)
    minheap->decreaseDistOfNode(startNode, 0);
    distArr[startNode] = 0;

    while (minheap->size > 0)
    {
        minHeapNode* min = minheap->removeMin();
        
        // If min distance is INT_MAX, remaining nodes are unreachable
        if (min->distance == INT_MAX) {
            // Unreachable nodes. For closeness centrality, this is problematic.
            // Usually we sum 1/d, or take the connected component.
            // If disconnected, closeness is 0.
            // Let's continue to drain the heap but we know they are unreachable.
            // distArr is already INT_MAX.
            delete min; // Cleanup
            continue;
        }

        distArr[min->num] = min->distance;

        for (int i = 0; i < numVert; i++)
        {
            // Check adjacency
            if (adjMatrix[min->num][i] == 1)
            {
                // i is a neighbor.
                // Check if i is in heap. 
                // In Main3.cpp: if (minheap->indexOfNodes[i] < minheap->size ...
                // But indexOfNodes stores index in heap. 
                // Wait, removeMin swaps the last element to 0 and decreases size.
                // So heap[0] to heap[size-1] are valid nodes.
                // indexOfNodes maps node_num -> heap_index.
                // If indexOfNodes[i] < size, it means it is still in the heap.
                
                int heapIdx = minheap->indexOfNodes[i];
                if (heapIdx < minheap->size) 
                {
                    if (min->distance + 1 < minheap->heap[heapIdx]->distance)
                    {
                        minheap->decreaseDistOfNode(i, min->distance + 1);
                        distArr[i] = min->distance + 1; // Update distArr tentatively or wait until popped?
                        // Main3 updates distArr only when popped (line 170).
                        // But usually Dijkstra updates distances during relaxation.
                        // Main3 checks distArr[min->num] != INT_MAX.
                        // Let's stick to standard Dijkstra or Main3's logic.
                        // Main3 logic:
                        // if (minheap->indexOfNodes[i] < minheap->size && distArr[min->num] != INT_MAX && adjMatrix[min->num][i] == 1)
                        //    if (min->distance + 1 < minheap->heap[tempInd]->distance)
                        //        decrease...
                        
                        // Correct logic: update heap value.
                    }
                }
            }
        }
        delete min; // Cleanup the popped node
    }

    long long sum = 0;
    for(int i = 0; i < numVert; i++) {
        if(distArr[i] != INT_MAX) {
            sum += distArr[i];
        } else {
            // Disconnected graph handling.
            // If a node is unreachable, the sum of distances is infinite => Closeness is 0.
            // We can return a very large number or handle it.
            // Let's assume connected for now or return -1 to indicate disconnected.
            // Or just ignore unreachable nodes?
            // "Closeness is the reciprocal of the sum of the length of the shortest paths between the node and all other nodes".
            // If disconnected, usually 0.
            delete[] distArr;
            delete minheap;
            return -1; // Indicator for disconnected
        }
    }

    delete[] distArr;
    delete minheap;
    return sum;
}

void GraphAnalyzer::performCentralityAnalysis()
{
    cout << "Task 4: Identifying Most Crucial Proteins (Closeness Centrality)" << endl;
    cout << "------------------------------------------------------------" << endl;

    double maxCentrality = -1.0;
    int crucialNodeIndex = -1;

    for (int i = 0; i < numVert; i++)
    {
        long long sumDist = getSumOfShortestPaths(i);
        
        if (sumDist <= 0) { // Disconnected or self only
             closenessCentrality[i] = 0.0;
        } else {
            // Formula: (N-1) / Sum(dist)
            // Or just 1/Sum(dist) normalized.
            // Using (N-1) / Sum is standard.
            if (numVert > 1)
                closenessCentrality[i] = (double)(numVert - 1) / sumDist;
            else
                closenessCentrality[i] = 0.0;
        }

        if (closenessCentrality[i] > maxCentrality) {
            maxCentrality = closenessCentrality[i];
            crucialNodeIndex = i;
        }
    }

    cout << "Most Crucial Protein (Node ID): " << crucialNodeIndex + 1 << endl;
    cout << "Closeness Centrality Score: " << fixed << setprecision(4) << maxCentrality << endl;
    
    // Optional: Print top 5? The user just asked to determine "the most crucial proteins".
    // I'll print the top one.
    cout << endl;
}
