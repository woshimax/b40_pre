#include <iostream>
#include <string>
#include <cmath>
#include <cstring>
#include <climits>
#include <stdio.h> 
#include <stdlib.h>
#include <fstream>
#include <sstream>

#include "Vertex.h"
 
using namespace std;

Vertex::Vertex()
{
    this->index = -1;
    this->degree = -1;
}

int Vertex::getIndex()
{
    return this->index;
}

int Vertex::getDegree()
{
    return this->degree;
}

void Vertex::setIndex(int index)
{
    this->index = index;
}

void Vertex::setDegree(int deg)
{
    this->degree = deg;
}