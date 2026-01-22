#ifndef EDGE_H
#define EDGE_H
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

class node
{
    public:
    node* next;
    int data;

};

class linkedList
{
    public:
    node* head;
    node* tail;

    linkedList(){head = NULL; tail = NULL;}
    void insertTail(int data);
    void printList();
    int getLength();


};

class Edge
{
    private:
        int startVert;
        int endVert;
        int weight;

    public:
        Edge();
        Edge(int, int);
        int getWeight();
        void setWeight(int);
        int getStartVert();
        int getEndVert();
};


#endif