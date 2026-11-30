#include "GraphAlgorithms.h"

SimpleAlgoResult GraphAlgorithms::bfs(const Graph& g, int start)
{
    SimpleAlgoResult res;
    res.orderCount = 0;
    res.chosenEdgeCount = 0;
    res.cutVertexCount = 0;
    res.resultValue = 0;
    res.hasCycle = false;
    res.ok = true;
    res.message = "BFS complete";

    for (int i = 0; i < Graph::MAX_VERTICES; i++) {
        res.dist[i] = -1;
        res.parent[i] = -1;
        res.color[i] = -1;
    }

    if (start < 0 || start >= g.vertexCount) {
        res.ok = false;
        res.message = "Invalid start vertex";
        return res;
    }

    bool visited[Graph::MAX_VERTICES] = { false };
    int q[Graph::MAX_VERTICES];
    int front = 0, back = 0;

    visited[start] = true;
    res.dist[start] = 0;
    q[back++] = start;

    while (front < back) {
        int u = q[front++];
        res.order[res.orderCount++] = u;

        AdjNode* cur = g.adjHead[u];
        while (cur != nullptr) {
            int v = cur->to;
            if (!visited[v]) {
                visited[v] = true;
                res.dist[v] = res.dist[u] + 1;
                res.parent[v] = u;
                q[back++] = v;
            }
            cur = cur->next;
        }
    }

    res.resultValue = res.orderCount;
    return res;
}

static void dfsHelper(const Graph& g, int u, bool visited[], SimpleAlgoResult& res)
{
    visited[u] = true;
    res.order[res.orderCount++] = u;

    AdjNode* cur = g.adjHead[u];
    while (cur != nullptr) {
        int v = cur->to;
        if (!visited[v]) {
            res.parent[v] = u;
            dfsHelper(g, v, visited, res);
        }
        else if (v != res.parent[u]) {
            // Visited neighbor jo parent nahi hai iska matlab cycle hai
            res.hasCycle = true;
        }
        cur = cur->next;
    }
}

SimpleAlgoResult GraphAlgorithms::dfs(const Graph& g, int start)
{
    SimpleAlgoResult res;
    res.orderCount = 0;
    res.chosenEdgeCount = 0;
    res.cutVertexCount = 0;
    res.resultValue = 0;
    res.hasCycle = false;
    res.ok = true;
    res.message = "DFS complete";

    for (int i = 0; i < Graph::MAX_VERTICES; i++) {
        res.dist[i] = -1;
        res.parent[i] = -1;
        res.color[i] = -1;
    }

    if (start < 0 || start >= g.vertexCount) {
        res.ok = false;
        res.message = "Invalid start vertex";
        return res;
    }

    bool visited[Graph::MAX_VERTICES] = { false };
    dfsHelper(g, start, visited, res);
    res.resultValue = res.orderCount;
    return res;
}

SimpleAlgoResult GraphAlgorithms::dijkstra(const Graph& g, int start)
{
    SimpleAlgoResult res;
    res.orderCount = 0;
    res.chosenEdgeCount = 0;
    res.cutVertexCount = 0;
    res.resultValue = 0;
    res.hasCycle = false;
    res.ok = true;
    res.message = "Dijkstra complete";

    for (int i = 0; i < Graph::MAX_VERTICES; i++) {
        res.dist[i] = INF;
        res.parent[i] = -1;
        res.color[i] = -1;
    }

    // Negative edge weight ho to Dijkstra use nahi karna chahiye
    for (int i = 0; i < g.edgeCount; i++) {
        if (g.edges[i].weight < 0) {
            res.ok = false;
            res.message = "Negative weight not allowed in Dijkstra";
            return res;
        }
    }

    bool done[Graph::MAX_VERTICES] = { false };
    res.dist[start] = 0;

    for (int step = 0; step < g.vertexCount; step++) {
        int u = -1;
        int best = INF;
        for (int i = 0; i < g.vertexCount; i++) {
            if (!done[i] && res.dist[i] < best) {
                best = res.dist[i];
                u = i;
            }
        }
        if (u == -1) break;
        done[u] = true;
        res.order[res.orderCount++] = u;

        AdjNode* cur = g.adjHead[u];
        while (cur != nullptr) {
            int v = cur->to;
            if (!done[v] && res.dist[u] + cur->weight < res.dist[v]) {
                res.dist[v] = res.dist[u] + cur->weight;
                res.parent[v] = u;
            }
            cur = cur->next;
        }
    }

    return res;
}

SimpleAlgoResult GraphAlgorithms::bellmanFord(const Graph& g, int start)
{
    SimpleAlgoResult res;
    res.orderCount = 0;
    res.chosenEdgeCount = 0;
    res.cutVertexCount = 0;
    res.resultValue = 0;
    res.hasCycle = false;
    res.ok = true;
    res.message = "Bellman-Ford complete";

    for (int i = 0; i < Graph::MAX_VERTICES; i++) {
        res.dist[i] = INF;
        res.parent[i] = -1;
        res.color[i] = -1;
    }
    res.dist[start] = 0;

    // V - 1 baar sab edges relax karega
    for (int i = 1; i <= g.vertexCount - 1; i++) {
        for (int e = 0; e < g.edgeCount; e++) {
            int u = g.edges[e].from;
            int v = g.edges[e].to;
            int w = g.edges[e].weight;
            if (res.dist[u] != INF && res.dist[u] + w < res.dist[v]) {
                res.dist[v] = res.dist[u] + w;
                res.parent[v] = u;
            }
        }
    }

    // Ek extra pass source se reachable negative cycle check karne ke liye
    for (int e = 0; e < g.edgeCount; e++) {
        int u = g.edges[e].from;
        int v = g.edges[e].to;
        int w = g.edges[e].weight;
        if (res.dist[u] != INF && res.dist[u] + w < res.dist[v]) {
            res.hasCycle = true;
            res.message = "Negative cycle found";
            break;
        }
    }

    return res;
}

SimpleAlgoResult GraphAlgorithms::kruskal(const Graph& g)
{
    SimpleAlgoResult res;
    res.orderCount = 0;
    res.chosenEdgeCount = 0;
    res.cutVertexCount = 0;
    res.resultValue = 0;
    res.hasCycle = false;
    res.ok = true;
    res.message = "Kruskal MST complete";

    // Edges ko chote weight se bare weight tak sort karega
    int idx[Graph::MAX_EDGES];
    for (int i = 0; i < g.edgeCount; i++) idx[i] = i;

    for (int i = 0; i < g.edgeCount; i++) {
        for (int j = i + 1; j < g.edgeCount; j++) {
            if (g.edges[idx[j]].weight < g.edges[idx[i]].weight) {
                int temp = idx[i];
                idx[i] = idx[j];
                idx[j] = temp;
            }
        }
    }

    UnionFind uf(g.vertexCount);
    for (int i = 0; i < g.edgeCount; i++) {
        Edge e = g.edges[idx[i]];
        if (uf.unite(e.from, e.to)) {
            res.chosenEdges[res.chosenEdgeCount++] = e.id;
            res.resultValue += e.weight;
        }
    }

    return res;
}

SimpleAlgoResult GraphAlgorithms::prim(const Graph& g, int start)
{
    SimpleAlgoResult res;
    res.orderCount = 0;
    res.chosenEdgeCount = 0;
    res.cutVertexCount = 0;
    res.resultValue = 0;
    res.hasCycle = false;
    res.ok = true;
    res.message = "Prim MST complete";

    bool inTree[Graph::MAX_VERTICES] = { false };
    int bestCost[Graph::MAX_VERTICES];
    int bestEdge[Graph::MAX_VERTICES];

    for (int i = 0; i < Graph::MAX_VERTICES; i++) {
        bestCost[i] = INF;
        bestEdge[i] = -1;
        res.parent[i] = -1;
    }
    bestCost[start] = 0;

    for (int count = 0; count < g.vertexCount; count++) {
        int u = -1;
        int minW = INF;
        for (int v = 0; v < g.vertexCount; v++) {
            if (!inTree[v] && bestCost[v] < minW) {
                minW = bestCost[v];
                u = v;
            }
        }
        if (u == -1) break;

        inTree[u] = true;
        res.order[res.orderCount++] = u;
        if (bestEdge[u] != -1) {
            res.chosenEdges[res.chosenEdgeCount++] = bestEdge[u];
            res.resultValue += bestCost[u];
        }

        AdjNode* cur = g.adjHead[u];
        while (cur != nullptr) {
            int v = cur->to;
            if (!inTree[v] && cur->weight < bestCost[v]) {
                bestCost[v] = cur->weight;
                bestEdge[v] = cur->edgeId;
                res.parent[v] = u;
            }
            cur = cur->next;
        }
    }

    return res;
}

SimpleAlgoResult GraphAlgorithms::topoSort(const Graph& g)
{
    SimpleAlgoResult res;
    res.orderCount = 0;
    res.chosenEdgeCount = 0;
    res.cutVertexCount = 0;
    res.resultValue = 0;
    res.hasCycle = false;
    res.ok = true;
    res.message = "Topological sort complete";

    int inDeg[Graph::MAX_VERTICES] = { 0 };
    for (int i = 0; i < g.edgeCount; i++) {
        inDeg[g.edges[i].to]++;
    }

    int q[Graph::MAX_VERTICES];
    int front = 0, back = 0;
    for (int v = 0; v < g.vertexCount; v++) {
        if (inDeg[v] == 0) q[back++] = v;
    }

    while (front < back) {
        int u = q[front++];
        res.order[res.orderCount++] = u;

        AdjNode* cur = g.adjHead[u];
        while (cur != nullptr) {
            int v = cur->to;
            inDeg[v]--;
            if (inDeg[v] == 0) {
                q[back++] = v;
            }
            cur = cur->next;
        }
    }

    if (res.orderCount < g.vertexCount) {
        res.hasCycle = true;
        res.ok = false;
        res.message = "Cycle exists; no topological order";
    }
    return res;
}

SimpleAlgoResult GraphAlgorithms::isBipartite(const Graph& g)
{
    SimpleAlgoResult res;
    res.orderCount = 0;
    res.chosenEdgeCount = 0;
    res.cutVertexCount = 0;
    res.resultValue = 1;
    res.hasCycle = false;
    res.ok = true;
    res.message = "Graph is bipartite";

    for (int i = 0; i < Graph::MAX_VERTICES; i++) res.color[i] = -1;

    for (int start = 0; start < g.vertexCount; start++) {
        if (res.color[start] != -1) continue;

        int q[Graph::MAX_VERTICES];
        int front = 0, back = 0;
        res.color[start] = 0;
        q[back++] = start;

        while (front < back) {
            int u = q[front++];
            AdjNode* cur = g.adjHead[u];
            while (cur != nullptr) {
                int v = cur->to;
                if (res.color[v] == -1) {
                    res.color[v] = 1 - res.color[u];
                    q[back++] = v;
                }
                else if (res.color[v] == res.color[u]) {
                    res.ok = false;
                    res.hasCycle = true;
                    res.resultValue = 0;
                    res.message = "Not bipartite (conflict found)";
                    return res;
                }
                cur = cur->next;
            }
        }
    }

    return res;
}

static void tarjanSimple(const Graph& g, int u, int& timeCounter, int disc[], int low[],
    int parent[], bool visited[], bool art[], SimpleAlgoResult& res)
{
    visited[u] = true;
    timeCounter++;
    disc[u] = low[u] = timeCounter;
    int children = 0;

    AdjNode* cur = g.adjHead[u];
    while (cur != nullptr) {
        int v = cur->to;
        if (!visited[v]) {
            children++;
            parent[v] = u;
            tarjanSimple(g, v, timeCounter, disc, low, parent, visited, art, res);

            if (low[v] < low[u]) low[u] = low[v];

            if (parent[u] == -1 && children > 1) art[u] = true;
            if (parent[u] != -1 && low[v] >= disc[u]) art[u] = true;

            if (low[v] > disc[u]) {
                res.chosenEdges[res.chosenEdgeCount++] = cur->edgeId;
            }
        }
        else if (v != parent[u]) {
            if (disc[v] < low[u]) low[u] = disc[v];
        }
        cur = cur->next;
    }
}

SimpleAlgoResult GraphAlgorithms::bridgesAndArticulation(const Graph& g)
{
    SimpleAlgoResult res;
    res.orderCount = 0;
    res.chosenEdgeCount = 0;
    res.cutVertexCount = 0;
    res.resultValue = 0;
    res.hasCycle = false;
    res.ok = true;
    res.message = "Bridges & articulation points found";

    int disc[Graph::MAX_VERTICES] = { 0 };
    int low[Graph::MAX_VERTICES] = { 0 };
    int parent[Graph::MAX_VERTICES];
    bool visited[Graph::MAX_VERTICES] = { false };
    bool art[Graph::MAX_VERTICES] = { false };
    int timeCounter = 0;

    for (int i = 0; i < Graph::MAX_VERTICES; i++) parent[i] = -1;

    for (int i = 0; i < g.vertexCount; i++) {
        if (!visited[i]) {
            tarjanSimple(g, i, timeCounter, disc, low, parent, visited, art, res);
        }
    }

    for (int i = 0; i < g.vertexCount; i++) {
        if (art[i]) {
            res.cutVertices[res.cutVertexCount++] = i;
        }
    }

    return res;
}

SimpleAlgoResult GraphAlgorithms::edmondsKarp(const Graph& g, int source, int sink)
{
    SimpleAlgoResult res;
    res.orderCount = 0;
    res.chosenEdgeCount = 0;
    res.cutVertexCount = 0;
    res.resultValue = 0;
    res.hasCycle = false;
    res.ok = true;
    res.message = "Max flow complete";

    int cap[Graph::MAX_VERTICES][Graph::MAX_VERTICES] = { { 0 } };
    for (int i = 0; i < g.edgeCount; i++) {
        cap[g.edges[i].from][g.edges[i].to] += g.edges[i].capacity;
        if (!g.edges[i].directed) {
            cap[g.edges[i].to][g.edges[i].from] += g.edges[i].capacity;
        }
    }

    int totalFlow = 0;
    while (true) {
        int par[Graph::MAX_VERTICES];
        for (int i = 0; i < g.vertexCount; i++) par[i] = -1;
        par[source] = -2;

        int q[Graph::MAX_VERTICES];
        int front = 0, back = 0;
        q[back++] = source;

        while (front < back && par[sink] == -1) {
            int u = q[front++];
            for (int v = 0; v < g.vertexCount; v++) {
                if (par[v] == -1 && cap[u][v] > 0) {
                    par[v] = u;
                    q[back++] = v;
                }
            }
        }

        if (par[sink] == -1) break;

        int flow = INF;
        int cur = sink;
        while (cur != source) {
            int prev = par[cur];
            if (cap[prev][cur] < flow) flow = cap[prev][cur];
            cur = prev;
        }

        cur = sink;
        while (cur != source) {
            int prev = par[cur];
            cap[prev][cur] -= flow;
            cap[cur][prev] += flow;
            cur = prev;
        }

        totalFlow += flow;
    }

    res.resultValue = totalFlow;
    return res;
}