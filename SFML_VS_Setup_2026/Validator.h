#pragma once
#include <string>
#include "Graph.h"
#include "GraphAlgorithms.h"

using namespace std;

// Har validation check ka simple result
struct ValidationCheck {
    bool passed;        // true agar check pass hua
    string reason;      // short explanation
};

class Validator {
public:
    // Helper: do vertices ke darmiyan street ka weight dhoonday ga
    static int getEdgeWeight(const Graph& g, int from, int to)
    {
        for (int i = 0; i < g.edgeCount; i++) {
            if (g.edges[i].from == from && g.edges[i].to == to) {
                return g.edges[i].weight;
            }
            if (!g.edges[i].directed && g.edges[i].from == to && g.edges[i].to == from) {
                return g.edges[i].weight;
            }
        }
        return -1;
    }

    // Shortest path aur total cost check karega (start se target tak)
    static ValidationCheck checkShortestPath(const Graph& g, const SimpleAlgoResult& res,
        int start, int target, int expectedCost)
    {
        ValidationCheck out;
        out.passed = false;

        if (!res.ok) {
            out.reason = "Algorithm reported failure";
            return out;
        }
        if (start < 0 || start >= g.vertexCount || target < 0 || target >= g.vertexCount) {
            out.reason = "Invalid start or target vertex";
            return out;
        }
        if (res.dist[target] != expectedCost) {
            out.reason = "Target distance does not match expected cost";
            return out;
        }

        // Parent links follow karke start tak pohnchne aur cost sum check karega
        int sum = 0;
        int cur = target;
        int steps = 0;
        while (cur != start) {
            int p = res.parent[cur];
            if (p == -1 || steps > g.vertexCount) {
                out.reason = "Invalid or broken parent path";
                return out;
            }
            int w = getEdgeWeight(g, p, cur);
            if (w == -1) {
                out.reason = "Edge missing along parent path";
                return out;
            }
            sum += w;
            cur = p;
            steps++;
        }

        if (sum != res.dist[target]) {
            out.reason = "Path cost sum differs from reported distance";
            return out;
        }

        out.passed = true;
        out.reason = "Shortest path and cost valid";
        return out;
    }

    // MST check karega (connected graph ke liye V - 1 edges aur expected weight)
    static ValidationCheck checkMST(const Graph& g, const SimpleAlgoResult& res, int expectedWeight)
    {
        ValidationCheck out;
        out.passed = false;

        if (!res.ok) {
            out.reason = "MST algorithm failed";
            return out;
        }
        if (g.vertexCount > 0 && res.chosenEdgeCount != g.vertexCount - 1) {
            out.reason = "MST must have V - 1 edges";
            return out;
        }
        if (res.resultValue != expectedWeight) {
            out.reason = "MST total weight mismatch";
            return out;
        }

        out.passed = true;
        out.reason = "MST edges and total weight valid";
        return out;
    }

    // Topological order check karega: har edge (u -> v) mein u, v se pehle aana chahiye
    static ValidationCheck checkTopoOrder(const Graph& g, const SimpleAlgoResult& res)
    {
        ValidationCheck out;
        out.passed = false;

        if (!res.ok || res.hasCycle) {
            out.reason = "Directed cycle present or topo sort failed";
            return out;
        }
        if (res.orderCount != g.vertexCount) {
            out.reason = "Order does not include all vertices";
            return out;
        }

        int pos[Graph::MAX_VERTICES];
        for (int i = 0; i < Graph::MAX_VERTICES; i++) pos[i] = -1;
        for (int i = 0; i < res.orderCount; i++) {
            pos[res.order[i]] = i;
        }

        for (int i = 0; i < g.edgeCount; i++) {
            int u = g.edges[i].from;
            int v = g.edges[i].to;
            if (pos[u] == -1 || pos[v] == -1 || pos[u] >= pos[v]) {
                out.reason = "Topological order violates directed edge u -> v";
                return out;
            }
        }

        out.passed = true;
        out.reason = "Topological order valid";
        return out;
    }

    // Bipartite two-coloring check karega: koi edge same color ke 2 nodes ko na jore
    static ValidationCheck checkBipartiteColoring(const Graph& g, const SimpleAlgoResult& res)
    {
        ValidationCheck out;
        out.passed = false;

        if (!res.ok) {
            out.reason = "Graph is not bipartite";
            return out;
        }

        for (int i = 0; i < g.edgeCount; i++) {
            int u = g.edges[i].from;
            int v = g.edges[i].to;
            if (res.color[u] == -1 || res.color[v] == -1) {
                out.reason = "Uncolored vertex found";
                return out;
            }
            if (res.color[u] == res.color[v]) {
                out.reason = "Same color on connected vertices";
                return out;
            }
        }

        out.passed = true;
        out.reason = "Bipartite coloring valid";
        return out;
    }

    // Max flow value check karega
    static ValidationCheck checkMaxFlow(const SimpleAlgoResult& res, int expectedFlow)
    {
        ValidationCheck out;
        out.passed = false;

        if (!res.ok || res.resultValue < 0) {
            out.reason = "Invalid max flow output";
            return out;
        }
        if (res.resultValue != expectedFlow) {
            out.reason = "Max flow does not match expected value";
            return out;
        }

        out.passed = true;
        out.reason = "Max flow valid";
        return out;
    }
};