#include "Graph.h"

Graph::Graph() {
    vertexCount = 0;
    edgeCount = 0;
    for (int i = 0; i < MAX_VERTICES; i++) {
        adjHead[i] = nullptr;
    }
}

Graph::~Graph() {
    clear();
}

void Graph::clear() {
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

bool Graph::addVertex(int id, const string& label, float x, float y) {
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

bool Graph::addEdge(int id, int from, int to, int weight, int capacity, bool directed) {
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

    // Add forward direction (from -> to)
    AdjNode* forwardNode = new AdjNode();
    forwardNode->to = to;
    forwardNode->edgeId = id;
    forwardNode->weight = weight;
    forwardNode->next = adjHead[from];
    adjHead[from] = forwardNode;

    // If two-way street, add reverse direction (to -> from)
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

int Graph::degree(int v) const {
    if (v < 0 || v >= MAX_VERTICES) return 0;

    int count = 0;
    AdjNode* cur = adjHead[v];
    while (cur != nullptr) {
        count++;
        cur = cur->next;
    }
    return count;
}