#pragma once
#include <string>
#include "Graph.h"
#include "UnionFind.h"

using namespace std;

// Simple result box jo har algorithm se wapas aayega
struct SimpleAlgoResult {
    int order[Graph::MAX_VERTICES];     // visited order ya topological order
    int orderCount;

    int chosenEdges[Graph::MAX_EDGES];  // MST edges ya bridges ki IDs
    int chosenEdgeCount;

    int cutVertices[Graph::MAX_VERTICES]; // articulation points
    int cutVertexCount;

    int dist[Graph::MAX_VERTICES];      // shortest distances
    int parent[Graph::MAX_VERTICES];    // path ke liye parent node
    int color[Graph::MAX_VERTICES];     // bipartite ke liye 0 ya 1

    int resultValue;    // shortest cost, MST weight, ya max flow
    bool hasCycle;      // cycle ya negative cycle mili ya nahi
    bool ok;            // algorithm validly chala ya nahi
    string message;     // short status text
};

class GraphAlgorithms {
public:
    static const int INF = 1000000000;

    static SimpleAlgoResult bfs(const Graph& g, int start);
    static SimpleAlgoResult dfs(const Graph& g, int start);
    static SimpleAlgoResult dijkstra(const Graph& g, int start);
    static SimpleAlgoResult bellmanFord(const Graph& g, int start);
    static SimpleAlgoResult kruskal(const Graph& g);
    static SimpleAlgoResult prim(const Graph& g, int start);
    static SimpleAlgoResult topoSort(const Graph& g);
    static SimpleAlgoResult isBipartite(const Graph& g);
    static SimpleAlgoResult bridgesAndArticulation(const Graph& g);
    static SimpleAlgoResult edmondsKarp(const Graph& g, int source, int sink);
};