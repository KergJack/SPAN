// This class fully writes the code for the methods and how they work
// EECS 2510
// Author:    Jack Kerg, University of Toledo
// Date:      December 13, 2026

#include "SPAN.h"
#include <fstream>
#include <iostream>

using namespace std;

SPAN::SPAN() //constructor
{
    vertexCount = 0;
    nodeNames = NULL;
    adjacencyMatrix = NULL;
    setList = NULL;
}

SPAN::~SPAN() //destructor
{
    clear();
    destroySets();
}

Heap::Heap(int maxSize) //creates a heap
{
    capacity = maxSize;
    size = 0;
    heapArray = new Edge[capacity];
}

Heap::~Heap() //delete heap
{
    delete[] heapArray;
}

bool Heap::isEmpty() //see if heap is empty
{
    return size == 0;
}

void Heap::siftUp(int index) //moves up
{
    while (index > 0)
    {
        int parent = (index - 1) / 2;
        if (heapArray[parent].weight <= heapArray[index].weight)
            break;

        Edge temp = heapArray[parent];
        heapArray[parent] = heapArray[index];
        heapArray[index] = temp;
        index = parent;
    }
}

void Heap::insert(Edge item) //add edge
{
    heapArray[size] = item;
    siftUp(size);
    size++;
}

void Heap::siftDown(int index) //move down
{
    while (true)
    {
        int left = index * 2 + 1;
        int right = index * 2 + 2;
        int smallest = index;
        if (left < size && heapArray[left].weight < heapArray[smallest].weight)
        {
            smallest = left;
        }

        if (right < size && heapArray[right].weight < heapArray[smallest].weight)
        {
            smallest = right;
        }

        if (smallest == index)
            break;

        Edge temp = heapArray[index];
        heapArray[index] = heapArray[smallest];
        heapArray[smallest] = temp;
        index = smallest;
    }
}

Edge Heap::removeMin() //remoeves smallest edge
{
    Edge smallest = heapArray[0];
    size--;
    heapArray[0] = heapArray[size];
    siftDown(0);
    return smallest;
}

bool SPAN::loadGraph(char* fileName) //reads graph
{
    ifstream inFile(fileName);
    if (!inFile)
    {
        cout << "Unable to open file." << endl;

        return false;
    }

    inFile >> vertexCount;
    nodeNames = new string[vertexCount];
    for (int i = 0; i < vertexCount; i++)
    {
        inFile >> nodeNames[i];
    }

    adjacencyMatrix = new double* [vertexCount];

    for (int i = 0; i < vertexCount; i++)
    {
        adjacencyMatrix[i] = new double[vertexCount];
    }

    for (int i = 0; i < vertexCount; i++)
    {
        for (int j = 0; j < vertexCount; j++)
        {
            inFile >> adjacencyMatrix[i][j];
        }
    }

    inFile.close();
    return true;
}

void SPAN::clear() //clears
{
    if (adjacencyMatrix != NULL)
    {
        for (int i = 0; i < vertexCount; i++)
        {
            delete[] adjacencyMatrix[i];
        }

        delete[] adjacencyMatrix;
        adjacencyMatrix = NULL;
    }

    if (nodeNames != NULL)
    {
        delete[] nodeNames;
        nodeNames = NULL;
    }

    vertexCount = 0;
}

void SPAN::makeSets() //creates the sets
{
    destroySets();
    for (int i = 0; i < vertexCount; i++)
    {
        SetNode* newNode = new SetNode;
        newNode->vertex = i;
        Set* newSet = new Set;
        newSet->head = newNode;
        newSet->next = setList;
        setList = newSet;
    }
}

void SPAN::destroySets() //deletes the sets
{
    while (setList != NULL)
    {
        Set* tempSet = setList;
        setList = setList->next;
        SetNode* p = tempSet->head;
        while (p != NULL)
        {
            SetNode* tempNode = p;
            p = p->next;
            delete tempNode;
        }

        delete tempSet;
    }
}

int SPAN::countEdges() //counts the number of graph edges
{
    int total = 0;
    for (int i = 0; i < vertexCount; i++)
    {
        for (int j = i + 1; j < vertexCount; j++)
        {
            if (adjacencyMatrix[i][j] > 0)
            {
                total++;
            }
        }
    }

    return total;
}
Set* SPAN::findSet(int vertex) //finds the set containing a vertex
{
    Set* currentSet = setList;
    while (currentSet != NULL)
    {
        SetNode* p = currentSet->head;
        while (p != NULL)
        {
            if (p->vertex == vertex)
            {
                return currentSet;
            }

            p = p->next;
        }

        currentSet = currentSet->next;
    }

    return NULL;
}

void SPAN::unionSets(int vertex1, int vertex2) //merges sets
{
    Set* set1 = findSet(vertex1);
    Set* set2 = findSet(vertex2);
    if (set1 == NULL || set2 == NULL || set1 == set2)
    {
        return;
    }
    SetNode* p = set1->head;
    while (p->next != NULL)
    {
        p = p->next;
    }
    p->next = set2->head;
    if (setList == set2)
    {
        setList = set2->next;
    }
    else
    {
        Set* previous = setList;

        while (previous != NULL && previous->next != set2)
        {
            previous = previous->next;
        }

        if (previous != NULL)
        {
            previous->next = set2->next;
        }
    }
    delete set2;
}

void SPAN::sortEdges(Edge mst[], int edgeCount) //sorts the edges alphabetically
{
    for (int i = 0; i < edgeCount - 1; i++)
    {
        for (int j = i + 1; j < edgeCount; j++)
        {
            string firstA = nodeNames[mst[i].from];
            string secondA = nodeNames[mst[i].to];
            string firstB = nodeNames[mst[j].from];
            string secondB = nodeNames[mst[j].to];

            if (firstA > secondA)
            {
                string temp = firstA;
                firstA = secondA;
                secondA = temp;
            }

            if (firstB > secondB)
            {
                string temp = firstB;
                firstB = secondB;
                secondB = temp;
            }

            if ((firstB < firstA) ||
                (firstB == firstA && secondB < secondA))
            {
                Edge temp = mst[i];
                mst[i] = mst[j];
                mst[j] = temp;
            }
        }
    }
}

void SPAN::kruskal() //uses krusskals algorithm
{
    cout << "Kruskal" << endl;

    makeSets();
    int totalEdges = countEdges();
    Heap edgeHeap(totalEdges + 10);

    for (int i = 0; i < vertexCount; i++)
    {
        for (int j = i + 1; j < vertexCount; j++)
        {
            if (adjacencyMatrix[i][j] > 0)
            {
                Edge e;
                e.from = i;
                e.to = j;
                e.weight = adjacencyMatrix[i][j];
                edgeHeap.insert(e);
            }
        }
    }

    Edge* mst = new Edge[vertexCount - 1];
    int mstCount = 0;
    double totalWeight = 0;
    while (!edgeHeap.isEmpty() && mstCount < vertexCount - 1)
    {
        Edge current = edgeHeap.removeMin();

        if (findSet(current.from) != findSet(current.to))
        {
            mst[mstCount] = current;
            mstCount++;
            totalWeight += current.weight;
            unionSets(current.from, current.to);
        }
    }

    sortEdges(mst, mstCount);
    cout << totalWeight << endl;
    for (int i = 0; i < mstCount; i++)
    {
        string first = nodeNames[mst[i].from];
        string second = nodeNames[mst[i].to];

        if (first > second)
        {
            string temp = first;
            first = second;
            second = temp;
        }

        cout << first
            << "-"
            << second
            << ": "
            << mst[i].weight
            << endl;
    }

    delete[] mst;
    destroySets();
}

void SPAN::prim() //uses prims algorithm
{
    cout << "Prim" << endl;
    bool* visited = new bool[vertexCount];
    for (int i = 0; i < vertexCount; i++)
    {
        visited[i] = false;
    }

    visited[0] = true;
    int totalEdges = countEdges();
    Heap edgeHeap(totalEdges + 10);

    for (int i = 0; i < vertexCount; i++)
    {
        if (adjacencyMatrix[0][i] > 0)
        {
            Edge e;
            e.from = 0;
            e.to = i;
            e.weight = adjacencyMatrix[0][i];
            edgeHeap.insert(e);
        }
    }

    Edge* mst = new Edge[vertexCount - 1];
    int mstCount = 0;
    double totalWeight = 0;
    while (!edgeHeap.isEmpty() && mstCount < vertexCount - 1)
    {
        Edge current = edgeHeap.removeMin();

        if (visited[current.to])
        {
            continue;
        }

        visited[current.to] = true;
        mst[mstCount] = current;
        mstCount++;
        totalWeight += current.weight;
        int newVertex = current.to;

        for (int i = 0; i < vertexCount; i++)
        {
            if (!visited[i] && adjacencyMatrix[newVertex][i] > 0)
            {
                Edge e;
                e.from = newVertex;
                e.to = i;
                e.weight = adjacencyMatrix[newVertex][i];
                edgeHeap.insert(e);
            }
        }
    }

    sortEdges(mst, mstCount);
    cout << totalWeight << endl;

    for (int i = 0; i < mstCount; i++)
    {
        string first = nodeNames[mst[i].from];
        string second = nodeNames[mst[i].to];

        if (first > second)
        {
            string temp = first;
            first = second;
            second = temp;
        }

        cout << first
            << "-"
            << second
            << ": "
            << mst[i].weight
            << endl;
    }

    delete[] mst;

    delete[] visited;
}