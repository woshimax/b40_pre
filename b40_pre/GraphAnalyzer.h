#ifndef GRAPHANALYZER_H
#define GRAPHANALYZER_H

#include "MinHeap.h"
#include <iostream>
#include <climits>
#include <iomanip>

using namespace std;

class GraphAnalyzer
{
    public:
        GraphAnalyzer(int** matrix, int v);
        void performCentralityAnalysis();

    private:
        int** adjMatrix;
        int numVert;
        double* closenessCentrality;
        
        // Helper function to run Dijkstra and return sum of distances
        long long getSumOfShortestPaths(int startNode);
};

#endif
