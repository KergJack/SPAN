// This class gives the outline for the graph and our main methods
// EECS 2510
// Author:    Jack Kerg, University of Toledo
// Date:      December 13, 2026

#pragma once

#include <string>

using namespace std;

struct Edge
{
    int from; // starting vertex
    int to; // ending vertex
    double weight; // edge weight
};

struct SetNode
{
    int vertex; // vertex number
    SetNode* next = NULL;
};

struct Set
{
    SetNode* head = NULL;
    Set* next = NULL;
};

class Heap
{
public:

    Heap(int maxSize);
    ~Heap();
    void insert(Edge item);
    Edge removeMin();
    bool isEmpty();

private:

    Edge* heapArray = NULL;
    int size = 0;
    int capacity = 0;
    void siftUp(int index);
    void siftDown(int index);
};

class SPAN
{
public:

    SPAN();
    ~SPAN();
    bool loadGraph(char* fileName);
    void kruskal();
    void prim();
    void clear();

private:

    int vertexCount = 0;
    string* nodeNames = NULL;
    double** adjacencyMatrix = NULL;
    Set* setList = NULL;
    void makeSets();
    Set* findSet(int vertex);
    void unionSets(int vertex1, int vertex2);
    void destroySets();
    void sortEdges(Edge mst[], int edgeCount);
    int countEdges();
};