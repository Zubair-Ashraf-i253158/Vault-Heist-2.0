#include "Graph.h"

Graph::Graph()
{
    vertexCount = 0;
    edgeCount = 0;
    for (int i = 0; i < MAX_VERTICES; i++) {
        adjHead[i] = nullptr;
    }
}

Graph::~Graph()
{
    clear();
}

void Graph::clear()//Graph ki edges delete karta hai aur counts zero karta hai
{
    for (int i = 0; i < MAX_VERTICES; i++) {
        AdjNode* cur = adjHead[i];
        while (cur != nullptr) {
            AdjNode* temp = cur->next;
            delete cur;
            cur = temp;
        }
        adjHead[i] = nullptr;
    }
    vertexCount = 0;
    edgeCount = 0;
}

bool Graph::addVertex(int id, const string& label, float x, float y)//naaaya vertex add karta hai aur uski info save karta hai
{
    if (id < 0 || id >= MAX_VERTICES || vertexCount >= MAX_VERTICES) {
        return false;
    }

    vertices[vertexCount].id = id;
    vertices[vertexCount].label = label;
    vertices[vertexCount].x = x;
    vertices[vertexCount].y = y;
    vertexCount++;
    return true;
}

bool Graph::addEdge(int id, int from, int to, int weight, int capacity, bool directed)//Do vertices ko edge se connect karta hai aur directed ya undirected connection banata hai
{
    if (from < 0 || from >= MAX_VERTICES || to < 0 || to >= MAX_VERTICES) {
        return false;
    }
    if (edgeCount >= MAX_EDGES) {
        return false;
    }

    edges[edgeCount].id = id;
    edges[edgeCount].from = from;
    edges[edgeCount].to = to;
    edges[edgeCount].weight = weight;
    edges[edgeCount].capacity = capacity;
    edges[edgeCount].directed = directed;
    edgeCount++;

    AdjNode* forwardNode = new AdjNode();
    forwardNode->to = to;
    forwardNode->edgeId = id;
    forwardNode->weight = weight;
    forwardNode->next = adjHead[from];
    adjHead[from] = forwardNode;

    if (!directed) {
        AdjNode* backNode = new AdjNode();
        backNode->to = from;
        backNode->edgeId = id;
        backNode->weight = weight;
        backNode->next = adjHead[to];
        adjHead[to] = backNode;
    }

    return true;
}

int Graph::degree(int v) const//Vertex se connected edges count karta hai
{
    if (v < 0 || v >= MAX_VERTICES) return 0;

    int count = 0;
    AdjNode* cur = adjHead[v];
    while (cur != nullptr) {
        count++;
        cur = cur->next;
    }
    return count;
}