// This program reads a graph from a file and finds minimum spanning trees using Kruskal's and Prim's
// algorithms to which it will return the height of each tree and its responding order
// EECS 2510
// Author:    Jack Kerg, University of Toledo
// Date:      December 13, 2026

#include <iostream>
#include <string>
#include "SPAN.h"

using namespace std;

int main()
{
    SPAN graph;
    string fileName;
    cout << "Enter graph file name: ";
    cin >> fileName;
    if (!graph.loadGraph((char*)fileName.c_str()))
    {
        return 0;
    }
    graph.kruskal();

    cout << "--------------------------------" << endl;

    graph.prim();
    return 0;
}