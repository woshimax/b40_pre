#ifndef VERTEX_H
#define VERTEX_H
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
 
class Vertex
{
    private:
       int index;
       int degree;

    public:
        Vertex();
        int getIndex();
        int getDegree();
        void setIndex(int);
        void setDegree(int);
};


#endif