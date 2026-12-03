#pragma once
#include <string>
#include "Graph.h"

using namespace std;

// Har level ki poori information store karega
struct LevelInfo {
    int act;                // 1 se 5 tak act number
    int levelNumber;        // 1 se 10 tak level index
    string code;            // jaise "1.1", "2.1", "5.2"
    string title;           // mission ka naam
    string algoName;        // kaunsa algorithm ya concept use hoga
    string instruction;     // player ko kya karna hai
    int startVertex;        // shuru ka district ID
    int targetVertex;       // manzil ka district ID (-1 agar na ho)
    int referenceValue;     // optimal cost, MST weight, ya max flow
    bool isRouteLevel;      // true = shortest path route mission, false = non-route mission
    Graph graph;            // is level ka fixed city graph
};

class LevelManager {
public:
    static const int TOTAL_LEVELS = 10;

    // Kisi bhi level (0 se 9) ko load karega
    static bool loadLevel(int index, LevelInfo& outLevel)
    {
        if (index < 0 || index >= TOTAL_LEVELS) {
            return false;
        }

        outLevel.graph.clear();
        outLevel.levelNumber = index + 1;
        outLevel.startVertex = 0;
        outLevel.targetVertex = -1;
        outLevel.referenceValue = 0;
        outLevel.isRouteLevel = false;

        if (index == 0) {
            // Level 1.1: Map the City (Adjacency list, matrix, edge list, degree)
            outLevel.act = 1;
            outLevel.code = "1.1";
            outLevel.title = "Map the City";
            outLevel.algoName = "Graph Representations";
            outLevel.instruction = "Inspect Vault (0) and its streets; check degree and neighbors.";
            outLevel.targetVertex = 3;
            outLevel.referenceValue = 2;

            outLevel.graph.addVertex(0, "Vault", 120.0f, 180.0f);
            outLevel.graph.addVertex(1, "Plaza", 280.0f, 110.0f);
            outLevel.graph.addVertex(2, "Alley", 280.0f, 260.0f);
            outLevel.graph.addVertex(3, "Airfield", 460.0f, 180.0f);

            outLevel.graph.addEdge(0, 0, 1, 2, 0, false);
            outLevel.graph.addEdge(1, 0, 2, 3, 0, false);
            outLevel.graph.addEdge(2, 1, 3, 4, 0, false);
            outLevel.graph.addEdge(3, 2, 3, 1, 0, false);
        }
        else if (index == 1) {
            // Level 1.2: Scout the Districts (BFS, DFS, components, cycle)
            outLevel.act = 1;
            outLevel.code = "1.2";
            outLevel.title = "Scout the Districts";
            outLevel.algoName = "BFS & DFS";
            outLevel.instruction = "Scout districts from Vault (0) and spot cycles or reachable routes.";
            outLevel.targetVertex = 4;
            outLevel.referenceValue = 5;

            outLevel.graph.addVertex(0, "Vault", 100.0f, 180.0f);
            outLevel.graph.addVertex(1, "Market", 240.0f, 100.0f);
            outLevel.graph.addVertex(2, "Station", 240.0f, 260.0f);
            outLevel.graph.addVertex(3, "Bridge", 390.0f, 180.0f);
            outLevel.graph.addVertex(4, "Airfield", 540.0f, 180.0f);

            outLevel.graph.addEdge(0, 0, 1, 1, 0, false);
            outLevel.graph.addEdge(1, 1, 2, 1, 0, false);
            outLevel.graph.addEdge(2, 2, 0, 1, 0, false);
            outLevel.graph.addEdge(3, 1, 3, 1, 0, false);
            outLevel.graph.addEdge(4, 3, 4, 1, 0, false);
        }
        else if (index == 2) {
            // Level 2.1: Fastest Escape (Dijkstra)
            outLevel.act = 2;
            outLevel.code = "2.1";
            outLevel.title = "Fastest Escape";
            outLevel.algoName = "Dijkstra";
            outLevel.instruction = "Find lowest-cost escape route from Vault (0) to Airfield (3).";
            outLevel.targetVertex = 3;
            outLevel.referenceValue = 5;
            outLevel.isRouteLevel = true;

            outLevel.graph.addVertex(0, "Vault", 110.0f, 180.0f);
            outLevel.graph.addVertex(1, "Depot", 270.0f, 95.0f);
            outLevel.graph.addVertex(2, "Harbor", 270.0f, 270.0f);
            outLevel.graph.addVertex(3, "Airfield", 470.0f, 180.0f);

            outLevel.graph.addEdge(0, 0, 1, 2, 0, true);
            outLevel.graph.addEdge(1, 1, 3, 3, 0, true);
            outLevel.graph.addEdge(2, 0, 2, 8, 0, true);
            outLevel.graph.addEdge(3, 2, 3, 1, 0, true);
        }
        else if (index == 3) {
            // Level 2.2: Toll Trap (Bellman-Ford)
            outLevel.act = 2;
            outLevel.code = "2.2";
            outLevel.title = "Toll Trap";
            outLevel.algoName = "Bellman-Ford";
            outLevel.instruction = "Handle negative toll rebates from Vault (0) to Airfield (3).";
            outLevel.targetVertex = 3;
            outLevel.referenceValue = 2;
            outLevel.isRouteLevel = true;

            outLevel.graph.addVertex(0, "Vault", 110.0f, 180.0f);
            outLevel.graph.addVertex(1, "Gate", 270.0f, 100.0f);
            outLevel.graph.addVertex(2, "Tunnel", 270.0f, 260.0f);
            outLevel.graph.addVertex(3, "Airfield", 470.0f, 180.0f);

            outLevel.graph.addEdge(0, 0, 1, 4, 0, true);
            outLevel.graph.addEdge(1, 1, 2, -2, 0, true);
            outLevel.graph.addEdge(2, 2, 3, 0, 0, true);
            outLevel.graph.addEdge(3, 0, 2, 6, 0, true);
        }
        else if (index == 4) {
            // Level 3.1: Build the Tunnel (Kruskal + Union-Find)
            outLevel.act = 3;
            outLevel.code = "3.1";
            outLevel.title = "Build the Tunnel";
            outLevel.algoName = "Kruskal + Union-Find";
            outLevel.instruction = "Connect all districts with minimum total street cost (no cycles).";
            outLevel.referenceValue = 6;

            outLevel.graph.addVertex(0, "Vault", 120.0f, 110.0f);
            outLevel.graph.addVertex(1, "East", 360.0f, 110.0f);
            outLevel.graph.addVertex(2, "South", 360.0f, 260.0f);
            outLevel.graph.addVertex(3, "Airfield", 120.0f, 260.0f);

            outLevel.graph.addEdge(0, 0, 1, 1, 0, false);
            outLevel.graph.addEdge(1, 1, 2, 2, 0, false);
            outLevel.graph.addEdge(2, 2, 3, 3, 0, false);
            outLevel.graph.addEdge(3, 0, 3, 9, 0, false);
            outLevel.graph.addEdge(4, 1, 3, 7, 0, false);
        }
        else if (index == 5) {
            // Level 3.2: Power the District (Prim)
            outLevel.act = 3;
            outLevel.code = "3.2";
            outLevel.title = "Power the District";
            outLevel.algoName = "Prim";
            outLevel.instruction = "Grow a minimum spanning tree starting from Vault (0).";
            outLevel.referenceValue = 7;

            outLevel.graph.addVertex(0, "Vault", 120.0f, 120.0f);
            outLevel.graph.addVertex(1, "GridA", 350.0f, 120.0f);
            outLevel.graph.addVertex(2, "GridB", 350.0f, 260.0f);
            outLevel.graph.addVertex(3, "Airfield", 120.0f, 260.0f);

            outLevel.graph.addEdge(0, 0, 1, 3, 0, false);
            outLevel.graph.addEdge(1, 0, 3, 2, 0, false);
            outLevel.graph.addEdge(2, 1, 2, 2, 0, false);
            outLevel.graph.addEdge(3, 2, 3, 5, 0, false);
        }
        else if (index == 6) {
            // Level 4.1: Schedule the Heist (Kahn Topological Sort)
            outLevel.act = 4;
            outLevel.code = "4.1";
            outLevel.title = "Schedule the Heist";
            outLevel.algoName = "Kahn Topological Sort";
            outLevel.instruction = "Order heist steps so every prerequisite happens first.";
            outLevel.referenceValue = 4;

            outLevel.graph.addVertex(0, "Plan", 110.0f, 180.0f);
            outLevel.graph.addVertex(1, "CutPower", 270.0f, 100.0f);
            outLevel.graph.addVertex(2, "JamAlarm", 270.0f, 260.0f);
            outLevel.graph.addVertex(3, "Airfield", 450.0f, 180.0f);

            outLevel.graph.addEdge(0, 0, 1, 1, 0, true);
            outLevel.graph.addEdge(1, 0, 2, 1, 0, true);
            outLevel.graph.addEdge(2, 1, 3, 1, 0, true);
            outLevel.graph.addEdge(3, 2, 3, 1, 0, true);
        }
        else if (index == 7) {
            // Level 4.2: Crew Assignment (Bipartite BFS)
            outLevel.act = 4;
            outLevel.code = "4.2";
            outLevel.title = "Crew Assignment";
            outLevel.algoName = "Bipartite BFS";
            outLevel.instruction = "Split districts into 2 teams with no same-team street clash.";
            outLevel.referenceValue = 1;

            outLevel.graph.addVertex(0, "Vault", 140.0f, 110.0f);
            outLevel.graph.addVertex(1, "North", 360.0f, 110.0f);
            outLevel.graph.addVertex(2, "South", 360.0f, 260.0f);
            outLevel.graph.addVertex(3, "Airfield", 140.0f, 260.0f);

            outLevel.graph.addEdge(0, 0, 1, 1, 0, false);
            outLevel.graph.addEdge(1, 1, 2, 1, 0, false);
            outLevel.graph.addEdge(2, 2, 3, 1, 0, false);
            outLevel.graph.addEdge(3, 3, 0, 1, 0, false);
        }
        else if (index == 8) {
            // Level 5.1: Find the Weak Point (Bridges & Articulation Points)
            outLevel.act = 5;
            outLevel.code = "5.1";
            outLevel.title = "Find the Weak Point";
            outLevel.algoName = "Bridges & Articulation";
            outLevel.instruction = "Find critical choke-point streets and districts in the city.";
            outLevel.referenceValue = 2;

            outLevel.graph.addVertex(0, "Vault", 120.0f, 180.0f);
            outLevel.graph.addVertex(1, "Hub", 290.0f, 180.0f);
            outLevel.graph.addVertex(2, "Airfield", 470.0f, 180.0f);

            outLevel.graph.addEdge(0, 0, 1, 1, 0, false);
            outLevel.graph.addEdge(1, 1, 2, 1, 0, false);
        }
        else if (index == 9) {
            // Level 5.2: Escape Capacity (Edmonds-Karp Max Flow)
            outLevel.act = 5;
            outLevel.code = "5.2";
            outLevel.title = "Escape Capacity";
            outLevel.algoName = "Edmonds-Karp";
            outLevel.instruction = "Maximize escape flow from Vault (0) to Airfield (3).";
            outLevel.targetVertex = 3;
            outLevel.referenceValue = 5;

            outLevel.graph.addVertex(0, "Vault", 100.0f, 180.0f);
            outLevel.graph.addVertex(1, "LaneA", 270.0f, 100.0f);
            outLevel.graph.addVertex(2, "LaneB", 270.0f, 260.0f);
            outLevel.graph.addVertex(3, "Airfield", 470.0f, 180.0f);

            outLevel.graph.addEdge(0, 0, 1, 1, 3, true);
            outLevel.graph.addEdge(1, 0, 2, 1, 2, true);
            outLevel.graph.addEdge(2, 1, 3, 1, 3, true);
            outLevel.graph.addEdge(3, 2, 3, 1, 3, true);
        }

        return true;
    }
};