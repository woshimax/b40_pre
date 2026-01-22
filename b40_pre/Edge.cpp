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
  
void linkedList::insertTail(int data)
{
    node* newnode = new node();
    newnode->data = data;

    if (tail == NULL)
    {
        
        head = newnode;
        tail = newnode;
    }
    else
    {
        newnode->next = tail->next;
        tail->next = newnode;
        tail = newnode;
    }
    
}

void linkedList::printList()
{
    //string list;
    node* temp = head;

    while (temp != NULL)
    {
        //cout<<"num";
        cout << temp->data << " ";
        temp = temp->next;
    }

    //return list;

}

int linkedList::getLength()
{
    int len = 0;
    node* temp = head;

    while (temp != NULL)
    {
        temp = temp->next;
        len++;
    }

    return len;

}

Edge::Edge()
{
    this->startVert = -1;
    this->endVert = -1;
    this->weight = -1;
}

Edge::Edge(int start, int end)
{
    this->startVert = start;
    this->endVert = end;
    this->weight = 1;
}

int Edge::getWeight()
{
    return this->weight;
}

void Edge::setWeight(int newWeight)
{
    this->weight = newWeight;
}

int Edge::getEndVert()
{
    return endVert;
}

int Edge::getStartVert()
{
    return startVert;
}
