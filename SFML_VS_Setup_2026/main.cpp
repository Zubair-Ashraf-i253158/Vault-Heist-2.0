#include <iostream>
#include <string>
#include "Graph.h"
#include "UnionFind.h"
#include "GraphAlgorithms.h"

using namespace std;

// Chota helper jo check karega ke test pass hua ya fail
static void check(bool condition, const string& testName)
{
    if (condition) {
        cout << "[PASS] " << testName << endl;
    }
    else {
        cout << "[FAIL] " << testName << endl;
    }
}

int main()
{
    cout << "=== STEP 1 VERIFICATION TESTS ===" << endl;

    // 1. BFS & DFS + Cycle test (undirected triangle 0-1-2-0 + leaf 3)
    Graph g1;
    g1.addVertex(0, "Vault", 0, 0);
    g1.addVertex(1, "Market", 10, 0);
    g1.addVertex(2, "Dock", 20, 0);
    g1.addVertex(3, "Airfield", 30, 0);

    g1.addEdge(0, 0, 1, 1, 0, false);
    g1.addEdge(1, 1, 2, 1, 0, false);
    g1.addEdge(2, 2, 0, 1, 0, false); // cycle banayegi
    g1.addEdge(3, 2, 3, 1, 0, false);

    check(g1.degree(2) == 3, "Vertex 2 degree is 3");

    SimpleAlgoResult bfsRes = GraphAlgorithms::bfs(g1, 0);
    check(bfsRes.ok && bfsRes.orderCount == 4 && bfsRes.dist[3] == 2, "BFS visits 4 nodes and finds dist[3]=2");

    SimpleAlgoResult dfsRes = GraphAlgorithms::dfs(g1, 0);
    check(dfsRes.ok && dfsRes.hasCycle == true, "DFS detects undirected cycle");

    // 2. Dijkstra test (non-negative weights: 0->1 cost 2, 1->2 cost 3, 0->2 cost 10)
    Graph g2;
    g2.addVertex(0, "A", 0, 0);
    g2.addVertex(1, "B", 10, 0);
    g2.addVertex(2, "C", 20, 0);
    g2.addEdge(0, 0, 1, 2, 0, true);
    g2.addEdge(1, 1, 2, 3, 0, true);
    g2.addEdge(2, 0, 2, 10, 0, true);

    SimpleAlgoResult dijRes = GraphAlgorithms::dijkstra(g2, 0);
    check(dijRes.ok && dijRes.dist[2] == 5, "Dijkstra shortest path 0->2 is 5");

    // Negative edge ke sath Dijkstra fail/reject hona chahiye
    g2.addEdge(3, 1, 2, -1, 0, true);
    SimpleAlgoResult dijNeg = GraphAlgorithms::dijkstra(g2, 0);
    check(!dijNeg.ok, "Dijkstra rejects negative weight edge");

    // 3. Bellman-Ford test (negative edge without cycle vs with negative cycle)
    Graph g3;
    g3.addVertex(0, "S", 0, 0);
    g3.addVertex(1, "X", 10, 0);
    g3.addVertex(2, "Y", 20, 0);
    g3.addEdge(0, 0, 1, 4, 0, true);
    g3.addEdge(1, 1, 2, -2, 0, true); // total 0->2 = 2, koi negative cycle nahi

    SimpleAlgoResult bfOk = GraphAlgorithms::bellmanFord(g3, 0);
    check(bfOk.ok && !bfOk.hasCycle && bfOk.dist[2] == 2, "Bellman-Ford handles negative edge without cycle (dist=2)");

    // Ab negative cycle add karte hain: 2->1 weight -5 (1->2 is -2, sum = -7)
    g3.addEdge(2, 2, 1, -5, 0, true);
    SimpleAlgoResult bfCycle = GraphAlgorithms::bellmanFord(g3, 0);
    check(bfCycle.hasCycle, "Bellman-Ford detects negative cycle");

    // 4. Kruskal & Prim MST test (4 vertices, MST weight should be 1 + 2 + 3 = 6)
    Graph g4;
    g4.addVertex(0, "V0", 0, 0);
    g4.addVertex(1, "V1", 10, 0);
    g4.addVertex(2, "V2", 20, 0);
    g4.addVertex(3, "V3", 30, 0);
    g4.addEdge(0, 0, 1, 1, 0, false);
    g4.addEdge(1, 1, 2, 2, 0, false);
    g4.addEdge(2, 2, 3, 3, 0, false);
    g4.addEdge(3, 0, 3, 10, 0, false);

    SimpleAlgoResult kruRes = GraphAlgorithms::kruskal(g4);
    SimpleAlgoResult priRes = GraphAlgorithms::prim(g4, 0);
    check(kruRes.chosenEdgeCount == 3 && kruRes.resultValue == 6, "Kruskal MST has 3 edges and cost 6");
    check(priRes.chosenEdgeCount == 3 && priRes.resultValue == 6, "Prim MST has 3 edges and cost 6");

    // 5. Topological Sort test (DAG: 0->1, 0->2, 1->3, 2->3)
    Graph g5;
    g5.addVertex(0, "Plan", 0, 0);
    g5.addVertex(1, "Hack", 10, 0);
    g5.addVertex(2, "Distract", 10, 10);
    g5.addVertex(3, "Escape", 20, 0);
    g5.addEdge(0, 0, 1, 1, 0, true);
    g5.addEdge(1, 0, 2, 1, 0, true);
    g5.addEdge(2, 1, 3, 1, 0, true);
    g5.addEdge(3, 2, 3, 1, 0, true);

    SimpleAlgoResult topoRes = GraphAlgorithms::topoSort(g5);
    check(topoRes.ok && !topoRes.hasCycle && topoRes.orderCount == 4, "TopoSort orders all 4 DAG tasks");

    // 6. Bipartite test (square 0-1-2-3-0 is bipartite; adding diagonal 0-2 makes odd cycle)
    Graph g6;
    g6.addVertex(0, "A", 0, 0);
    g6.addVertex(1, "B", 10, 0);
    g6.addVertex(2, "C", 10, 10);
    g6.addVertex(3, "D", 0, 10);
    g6.addEdge(0, 0, 1, 1, 0, false);
    g6.addEdge(1, 1, 2, 1, 0, false);
    g6.addEdge(2, 2, 3, 1, 0, false);
    g6.addEdge(3, 3, 0, 1, 0, false);

    SimpleAlgoResult bipYes = GraphAlgorithms::isBipartite(g6);
    check(bipYes.ok, "Square graph is bipartite");

    g6.addEdge(4, 0, 2, 1, 0, false);
    SimpleAlgoResult bipNo = GraphAlgorithms::isBipartite(g6);
    check(!bipNo.ok && bipNo.hasCycle, "Triangle inside square breaks bipartite");

    // 7. Bridges & Articulation Points test (0-1-2 chain: 1 is cut vertex, (0,1) and (1,2) are bridges)
    Graph g7;
    g7.addVertex(0, "N0", 0, 0);
    g7.addVertex(1, "N1", 10, 0);
    g7.addVertex(2, "N2", 20, 0);
    g7.addEdge(0, 0, 1, 1, 0, false);
    g7.addEdge(1, 1, 2, 1, 0, false);

    SimpleAlgoResult baRes = GraphAlgorithms::bridgesAndArticulation(g7);
    check(baRes.chosenEdgeCount == 2 && baRes.cutVertexCount == 1, "Path 0-1-2 has 2 bridges and 1 articulation point");

    // 8. Edmonds-Karp Max Flow test (0->1 cap 4, 1->2 cap 3 => max flow = 3)
    Graph g8;
    g8.addVertex(0, "Source", 0, 0);
    g8.addVertex(1, "Mid", 10, 0);
    g8.addVertex(2, "Sink", 20, 0);
    g8.addEdge(0, 0, 1, 1, 4, true);
    g8.addEdge(1, 1, 2, 1, 3, true);

    SimpleAlgoResult flowRes = GraphAlgorithms::edmondsKarp(g8, 0, 2);
    check(flowRes.ok && flowRes.resultValue == 3, "Edmonds-Karp max flow is 3");

    cout << "=== TESTS FINISHED ===" << endl;
    return 0;
}