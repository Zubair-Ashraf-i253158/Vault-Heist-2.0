/* 
#include <iostream>
#include <string>
#include "Graph.h"
#include "UnionFind.h"
#include "GraphAlgorithms.h"
#include "Validator.h"
#include "ScoreManager.h"

using namespace std;

static void reportTest(const string& id, const string& name, bool cond, int& passed, int& failed)
{
    if (cond) {
        cout << "[PASS] " << id << " - " << name << endl;
        passed++;
    }
    else {
        cout << "[FAIL] " << id << " - " << name << endl;
        failed++;
    }
}

int main()
{
    int passed = 0;
    int failed = 0;

    cout << "========================================================" << endl;
    cout << "  VAULT HEIST 2.0 - GRAPH ALGORITHMS UNIT TEST SUITE" << endl;
    cout << "========================================================" << endl;

    cout << "\n--- Act 1: BFS, DFS, Components & Cycle Detection ---" << endl;
    {
        Graph g;
        for (int i = 0; i < 4; i++) g.addVertex(i, "V" + to_string(i), 0, 0);
        g.addEdge(0, 0, 1, 1, 0, false);
        g.addEdge(1, 0, 2, 1, 0, false);
        g.addEdge(2, 1, 3, 1, 0, false);
        g.addEdge(3, 2, 3, 1, 0, false);
        SimpleAlgoResult r = GraphAlgorithms::bfs(g, 0);
        reportTest("T01", "BFS Connected Graph (V=4)", r.ok && r.orderCount == 4 && r.dist[3] == 2, passed, failed);
    }
    {
        Graph g;
        for (int i = 0; i < 5; i++) g.addVertex(i, "V" + to_string(i), 0, 0);
        g.addEdge(0, 0, 1, 1, 0, false);
        g.addEdge(1, 1, 2, 1, 0, false);
        g.addEdge(2, 3, 4, 1, 0, false);
        SimpleAlgoResult r = GraphAlgorithms::bfs(g, 0);
        reportTest("T02", "BFS Disconnected Graph (Unreachable=-1)", r.ok && r.orderCount == 3 && r.dist[3] == -1 && r.dist[4] == -1, passed, failed);
    }
    {
        Graph g;
        g.addVertex(0, "V0", 0, 0);
        SimpleAlgoResult rb = GraphAlgorithms::bfs(g, 0);
        SimpleAlgoResult rd = GraphAlgorithms::dfs(g, 0);
        reportTest("T03", "BFS & DFS Single Vertex (V=1)", rb.ok && rb.orderCount == 1 && rd.ok && rd.orderCount == 1 && !rd.hasCycle, passed, failed);
    }
    {
        Graph g;
        for (int i = 0; i < 4; i++) g.addVertex(i, "V" + to_string(i), 0, 0);
        g.addEdge(0, 0, 1, 1, 0, false);
        g.addEdge(1, 1, 2, 1, 0, false);
        g.addEdge(2, 1, 3, 1, 0, false);
        SimpleAlgoResult r = GraphAlgorithms::dfs(g, 0);
        reportTest("T04", "DFS Tree (No Cycle)", r.ok && r.orderCount == 4 && !r.hasCycle, passed, failed);
    }
    {
        Graph g;
        for (int i = 0; i < 5; i++) g.addVertex(i, "V" + to_string(i), 0, 0);
        g.addEdge(0, 0, 1, 1, 0, false);
        g.addEdge(1, 1, 2, 1, 0, false);
        g.addEdge(2, 2, 0, 1, 0, false);
        g.addEdge(3, 1, 3, 1, 0, false);
        g.addEdge(4, 3, 4, 1, 0, false);
        SimpleAlgoResult r = GraphAlgorithms::dfs(g, 0);
        reportTest("T05", "DFS Undirected Cycle Detection", r.ok && r.orderCount == 5 && r.hasCycle, passed, failed);
    }
    {
        Graph g;
        for (int i = 0; i < 7; i++) g.addVertex(i, "V" + to_string(i), 0, 0);
        g.addEdge(0, 0, 1, 1, 0, false);
        g.addEdge(1, 1, 2, 1, 0, false);
        g.addEdge(2, 2, 0, 1, 0, false);
        g.addEdge(3, 1, 3, 1, 0, false);
        g.addEdge(4, 3, 4, 1, 0, false);
        g.addEdge(5, 5, 6, 1, 0, false);
        SimpleAlgoResult c1 = GraphAlgorithms::dfs(g, 0);
        SimpleAlgoResult c2 = GraphAlgorithms::bfs(g, 5);
        reportTest("T06", "Multiple Connected Components + Cycle (Level 1.2)", c1.orderCount == 5 && c1.hasCycle && c2.orderCount == 2, passed, failed);
    }

    cout << "\n--- Act 2: Dijkstra & Bellman-Ford ---" << endl;
    {
        Graph g;
        for (int i = 0; i < 4; i++) g.addVertex(i, "V" + to_string(i), 0, 0);
        g.addEdge(0, 0, 1, 2, 0, true);
        g.addEdge(1, 1, 3, 3, 0, true);
        g.addEdge(2, 0, 2, 8, 0, true);
        g.addEdge(3, 2, 3, 1, 0, true);
        SimpleAlgoResult r = GraphAlgorithms::dijkstra(g, 0);
        reportTest("T07", "Dijkstra Multiple Paths (Level 2.1, Cost=5)", r.ok && r.dist[3] == 5 && r.parent[3] == 1 && r.parent[1] == 0, passed, failed);
        ValidationCheck vc = Validator::checkShortestPath(g, r, 0, 3, 5);
        reportTest("V01", "Validator::checkShortestPath (Level 2.1)", vc.passed, passed, failed);
    }
    {
        Graph g;
        for (int i = 0; i < 4; i++) g.addVertex(i, "V" + to_string(i), 0, 0);
        g.addEdge(0, 0, 1, 0, 0, true);
        g.addEdge(1, 1, 2, 3, 0, true);
        SimpleAlgoResult r = GraphAlgorithms::dijkstra(g, 0);
        reportTest("T08", "Dijkstra Zero-Weight & Unreachable Vertex", r.ok && r.dist[1] == 0 && r.dist[2] == 3 && r.dist[3] == GraphAlgorithms::INF, passed, failed);
    }
    {
        Graph g;
        for (int i = 0; i < 3; i++) g.addVertex(i, "V" + to_string(i), 0, 0);
        g.addEdge(0, 0, 1, 4, 0, true);
        g.addEdge(1, 1, 2, -2, 0, true);
        SimpleAlgoResult r = GraphAlgorithms::dijkstra(g, 0);
        reportTest("T09", "Dijkstra Rejects Negative Weights", !r.ok, passed, failed);
    }
    {
        Graph g;
        for (int i = 0; i < 4; i++) g.addVertex(i, "V" + to_string(i), 0, 0);
        g.addEdge(0, 0, 1, 4, 0, true);
        g.addEdge(1, 1, 2, -2, 0, true);
        g.addEdge(2, 2, 3, 0, 0, true);
        g.addEdge(3, 0, 2, 6, 0, true);
        SimpleAlgoResult r = GraphAlgorithms::bellmanFord(g, 0);
        reportTest("T10", "Bellman-Ford Negative Edge, No Cycle (Level 2.2)", r.ok && !r.hasCycle && r.dist[3] == 2, passed, failed);
    }
    {
        Graph g;
        for (int i = 0; i < 3; i++) g.addVertex(i, "V" + to_string(i), 0, 0);
        g.addEdge(0, 0, 1, 1, 0, true);
        g.addEdge(1, 1, 2, -3, 0, true);
        g.addEdge(2, 2, 1, 1, 0, true);
        SimpleAlgoResult r = GraphAlgorithms::bellmanFord(g, 0);
        reportTest("T11", "Bellman-Ford Source-Reachable Negative Cycle", r.hasCycle, passed, failed);
    }
    {
        Graph g;
        for (int i = 0; i < 4; i++) g.addVertex(i, "V" + to_string(i), 0, 0);
        g.addEdge(0, 0, 1, 2, 0, true);
        g.addEdge(1, 2, 3, -2, 0, true);
        g.addEdge(2, 3, 2, -2, 0, true);
        SimpleAlgoResult r = GraphAlgorithms::bellmanFord(g, 0);
        reportTest("T12", "Bellman-Ford Unreachable Negative Cycle Ignored", !r.hasCycle && r.dist[1] == 2 && r.dist[2] == GraphAlgorithms::INF, passed, failed);
    }

    cout << "\n--- Act 3: Kruskal + Union-Find & Prim (MST) ---" << endl;
    {
        Graph g;
        for (int i = 0; i < 4; i++) g.addVertex(i, "V" + to_string(i), 0, 0);
        g.addEdge(0, 0, 1, 1, 0, false);
        g.addEdge(1, 1, 2, 2, 0, false);
        g.addEdge(2, 2, 3, 3, 0, false);
        g.addEdge(3, 0, 3, 9, 0, false);
        g.addEdge(4, 1, 3, 7, 0, false);
        SimpleAlgoResult r = GraphAlgorithms::kruskal(g);
        reportTest("T13", "Kruskal + Union-Find MST (Level 3.1, Cost=6)", r.ok && r.chosenEdgeCount == 3 && r.resultValue == 6, passed, failed);
        ValidationCheck vc = Validator::checkMST(g, r, 6);
        reportTest("V02", "Validator::checkMST (Level 3.1)", vc.passed, passed, failed);
    }
    {
        Graph g;
        for (int i = 0; i < 4; i++) g.addVertex(i, "V" + to_string(i), 0, 0);
        g.addEdge(0, 0, 1, 3, 0, false);
        g.addEdge(1, 0, 3, 2, 0, false);
        g.addEdge(2, 1, 2, 2, 0, false);
        g.addEdge(3, 2, 3, 5, 0, false);
        SimpleAlgoResult rp = GraphAlgorithms::prim(g, 0);
        SimpleAlgoResult rk = GraphAlgorithms::kruskal(g);
        reportTest("T14", "Prim MST Matches Kruskal (Level 3.2, Cost=7)", rp.ok && rp.chosenEdgeCount == 3 && rp.resultValue == 7 && rp.resultValue == rk.resultValue, passed, failed);
    }

    cout << "\n--- Act 4: Kahn Topological Sort & Bipartite BFS ---" << endl;
    {
        Graph g;
        for (int i = 0; i < 4; i++) g.addVertex(i, "V" + to_string(i), 0, 0);
        g.addEdge(0, 0, 1, 1, 0, true);
        g.addEdge(1, 0, 2, 1, 0, true);
        g.addEdge(2, 1, 3, 1, 0, true);
        g.addEdge(3, 2, 3, 1, 0, true);
        SimpleAlgoResult r = GraphAlgorithms::topoSort(g);
        reportTest("T15", "Kahn Topological Sort on DAG (Level 4.1)", r.ok && !r.hasCycle && r.orderCount == 4, passed, failed);
        ValidationCheck vc = Validator::checkTopoOrder(g, r);
        reportTest("V03", "Validator::checkTopoOrder (Level 4.1)", vc.passed, passed, failed);
    }
    {
        Graph g;
        for (int i = 0; i < 3; i++) g.addVertex(i, "V" + to_string(i), 0, 0);
        g.addEdge(0, 0, 1, 1, 0, true);
        g.addEdge(1, 1, 2, 1, 0, true);
        g.addEdge(2, 2, 0, 1, 0, true);
        SimpleAlgoResult r = GraphAlgorithms::topoSort(g);
        reportTest("T16", "Kahn Topological Sort Detects Directed Cycle", !r.ok && r.hasCycle, passed, failed);
    }
    {
        Graph g;
        for (int i = 0; i < 4; i++) g.addVertex(i, "V" + to_string(i), 0, 0);
        g.addEdge(0, 0, 1, 1, 0, false);
        g.addEdge(1, 1, 2, 1, 0, false);
        g.addEdge(2, 2, 3, 1, 0, false);
        g.addEdge(3, 3, 0, 1, 0, false);
        SimpleAlgoResult r = GraphAlgorithms::isBipartite(g);
        reportTest("T17", "Bipartite BFS Even Cycle (Level 4.2)", r.ok && r.resultValue == 1, passed, failed);
        ValidationCheck vc = Validator::checkBipartiteColoring(g, r);
        reportTest("V04", "Validator::checkBipartiteColoring (Level 4.2)", vc.passed, passed, failed);
    }
    {
        Graph g;
        for (int i = 0; i < 3; i++) g.addVertex(i, "V" + to_string(i), 0, 0);
        g.addEdge(0, 0, 1, 1, 0, false);
        g.addEdge(1, 1, 2, 1, 0, false);
        g.addEdge(2, 2, 0, 1, 0, false);
        SimpleAlgoResult r = GraphAlgorithms::isBipartite(g);
        reportTest("T18", "Bipartite BFS Rejects Odd Cycle", !r.ok && r.resultValue == 0, passed, failed);
    }

    cout << "\n--- Act 5: Bridges, Articulation Points & Max Flow ---" << endl;
    {
        Graph g;
        for (int i = 0; i < 3; i++) g.addVertex(i, "V" + to_string(i), 0, 0);
        g.addEdge(0, 0, 1, 1, 0, false);
        g.addEdge(1, 1, 2, 1, 0, false);
        SimpleAlgoResult r = GraphAlgorithms::bridgesAndArticulation(g);
        reportTest("T19", "Bridges & Articulation on Path Graph (Level 5.1)", r.ok && r.cutVertexCount == 1 && r.cutVertices[0] == 1 && r.chosenEdgeCount == 2, passed, failed);
    }
    {
        Graph g;
        for (int i = 0; i < 4; i++) g.addVertex(i, "V" + to_string(i), 0, 0);
        g.addEdge(0, 0, 1, 1, 0, false);
        g.addEdge(1, 1, 2, 1, 0, false);
        g.addEdge(2, 2, 3, 1, 0, false);
        g.addEdge(3, 3, 0, 1, 0, false);
        SimpleAlgoResult r = GraphAlgorithms::bridgesAndArticulation(g);
        reportTest("T20", "Bridges & Articulation on Simple Cycle (None)", r.ok && r.cutVertexCount == 0 && r.chosenEdgeCount == 0, passed, failed);
    }
    {
        Graph g;
        for (int i = 0; i < 4; i++) g.addVertex(i, "V" + to_string(i), 0, 0);
        g.addEdge(0, 0, 1, 1, 3, true);
        g.addEdge(1, 0, 2, 1, 2, true);
        g.addEdge(2, 1, 3, 1, 3, true);
        g.addEdge(3, 2, 3, 1, 3, true);
        SimpleAlgoResult r = GraphAlgorithms::edmondsKarp(g, 0, 3);
        reportTest("T21", "Edmonds-Karp Max Flow = Min-Cut (Level 5.2, Flow=5)", r.ok && r.resultValue == 5, passed, failed);
        ValidationCheck vc = Validator::checkMaxFlow(r, 5);
        reportTest("V05", "Validator::checkMaxFlow (Level 5.2)", vc.passed, passed, failed);
    }

    cout << "\n--- ScoreManager & Heat Budget Verification ---" << endl;
    {
        int budget = ScoreManager::computeRouteHeatBudget(5);
        reportTest("S01", "Route Heat Budget ceil(1.5 * 5) + 2 == 10", budget == 10, passed, failed);

        LevelScoreResult s2 = ScoreManager::evaluateRouteLevel(true, 5, 5, 0, budget);
        reportTest("S02", "Route Optimal + 0 Mistakes -> 3 Stars", s2.completed && s2.stars == 3 && s2.heatUsed == 5, passed, failed);

        LevelScoreResult s3 = ScoreManager::evaluateRouteLevel(true, 5, 5, 3, budget);
        reportTest("S03", "Route Heat Exceeded (11 > 10) -> Fail / 0 Stars", !s3.completed && s3.stars == 0, passed, failed);

        LevelScoreResult s4 = ScoreManager::evaluateNonRouteLevel(false, 3, 2);
        reportTest("S04", "Non-Route 3 Mistakes -> Fail / 0 Stars", !s4.completed && s4.stars == 0, passed, failed);
    }

    cout << "\n========================================================" << endl;
    cout << "  SUMMARY: " << passed << " PASSED, " << failed << " FAILED" << endl;
    cout << "========================================================" << endl;

    return 0;
}*/