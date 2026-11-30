#pragma once
#include <string>

using namespace std;

// A district in the city (vertex)
struct Vertex {
    int id;
    string label;
    float x;
    float y;
};

// A street between two districts (edge)
struct Edge {
    int id;
    int from;
    int to;
    int weight;
    int capacity;
    bool directed;
};

// Neighbor node inside a plain linked list for each vertex
struct AdjNode {
    int to;
    int edgeId;
    int weight;
    AdjNode* next;
};

class Graph {
public:
    static const int MAX_VERTICES = 50;
    static const int MAX_EDGES = 200;

    Vertex vertices[MAX_VERTICES];
    int vertexCount;

    Edge edges[MAX_EDGES];
    int edgeCount;

    AdjNode* adjHead[MAX_VERTICES];

    Graph();
    ~Graph();

    void clear();
    bool addVertex(int id, const string& label, float x, float y);
    bool addEdge(int id, int from, int to, int weight = 1, int capacity = 0, bool directed = false);
    int degree(int v) const;
};