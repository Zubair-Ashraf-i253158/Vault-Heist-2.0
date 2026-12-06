#pragma once
#include <string>
#include <SFML/Graphics.hpp>
#include "Graph.h"
#include "UnionFind.h"
#include "GraphAlgorithms.h"
#include "ScoreManager.h"
#include "Renderer.h"
#include "StatePanel.h"

using namespace std;

struct LevelInfo //har level ki poori information store karega
{
    int act;
    int levelNumber;
    string code;
    string title;
    string algoName;
    string instruction;
    int startVertex;
    int targetVertex;
    int referenceValue;
    bool isRouteLevel;
    Graph graph;
};

class LevelManager {
public:
    static const int TOTAL_LEVELS = 10;

    //Active level state jo main.cpp access karega
    int currentLevelIdx;
    LevelInfo currentLevel;
    SimpleAlgoResult fullResult;
    LevelScoreResult lastScore;
    int mistakes;
    bool levelWon;
    bool levelLost;
    string feedback;

private:
    //Act 1.1 Representations & Questions
    int repView;
    int inspectedNode;
    int qIndex;

    //Act 1.2 BFS & DFS Scouting
    int scoutMode;
    bool visited12[Graph::MAX_VERTICES];
    bool inCont12[Graph::MAX_VERTICES];
    int parent12[Graph::MAX_VERTICES];
    int order12[Graph::MAX_VERTICES];
    int orderCount12;
    int q12[100], qFront12, qBack12;
    int st12[100], stTop12;
    int compFound12, compAnswer12, cycleAnswer12;
    bool cycleFound12;

    //Act 2.1 Dijkstra & Act 2.2 Bellman-Ford
    int dist2[Graph::MAX_VERTICES];
    int parent2[Graph::MAX_VERTICES];
    bool settled21[Graph::MAX_VERTICES];
    int settledCount21;
    int passNum22;
    bool negCycleFound22;
    int negCycleAnswer22;

    //Act 3.1 Kruskal & Act 3.2 Prim
    int sortedEdges31[Graph::MAX_EDGES];
    int edgeState3[Graph::MAX_EDGES];
    int kruStep31, mstCost3, mstCount3;
    UnionFind uf31;
    bool inTree32[Graph::MAX_VERTICES];
    int inTreeCount32;

    //Act 4.1 Topological Sort & Act 4.2 Bipartite
    int inDeg41[Graph::MAX_VERTICES];
    bool scheduled41[Graph::MAX_VERTICES];
    int topoOrder41[Graph::MAX_VERTICES];
    int topoCount41;

    int color42[Graph::MAX_VERTICES];
    bool inQ42[Graph::MAX_VERTICES];
    int q42[100], qFront42, qBack42;
    int coloredCount42;

    //Act 5.1 Bridges/Articulation & Act 5.2 Max Flow
    bool markedArt51[Graph::MAX_VERTICES];
    bool markedBridge51[Graph::MAX_EDGES];
    int foundArt51, foundBridge51;

    int resCap52[Graph::MAX_VERTICES][Graph::MAX_VERTICES];
    int flow52, minCutAns52;
    string lastPath52;

    //Har act ke chote option buttons
    sf::FloatRect repBtn[3], ansBtn[3];
    sf::FloatRect modeBtn[2], compBtn[3], cycleBtn[2];
    sf::FloatRect acceptBtn31, skipBtn31;
    sf::FloatRect reportCycleBtn41, team1Btn42, team2Btn42;
    sf::FloatRect bridgeBtn51[2], pushPathBtn52, minCutBtn52[3];

    // ================= COMMON HELPERS =================

    SimpleAlgoResult runAlgo(int idx, const LevelInfo& lvl) //level ke mutabiq backend algorithm chalayega
    {
        if (idx == 0 || idx == 1) return GraphAlgorithms::bfs(lvl.graph, lvl.startVertex);
        if (idx == 2) return GraphAlgorithms::dijkstra(lvl.graph, lvl.startVertex);
        if (idx == 3) return GraphAlgorithms::bellmanFord(lvl.graph, lvl.startVertex);
        if (idx == 4) return GraphAlgorithms::kruskal(lvl.graph);
        if (idx == 5) return GraphAlgorithms::prim(lvl.graph, lvl.startVertex);
        if (idx == 6) return GraphAlgorithms::topoSort(lvl.graph);
        if (idx == 7) return GraphAlgorithms::isBipartite(lvl.graph);
        if (idx == 8) return GraphAlgorithms::bridgesAndArticulation(lvl.graph);
        return GraphAlgorithms::edmondsKarp(lvl.graph, lvl.startVertex, lvl.targetVertex);
    }

    void drawSmallBtn(sf::RenderWindow& window, const sf::Font& font,
        const sf::FloatRect& r, const string& text, bool active) //chota option button draw karega
    {
        sf::RectangleShape b(sf::Vector2f(r.width, r.height));
        b.setPosition(sf::Vector2f(r.left, r.top));
        b.setFillColor(active ? sf::Color(180, 55, 55) : sf::Color::Black);
        b.setOutlineColor(active ? sf::Color::White : sf::Color(255, 100, 100));
        b.setOutlineThickness(1.5f);
        window.draw(b);

        sf::Text t;
        t.setFont(font);
        t.setString(text);
        t.setCharacterSize(14);
        t.setFillColor(sf::Color::White);
        t.setPosition(sf::Vector2f(r.left + 10.0f, r.top + 8.0f));
        window.draw(t);
    }

    // ================= WIN / FAIL / SCORING =================

    bool isLevelSolved() //check karega ke current level ka objective poora hua ya nahi
    {
        if (currentLevelIdx == 0) return (qIndex >= 3);
        if (currentLevelIdx == 1) return (orderCount12 == currentLevel.graph.vertexCount) && (compAnswer12 == 2) && (cycleAnswer12 == 1);
        if (currentLevelIdx == 2) return settled21[currentLevel.targetVertex] && (dist2[currentLevel.targetVertex] == currentLevel.referenceValue);
        if (currentLevelIdx == 3) {
            int expectedNeg = negCycleFound22 ? 1 : 0;
            return (passNum22 >= currentLevel.graph.vertexCount) &&
                (dist2[currentLevel.targetVertex] == currentLevel.referenceValue) &&
                (negCycleAnswer22 == expectedNeg);
        }
        if (currentLevelIdx == 4) return (mstCount3 == currentLevel.graph.vertexCount - 1) && (mstCost3 == currentLevel.referenceValue);
        if (currentLevelIdx == 5) return (inTreeCount32 == currentLevel.graph.vertexCount) && (mstCost3 == currentLevel.referenceValue);
        if (currentLevelIdx == 6) return (topoCount41 == currentLevel.graph.vertexCount);
        if (currentLevelIdx == 7) return (coloredCount42 == currentLevel.graph.vertexCount);
        if (currentLevelIdx == 8) return (foundArt51 == fullResult.cutVertexCount) && (foundBridge51 == fullResult.chosenEdgeCount);
        if (currentLevelIdx == 9) return (flow52 == currentLevel.referenceValue) && (minCutAns52 == currentLevel.referenceValue);
        return false;
    }

    void evaluateAndEnd(bool isValid) //stars aur heat calculate karke level win ya lose mark karega
    {
        int playerCost = currentLevel.referenceValue;
        if (currentLevelIdx == 2) {
            int tgt = currentLevel.targetVertex;
            playerCost = (dist2[tgt] < GraphAlgorithms::INF) ? dist2[tgt] : 999;
        }

        if (currentLevel.isRouteLevel) {
            int budget = ScoreManager::computeRouteHeatBudget(currentLevel.referenceValue);
            lastScore = ScoreManager::evaluateRouteLevel(isValid, playerCost, currentLevel.referenceValue, mistakes, budget);
        }
        else {
            lastScore = ScoreManager::evaluateNonRouteLevel(isValid, mistakes, 2);
            lastScore.heatLimit = 3;
        }

        if (lastScore.completed) levelWon = true;
        else levelLost = true;
    }

    void checkAutoComplete() //objective poora hote hi auto-complete trigger karega
    {
        if (!levelWon && !levelLost && isLevelSolved()) {
            evaluateAndEnd(true);
        }
    }

    void addMistake(string errMsg) //ghalti par mistake barhayega aur limit cross hone par auto-fail karega
    {
        mistakes++;
        feedback = errMsg;

        if (currentLevel.isRouteLevel) {
            int budget = ScoreManager::computeRouteHeatBudget(currentLevel.referenceValue);
            int curCost = (dist2[currentLevel.targetVertex] < GraphAlgorithms::INF) ? dist2[currentLevel.targetVertex] : 0;
            if (curCost + mistakes * 2 > budget) {
                evaluateAndEnd(false);
            }
        }
        else if (mistakes >= 3) {
            evaluateAndEnd(false);
        }
    }

    // ================= ACT 1.2 (BFS / DFS) HELPERS =================

    void cleanStack12() //DFS stack ke top se already visited nodes hata dega
    {
        while (stTop12 > 0 && visited12[st12[stTop12 - 1]]) {
            stTop12--;
        }
    }

    int getNextExpected12() //BFS queue ya DFS stack se agla expected node return karega
    {
        if (scoutMode == 0) {
            if (qFront12 < qBack12) return q12[qFront12];
        }
        else {
            cleanStack12();
            if (stTop12 > 0) return st12[stTop12 - 1];
        }
        for (int i = 0; i < currentLevel.graph.vertexCount; i++) {
            if (!visited12[i]) return -2; //naya disconnected component shuru karna hai
        }
        return -1; //sab nodes visit ho chuke hain
    }

    void visitVertex12(int u) //node visit karke neighbors ko queue/stack mein dale ga aur cycle detect karega
    {
        visited12[u] = true;
        inCont12[u] = false;
        order12[orderCount12++] = u;

        AdjNode* cur = currentLevel.graph.adjHead[u];
        while (cur != nullptr) {
            int nb = cur->to;
            if (scoutMode == 0) {
                if (!visited12[nb] && !inCont12[nb]) {
                    inCont12[nb] = true;
                    parent12[nb] = u;
                    q12[qBack12++] = nb;
                }
                else if (visited12[nb] && nb != parent12[u]) {
                    cycleFound12 = true;
                }
            }
            else {
                if (!visited12[nb]) {
                    if (!inCont12[nb]) parent12[nb] = u;
                    inCont12[nb] = true;
                    st12[stTop12++] = nb;
                }
                else if (nb != parent12[u]) {
                    cycleFound12 = true;
                }
            }
            cur = cur->next;
        }
    }

    void resetScout12() //level 1.2 ka traversal aur queue/stack reset karega
    {
        orderCount12 = 0;
        qFront12 = 0;
        qBack12 = 0;
        stTop12 = 0;
        compFound12 = 0;
        cycleFound12 = false;

        for (int i = 0; i < Graph::MAX_VERTICES; i++) {
            visited12[i] = false;
            inCont12[i] = false;
            parent12[i] = -1;
        }

        if (currentLevel.graph.vertexCount > 0) {
            compFound12 = 1;
            inCont12[0] = true;
            if (scoutMode == 0) q12[qBack12++] = 0;
            else st12[stTop12++] = 0;
        }
        feedback = (scoutMode == 0) ? "BFS: Click Gold node (front of Queue)." : "DFS: Click Gold node (top of Stack).";
    }

    void doOneStep12() //BFS ya DFS ka ek step aage badhayega
    {
        int exp = getNextExpected12();
        if (exp == -1) {
            feedback = "All visited! Pick Components & Cycle.";
            return;
        }
        if (exp == -2) {
            for (int i = 0; i < currentLevel.graph.vertexCount; i++) {
                if (!visited12[i]) {
                    compFound12++;
                    visitVertex12(i);
                    feedback = "Started Component " + to_string(compFound12);
                    return;
                }
            }
        }
        else {
            if (scoutMode == 0) qFront12++;
            else stTop12--;
            visitVertex12(exp);
            feedback = "Visited " + currentLevel.graph.vertices[exp].label + (cycleFound12 ? " (Cycle!)" : "");
        }
    }

    // ================= ACT 2 (DIJKSTRA & BELLMAN-FORD) HELPERS =================

    int getNextDijkstraNode() //sab se kam tentative distance wala unsettled node dhoonday ga
    {
        int bestU = -1;
        int bestD = GraphAlgorithms::INF;
        for (int i = 0; i < currentLevel.graph.vertexCount; i++) {
            if (!settled21[i] && dist2[i] < bestD) {
                bestD = dist2[i];
                bestU = i;
            }
        }
        return bestU;
    }

    void settleDijkstraNode(int u) //node settle karke uske outgoing edges relax karega
    {
        settled21[u] = true;
        settledCount21++;

        AdjNode* cur = currentLevel.graph.adjHead[u];
        while (cur != nullptr) {
            int v = cur->to;
            if (!settled21[v] && dist2[u] + cur->weight < dist2[v]) {
                dist2[v] = dist2[u] + cur->weight;
                parent2[v] = u;
            }
            cur = cur->next;
        }
        feedback = "Settled " + currentLevel.graph.vertices[u].label + " & relaxed edges.";
    }

    void doBellmanFordPass() //Bellman-Ford ka ek edge-relaxation pass chalayega
    {
        int V = currentLevel.graph.vertexCount;
        if (passNum22 >= V) {
            feedback = "All passes done! Report Neg Cycle.";
            return;
        }
        passNum22++;
        bool changed = false;

        for (int e = 0; e < currentLevel.graph.edgeCount; e++) {
            int u = currentLevel.graph.edges[e].from;
            int v = currentLevel.graph.edges[e].to;
            int w = currentLevel.graph.edges[e].weight;
            if (dist2[u] != GraphAlgorithms::INF && dist2[u] + w < dist2[v]) {
                if (passNum22 < V) {
                    dist2[v] = dist2[u] + w;
                    parent2[v] = u;
                    changed = true;
                }
                else {
                    negCycleFound22 = true; //V-th pass mein relaxation ka matlab negative cycle hai
                    changed = true;
                }
            }
        }

        if (passNum22 < V) {
            feedback = "Pass " + to_string(passNum22) + "/" + to_string(V - 1) + (changed ? ": relaxed." : ": no change.");
        }
        else {
            feedback = negCycleFound22 ? "Check Pass: Negative cycle detected!" : "Check Pass: No negative cycle!";
        }
    }

    // ================= ACT 3 (KRUSKAL & PRIM) HELPERS =================

    void doKruskalDecision(bool chooseAccept) //Union-Find se edge accept ya skip verify karega
    {
        if (kruStep31 >= currentLevel.graph.edgeCount) return;

        Edge e = currentLevel.graph.edges[sortedEdges31[kruStep31]];
        bool differentGroups = (uf31.find(e.from) != uf31.find(e.to));

        if (chooseAccept) {
            if (differentGroups) {
                uf31.unite(e.from, e.to);
                edgeState3[e.id] = 2; //green accepted
                mstCost3 += e.weight;
                mstCount3++;
                kruStep31++;
                feedback = "Accepted E" + to_string(e.id) + " (w=" + to_string(e.weight) + ")!";
            }
            else {
                addMistake("Cycle! E" + to_string(e.id) + " connects same group -> SKIP it.");
                return;
            }
        }
        else {
            if (!differentGroups) {
                edgeState3[e.id] = 3; //red skipped
                kruStep31++;
                feedback = "Skipped E" + to_string(e.id) + " (avoids cycle).";
            }
            else {
                addMistake("Wrong! E" + to_string(e.id) + " connects different groups -> ACCEPT it.");
                return;
            }
        }

        if (kruStep31 < currentLevel.graph.edgeCount) {
            edgeState3[currentLevel.graph.edges[sortedEdges31[kruStep31]].id] = 1; //next candidate gold
        }
    }

    void getBestPrimCrossing(int& outEdgeId, int& outOutsideV, int& outWeight) //tree se bahar sab se sasta crossing edge dhoonday ga
    {
        outEdgeId = -1;
        outOutsideV = -1;
        outWeight = GraphAlgorithms::INF;

        for (int i = 0; i < currentLevel.graph.edgeCount; i++) {
            Edge e = currentLevel.graph.edges[i];
            if (inTree32[e.from] && !inTree32[e.to] && e.weight < outWeight) {
                outWeight = e.weight;
                outEdgeId = e.id;
                outOutsideV = e.to;
            }
            else if (inTree32[e.to] && !inTree32[e.from] && e.weight < outWeight) {
                outWeight = e.weight;
                outEdgeId = e.id;
                outOutsideV = e.from;
            }
        }
    }

    void doPrimStep() //Prim ka agla sasta outside node tree mein add karega
    {
        int eId, outV, w;
        getBestPrimCrossing(eId, outV, w);
        if (outV == -1) return;

        inTree32[outV] = true;
        inTreeCount32++;
        edgeState3[eId] = 2;
        mstCost3 += w;
        mstCount3++;
        feedback = "Added " + currentLevel.graph.vertices[outV].label + " (w=" + to_string(w) + ").";
    }

    // ================= ACT 4 (TOPO SORT & BIPARTITE) HELPERS =================

    void scheduleTask41(int u) //in-degree 0 wala task schedule karke neighbors ki in-degree kam karega
    {
        scheduled41[u] = true;
        topoOrder41[topoCount41++] = u;

        AdjNode* cur = currentLevel.graph.adjHead[u];
        while (cur != nullptr) {
            inDeg41[cur->to]--;
            cur = cur->next;
        }
        feedback = "Scheduled " + currentLevel.graph.vertices[u].label + "!";
    }

    int getFirstReadyTask41() //pehla unscheduled task jis ki in-degree 0 ho
    {
        for (int i = 0; i < currentLevel.graph.vertexCount; i++) {
            if (!scheduled41[i] && inDeg41[i] == 0) return i;
        }
        return -1;
    }

    int getNextBipNode42() //Bipartite BFS ke liye agla uncolored district return karega
    {
        while (qFront42 < qBack42 && color42[q42[qFront42]] != -1) {
            qFront42++;
        }
        if (qFront42 < qBack42) return q42[qFront42];

        for (int i = 0; i < currentLevel.graph.vertexCount; i++) {
            if (color42[i] == -1) {
                q42[qBack42++] = i;
                inQ42[i] = true;
                return i;
            }
        }
        return -1;
    }

    void assignTeam42(int teamColor) //district ko Team 1 ya Team 2 assign karega aur neighbor clash check karega
    {
        int u = getNextBipNode42();
        if (u == -1) return;

        AdjNode* cur = currentLevel.graph.adjHead[u];
        while (cur != nullptr) {
            if (color42[cur->to] == teamColor) {
                addMistake("Clash! Neighbor " + currentLevel.graph.vertices[cur->to].label + " is on that team.");
                return;
            }
            cur = cur->next;
        }

        color42[u] = teamColor;
        coloredCount42++;
        qFront42++;

        cur = currentLevel.graph.adjHead[u];
        while (cur != nullptr) {
            if (color42[cur->to] == -1 && !inQ42[cur->to]) {
                inQ42[cur->to] = true;
                q42[qBack42++] = cur->to;
            }
            cur = cur->next;
        }
        feedback = "Assigned " + currentLevel.graph.vertices[u].label + (teamColor == 0 ? " to Team 1." : " to Team 2.");
    }

    // ================= ACT 5 (BRIDGES & MAX FLOW) HELPERS =================

    bool isTrueArt51(int vId) //check karega ke vertex asli articulation point hai ya nahi
    {
        for (int i = 0; i < fullResult.cutVertexCount; i++) {
            if (fullResult.cutVertices[i] == vId) return true;
        }
        return false;
    }

    bool isTrueBridge51(int eId) //check karega ke edge asli bridge hai ya nahi
    {
        for (int i = 0; i < fullResult.chosenEdgeCount; i++) {
            if (fullResult.chosenEdges[i] == eId) return true;
        }
        return false;
    }

    bool pushAugmentingPath52() //Edmonds-Karp BFS se augmenting path dhoond kar bottleneck flow push karega
    {
        int src = currentLevel.startVertex;
        int snk = currentLevel.targetVertex;
        int V = currentLevel.graph.vertexCount;

        int par[Graph::MAX_VERTICES];
        for (int i = 0; i < V; i++) par[i] = -1;
        par[src] = -2;

        int q[Graph::MAX_VERTICES], f = 0, b = 0;
        q[b++] = src;

        while (f < b && par[snk] == -1) {
            int u = q[f++];
            for (int v = 0; v < V; v++) {
                if (par[v] == -1 && resCap52[u][v] > 0) {
                    par[v] = u;
                    q[b++] = v;
                }
            }
        }

        if (par[snk] == -1) {
            feedback = "No more augmenting paths! Now pick Min-Cut value.";
            return false;
        }

        //bottleneck capacity nikalega
        int bottleneck = GraphAlgorithms::INF;
        int cur = snk;
        while (cur != src) {
            int prev = par[cur];
            if (resCap52[prev][cur] < bottleneck) bottleneck = resCap52[prev][cur];
            cur = prev;
        }

        //residual capacities update karega aur path string banayega
        int pathNodes[20], pLen = 0;
        cur = snk;
        while (cur != src) {
            pathNodes[pLen++] = cur;
            int prev = par[cur];
            resCap52[prev][cur] -= bottleneck;
            resCap52[cur][prev] += bottleneck;
            cur = prev;
        }
        pathNodes[pLen++] = src;

        lastPath52 = "";
        for (int i = pLen - 1; i >= 0; i--) {
            lastPath52 += currentLevel.graph.vertices[pathNodes[i]].label;
            if (i > 0) lastPath52 += "->";
        }
        flow52 += bottleneck;
        feedback = "Pushed +" + to_string(bottleneck) + " flow along " + lastPath52;
        return true;
    }

public:
    LevelManager() : uf31(Graph::MAX_VERTICES) //starting values aur button bounds set karega
    {
        currentLevelIdx = 0;
        mistakes = 0;
        scoutMode = 0;
        levelWon = false;
        levelLost = false;
        lastScore.completed = false;
        lastScore.stars = 0;
        lastScore.heatUsed = 0;
        lastScore.heatLimit = 3;
        lastScore.mistakes = 0;
        lastScore.reason = "";

        repBtn[0] = sf::FloatRect(620.0f, 70.0f, 112.0f, 32.0f);
        repBtn[1] = sf::FloatRect(740.0f, 70.0f, 112.0f, 32.0f);
        repBtn[2] = sf::FloatRect(860.0f, 70.0f, 115.0f, 32.0f);

        ansBtn[0] = sf::FloatRect(30.0f, 462.0f, 175.0f, 38.0f);
        ansBtn[1] = sf::FloatRect(218.0f, 462.0f, 175.0f, 38.0f);
        ansBtn[2] = sf::FloatRect(406.0f, 462.0f, 175.0f, 38.0f);

        modeBtn[0] = sf::FloatRect(620.0f, 70.0f, 170.0f, 32.0f);
        modeBtn[1] = sf::FloatRect(800.0f, 70.0f, 175.0f, 32.0f);

        compBtn[0] = sf::FloatRect(150.0f, 452.0f, 45.0f, 34.0f);
        compBtn[1] = sf::FloatRect(205.0f, 452.0f, 45.0f, 34.0f);
        compBtn[2] = sf::FloatRect(260.0f, 452.0f, 45.0f, 34.0f);

        cycleBtn[0] = sf::FloatRect(425.0f, 452.0f, 65.0f, 34.0f);
        cycleBtn[1] = sf::FloatRect(500.0f, 452.0f, 65.0f, 34.0f);

        acceptBtn31 = sf::FloatRect(180.0f, 452.0f, 130.0f, 36.0f);
        skipBtn31 = sf::FloatRect(330.0f, 452.0f, 130.0f, 36.0f);

        reportCycleBtn41 = sf::FloatRect(195.0f, 452.0f, 185.0f, 36.0f);
        team1Btn42 = sf::FloatRect(150.0f, 452.0f, 145.0f, 36.0f);
        team2Btn42 = sf::FloatRect(315.0f, 452.0f, 145.0f, 36.0f);

        bridgeBtn51[0] = sf::FloatRect(140.0f, 452.0f, 155.0f, 36.0f);
        bridgeBtn51[1] = sf::FloatRect(310.0f, 452.0f, 155.0f, 36.0f);

        pushPathBtn52 = sf::FloatRect(30.0f, 452.0f, 140.0f, 36.0f);
        minCutBtn52[0] = sf::FloatRect(310.0f, 452.0f, 60.0f, 36.0f);
        minCutBtn52[1] = sf::FloatRect(380.0f, 452.0f, 60.0f, 36.0f);
        minCutBtn52[2] = sf::FloatRect(450.0f, 452.0f, 60.0f, 36.0f);
    }

    // ================= LEVEL START & RESET =================

    void startLevel(int idx) //selected level load aur uski gameplay state reset karega
    {
        if (!loadLevel(idx, currentLevel)) return;
        currentLevelIdx = idx;
        fullResult = runAlgo(currentLevelIdx, currentLevel);
        mistakes = 0;
        levelWon = false;
        levelLost = false;

        if (idx == 0) {
            repView = 0;
            inspectedNode = 0;
            qIndex = 0;
            feedback = "Inspect graph & representations, then answer Q1.";
        }
        else if (idx == 1) {
            compAnswer12 = -1;
            cycleAnswer12 = -1;
            resetScout12();
        }
        else if (idx == 2) {
            settledCount21 = 0;
            for (int i = 0; i < Graph::MAX_VERTICES; i++) {
                dist2[i] = GraphAlgorithms::INF;
                parent2[i] = -1;
                settled21[i] = false;
            }
            dist2[currentLevel.startVertex] = 0;
            feedback = "Click Gold node (smallest unsettled dist) to relax edges.";
        }
        else if (idx == 3) {
            passNum22 = 0;
            negCycleFound22 = false;
            negCycleAnswer22 = -1;
            for (int i = 0; i < Graph::MAX_VERTICES; i++) {
                dist2[i] = GraphAlgorithms::INF;
                parent2[i] = -1;
            }
            dist2[currentLevel.startVertex] = 0;
            feedback = "Click STEP to run Pass 1 of Bellman-Ford.";
        }
        else if (idx == 4) {
            kruStep31 = 0;
            mstCost3 = 0;
            mstCount3 = 0;
            uf31.init(currentLevel.graph.vertexCount);
            for (int i = 0; i < Graph::MAX_EDGES; i++) edgeState3[i] = 0;
            for (int i = 0; i < currentLevel.graph.edgeCount; i++) sortedEdges31[i] = i;

            //edges ko weight ke ascending order mein sort karega
            for (int i = 0; i < currentLevel.graph.edgeCount; i++) {
                for (int j = i + 1; j < currentLevel.graph.edgeCount; j++) {
                    if (currentLevel.graph.edges[sortedEdges31[j]].weight < currentLevel.graph.edges[sortedEdges31[i]].weight) {
                        int tmp = sortedEdges31[i];
                        sortedEdges31[i] = sortedEdges31[j];
                        sortedEdges31[j] = tmp;
                    }
                }
            }
            if (currentLevel.graph.edgeCount > 0) {
                edgeState3[currentLevel.graph.edges[sortedEdges31[0]].id] = 1;
            }
            feedback = "Check Gold edge: ACCEPT if different groups, SKIP if cycle.";
        }
        else if (idx == 5) {
            mstCost3 = 0;
            mstCount3 = 0;
            inTreeCount32 = 1;
            for (int i = 0; i < Graph::MAX_EDGES; i++) edgeState3[i] = 0;
            for (int i = 0; i < Graph::MAX_VERTICES; i++) inTree32[i] = false;
            inTree32[currentLevel.startVertex] = true;
            feedback = "Click Gold outside node (cheapest crossing edge).";
        }
        else if (idx == 6) {
            topoCount41 = 0;
            for (int i = 0; i < Graph::MAX_VERTICES; i++) {
                inDeg41[i] = 0;
                scheduled41[i] = false;
            }
            for (int i = 0; i < currentLevel.graph.edgeCount; i++) {
                inDeg41[currentLevel.graph.edges[i].to]++;
            }
            feedback = "Click any Gold task (in-degree 0) to schedule it first.";
        }
        else if (idx == 7) {
            qFront42 = 0;
            qBack42 = 0;
            coloredCount42 = 0;
            for (int i = 0; i < Graph::MAX_VERTICES; i++) {
                color42[i] = -1;
                inQ42[i] = false;
            }
            if (currentLevel.graph.vertexCount > 0) {
                q42[qBack42++] = 0;
                inQ42[0] = true;
            }
            feedback = "Assign Gold district to TEAM 1 or TEAM 2 (no neighbor clash).";
        }
        else if (idx == 8) {
            foundArt51 = 0;
            foundBridge51 = 0;
            for (int i = 0; i < Graph::MAX_VERTICES; i++) markedArt51[i] = false;
            for (int i = 0; i < Graph::MAX_EDGES; i++) markedBridge51[i] = false;
            feedback = "Click critical district (Articulation) & Bridge buttons.";
        }
        else if (idx == 9) {
            flow52 = 0;
            minCutAns52 = -1;
            lastPath52 = "(none yet)";
            for (int i = 0; i < Graph::MAX_VERTICES; i++) {
                for (int j = 0; j < Graph::MAX_VERTICES; j++) resCap52[i][j] = 0;
            }
            for (int i = 0; i < currentLevel.graph.edgeCount; i++) {
                resCap52[currentLevel.graph.edges[i].from][currentLevel.graph.edges[i].to] += currentLevel.graph.edges[i].capacity;
            }
            feedback = "Click PUSH PATH (or STEP), then verify Min-Cut value.";
        }
    }

    // ================= PLAYER CONTROLS (RUN / STEP / CLICK) =================

    void handleRun() //RUN button dabane par poora algorithm auto chalayega
    {
        if (currentLevelIdx == 1) {
            int guard = 0;
            while (getNextExpected12() != -1 && guard < 100) { doOneStep12(); guard++; }
        }
        else if (currentLevelIdx == 2) {
            int u = getNextDijkstraNode();
            while (u != -1) { settleDijkstraNode(u); u = getNextDijkstraNode(); }
        }
        else if (currentLevelIdx == 3) {
            while (passNum22 < currentLevel.graph.vertexCount) doBellmanFordPass();
        }
        else if (currentLevelIdx == 4) {
            while (kruStep31 < currentLevel.graph.edgeCount) {
                Edge e = currentLevel.graph.edges[sortedEdges31[kruStep31]];
                doKruskalDecision(uf31.find(e.from) != uf31.find(e.to));
            }
        }
        else if (currentLevelIdx == 5) {
            while (inTreeCount32 < currentLevel.graph.vertexCount) doPrimStep();
        }
        else if (currentLevelIdx == 6) {
            int u = getFirstReadyTask41();
            while (u != -1) { scheduleTask41(u); u = getFirstReadyTask41(); }
        }
        else if (currentLevelIdx == 7) {
            int u = getNextBipNode42();
            while (u != -1) { assignTeam42((fullResult.color[u] == 1) ? 1 : 0); u = getNextBipNode42(); }
        }
        else if (currentLevelIdx == 8) {
            for (int i = 0; i < fullResult.cutVertexCount; i++) {
                if (!markedArt51[fullResult.cutVertices[i]]) { markedArt51[fullResult.cutVertices[i]] = true; foundArt51++; }
            }
            for (int i = 0; i < fullResult.chosenEdgeCount; i++) {
                if (!markedBridge51[fullResult.chosenEdges[i]]) { markedBridge51[fullResult.chosenEdges[i]] = true; foundBridge51++; }
            }
        }
        else if (currentLevelIdx == 9) {
            while (pushAugmentingPath52()) {}
        }
        checkAutoComplete();
    }

    void handleStep() //STEP button dabane par ek step aage badhayega
    {
        if (currentLevelIdx == 1) doOneStep12();
        else if (currentLevelIdx == 2) {
            int u = getNextDijkstraNode();
            if (u != -1) settleDijkstraNode(u);
        }
        else if (currentLevelIdx == 3) doBellmanFordPass();
        else if (currentLevelIdx == 4) {
            if (kruStep31 < currentLevel.graph.edgeCount) {
                Edge e = currentLevel.graph.edges[sortedEdges31[kruStep31]];
                doKruskalDecision(uf31.find(e.from) != uf31.find(e.to));
            }
        }
        else if (currentLevelIdx == 5) doPrimStep();
        else if (currentLevelIdx == 6) {
            int u = getFirstReadyTask41();
            if (u != -1) scheduleTask41(u);
        }
        else if (currentLevelIdx == 7) {
            int u = getNextBipNode42();
            if (u != -1) assignTeam42((fullResult.color[u] == 1) ? 1 : 0);
        }
        else if (currentLevelIdx == 8) {
            bool did = false;
            for (int i = 0; i < fullResult.cutVertexCount && !did; i++) {
                int v = fullResult.cutVertices[i];
                if (!markedArt51[v]) {
                    markedArt51[v] = true;
                    foundArt51++;
                    feedback = "Found Articulation Point: " + currentLevel.graph.vertices[v].label;
                    did = true;
                }
            }
            for (int i = 0; i < fullResult.chosenEdgeCount && !did; i++) {
                int e = fullResult.chosenEdges[i];
                if (!markedBridge51[e]) {
                    markedBridge51[e] = true;
                    foundBridge51++;
                    feedback = "Found Bridge: E" + to_string(e);
                    did = true;
                }
            }
        }
        else if (currentLevelIdx == 9) pushAugmentingPath52();

        checkAutoComplete();
    }

    void finishNow() //COMPLETE button dabane par current result evaluate karega
    {
        evaluateAndEnd(isLevelSolved());
    }

    void handleBoardClick(float mx, float my, const Renderer& renderer) //graph nodes aur level options par mouse click handle karega
    {
        sf::Vector2f pt(mx, my);

        if (currentLevelIdx == 0) { //Level 1.1: Map the City
            for (int i = 0; i < 3; i++) if (repBtn[i].contains(pt)) repView = i;
            int v = renderer.getClickedVertex(currentLevel.graph, mx, my);
            if (v != -1) inspectedNode = v;
            if (qIndex < 3) {
                int correctOpt = (qIndex == 0) ? 1 : 0;
                for (int i = 0; i < 3; i++) {
                    if (ansBtn[i].contains(pt)) {
                        if (i == correctOpt) {
                            qIndex++;
                            feedback = "Correct! Answer Q" + to_string(qIndex + 1);
                        }
                        else {
                            addMistake("Wrong answer! Check the graph & panel.");
                        }
                    }
                }
            }
        }
        else if (currentLevelIdx == 1) { //Level 1.2: Scout the Districts
            if (modeBtn[0].contains(pt)) { scoutMode = 0; resetScout12(); }
            else if (modeBtn[1].contains(pt)) { scoutMode = 1; resetScout12(); }
            else if (cycleBtn[0].contains(pt)) cycleAnswer12 = 1;
            else if (cycleBtn[1].contains(pt)) cycleAnswer12 = 0;
            else {
                bool hitComp = false;
                for (int i = 0; i < 3; i++) {
                    if (compBtn[i].contains(pt)) { compAnswer12 = i + 1; hitComp = true; }
                }
                if (!hitComp) {
                    int clicked = renderer.getClickedVertex(currentLevel.graph, mx, my);
                    if (clicked != -1) {
                        int exp = getNextExpected12();
                        if (exp == -2) {
                            if (!visited12[clicked]) {
                                compFound12++;
                                visitVertex12(clicked);
                                feedback = "Started Component #" + to_string(compFound12);
                            }
                            else addMistake("Already visited! Pick an unvisited node.");
                        }
                        else if (clicked == exp) {
                            if (scoutMode == 0) qFront12++;
                            else stTop12--;
                            visitVertex12(clicked);
                            feedback = "Visited " + currentLevel.graph.vertices[clicked].label;
                        }
                        else if (exp != -1) {
                            addMistake("Wrong node! Pick Gold (" + currentLevel.graph.vertices[exp].label + ").");
                        }
                    }
                }
            }
        }
        else if (currentLevelIdx == 2) { //Level 2.1: Dijkstra
            int clicked = renderer.getClickedVertex(currentLevel.graph, mx, my);
            if (clicked != -1) {
                int exp = getNextDijkstraNode();
                if (clicked == exp) settleDijkstraNode(clicked);
                else if (exp != -1) addMistake("Wrong! Pick smallest unsettled dist (" + currentLevel.graph.vertices[exp].label + ").");
            }
        }
        else if (currentLevelIdx == 3) { //Level 2.2: Bellman-Ford
            if (cycleBtn[0].contains(pt)) negCycleAnswer22 = 1;
            else if (cycleBtn[1].contains(pt)) negCycleAnswer22 = 0;
        }
        else if (currentLevelIdx == 4) { //Level 3.1: Kruskal
            if (acceptBtn31.contains(pt)) doKruskalDecision(true);
            else if (skipBtn31.contains(pt)) doKruskalDecision(false);
        }
        else if (currentLevelIdx == 5) { //Level 3.2: Prim
            int clicked = renderer.getClickedVertex(currentLevel.graph, mx, my);
            if (clicked != -1) {
                int eId, expV, w;
                getBestPrimCrossing(eId, expV, w);
                if (clicked == expV) doPrimStep();
                else if (expV != -1) addMistake("Wrong! Pick cheapest crossing node (" + currentLevel.graph.vertices[expV].label + ").");
            }
        }
        else if (currentLevelIdx == 6) { //Level 4.1: Topological Sort
            if (reportCycleBtn41.contains(pt)) {
                if (getFirstReadyTask41() != -1 || topoCount41 == currentLevel.graph.vertexCount) {
                    addMistake("No cycle! Tasks with in-degree 0 exist.");
                }
            }
            else {
                int clicked = renderer.getClickedVertex(currentLevel.graph, mx, my);
                if (clicked != -1 && !scheduled41[clicked]) {
                    if (inDeg41[clicked] == 0) scheduleTask41(clicked);
                    else addMistake("Locked! " + currentLevel.graph.vertices[clicked].label + " has prerequisites.");
                }
            }
        }
        else if (currentLevelIdx == 7) { //Level 4.2: Bipartite
            if (team1Btn42.contains(pt)) assignTeam42(0);
            else if (team2Btn42.contains(pt)) assignTeam42(1);
        }
        else if (currentLevelIdx == 8) { //Level 5.1: Bridges & Articulation Points
            bool hitBridgeBtn = false;
            for (int i = 0; i < 2; i++) {
                if (bridgeBtn51[i].contains(pt)) {
                    hitBridgeBtn = true;
                    if (markedBridge51[i]) feedback = "Bridge E" + to_string(i) + " already marked.";
                    else if (isTrueBridge51(i)) {
                        markedBridge51[i] = true;
                        foundBridge51++;
                        feedback = "Correct! Street E" + to_string(i) + " is a Bridge.";
                    }
                    else addMistake("E" + to_string(i) + " is not a bridge!");
                }
            }
            if (!hitBridgeBtn) {
                int clicked = renderer.getClickedVertex(currentLevel.graph, mx, my);
                if (clicked != -1) {
                    if (markedArt51[clicked]) feedback = "Already marked as Articulation Point.";
                    else if (isTrueArt51(clicked)) {
                        markedArt51[clicked] = true;
                        foundArt51++;
                        feedback = "Correct! " + currentLevel.graph.vertices[clicked].label + " is an Articulation Point.";
                    }
                    else addMistake("Wrong! Removing " + currentLevel.graph.vertices[clicked].label + " does not split the city.");
                }
            }
        }
        else if (currentLevelIdx == 9) { //Level 5.2: Edmonds-Karp Max Flow
            if (pushPathBtn52.contains(pt)) {
                pushAugmentingPath52();
            }
            else {
                int opts[3] = { 3, 5, 6 };
                for (int i = 0; i < 3; i++) {
                    if (minCutBtn52[i].contains(pt)) {
                        minCutAns52 = opts[i];
                        if (minCutAns52 != currentLevel.referenceValue) {
                            addMistake("Wrong Min-Cut! Max Flow must equal Min-Cut.");
                        }
                        else {
                            feedback = "Min-Cut = 5 selected! Matches Max Flow.";
                        }
                    }
                }
            }
        }

        checkAutoComplete();
    }

    // ================= GAMEPLAY RENDERING =================

    void drawGameplay(sf::RenderWindow& window, const sf::Font& font,
        Renderer& renderer, StatePanel& statePanel) //active level ka graph, HUD aur state panel draw karega
    {
        //Top HUD bar
        string budgetStr = "Mistakes: " + to_string(mistakes) + "/3";
        if (currentLevel.isRouteLevel) {
            int budget = ScoreManager::computeRouteHeatBudget(currentLevel.referenceValue);
            int curCost = (dist2[currentLevel.targetVertex] < GraphAlgorithms::INF) ? dist2[currentLevel.targetVertex] : 0;
            budgetStr = "Heat: " + to_string(curCost + mistakes * 2) + "/" + to_string(budget) + " | Mistakes: " + to_string(mistakes);
        }

        sf::Text topText;
        topText.setFont(font);
        topText.setString(currentLevel.code + " " + currentLevel.title + " (" + currentLevel.algoName + ")   " + budgetStr);
        topText.setCharacterSize(20);
        topText.setFillColor(sf::Color(255, 120, 120));
        topText.setPosition(sf::Vector2f(30.0f, 22.0f));
        window.draw(topText);

        sf::Text instText;
        instText.setFont(font);
        instText.setString(currentLevel.instruction);
        instText.setCharacterSize(16);
        instText.setFillColor(sf::Color(210, 218, 230));
        instText.setPosition(sf::Vector2f(30.0f, 50.0f));
        window.draw(instText);

        if (currentLevelIdx == 0) {
            int nodeState[Graph::MAX_VERTICES] = { 0 };
            nodeState[inspectedNode] = 2;
            AdjNode* cur = currentLevel.graph.adjHead[inspectedNode];
            while (cur != nullptr) { nodeState[cur->to] = 1; cur = cur->next; }

            renderer.drawGraphWithStates(window, font, currentLevel.graph, nodeState);
            drawSmallBtn(window, font, repBtn[0], "ADJ LIST", repView == 0);
            drawSmallBtn(window, font, repBtn[1], "MATRIX", repView == 1);
            drawSmallBtn(window, font, repBtn[2], "EDGE LIST", repView == 2);

            string body = "";
            if (repView == 0) {
                body += "Adjacency List:\n";
                for (int i = 0; i < currentLevel.graph.vertexCount; i++) {
                    body += to_string(i) + "(" + currentLevel.graph.vertices[i].label + "): ";
                    AdjNode* p = currentLevel.graph.adjHead[i];
                    while (p != nullptr) { body += to_string(p->to) + " "; p = p->next; }
                    body += "\n";
                }
            }
            else if (repView == 1) {
                body += "Adjacency Matrix:\n   0 1 2 3\n";
                int mat[10][10] = { { 0 } };
                for (int i = 0; i < currentLevel.graph.edgeCount; i++) {
                    mat[currentLevel.graph.edges[i].from][currentLevel.graph.edges[i].to] = 1;
                    if (!currentLevel.graph.edges[i].directed) mat[currentLevel.graph.edges[i].to][currentLevel.graph.edges[i].from] = 1;
                }
                for (int r = 0; r < currentLevel.graph.vertexCount; r++) {
                    body += to_string(r) + ": ";
                    for (int c = 0; c < currentLevel.graph.vertexCount; c++) body += to_string(mat[r][c]) + " ";
                    body += "\n";
                }
            }
            else {
                body += "Edge List:\n";
                for (int i = 0; i < currentLevel.graph.edgeCount; i++) {
                    body += "E" + to_string(currentLevel.graph.edges[i].id) + ": " +
                        to_string(currentLevel.graph.edges[i].from) + "-" + to_string(currentLevel.graph.edges[i].to) +
                        " (w=" + to_string(currentLevel.graph.edges[i].weight) + ")\n";
                }
            }
            body += "\nSelected: " + currentLevel.graph.vertices[inspectedNode].label +
                " | Degree: " + to_string(currentLevel.graph.degree(inspectedNode)) + "\n\n" + feedback;
            statePanel.drawCustom(window, font, "GRAPH REPRESENTATION", body);

            string qText = "All 3 Solved!";
            string opts[3] = { "-", "-", "-" };
            if (qIndex == 0) { qText = "Q1/3: Degree of Vault (0)?"; opts[0] = "1"; opts[1] = "2"; opts[2] = "3"; }
            else if (qIndex == 1) { qText = "Q2/3: Neighbors of Vault (0)?"; opts[0] = "Plaza & Alley"; opts[1] = "Plaza & Airfield"; opts[2] = "Alley & Airfield"; }
            else if (qIndex == 2) { qText = "Q3/3: Matrix[1][2] (Plaza-Alley)?"; opts[0] = "0 (No Road)"; opts[1] = "1 (Road)"; opts[2] = "4 (Weight)"; }

            sf::Text qt;
            qt.setFont(font);
            qt.setString(qText);
            qt.setCharacterSize(16);
            qt.setFillColor(sf::Color(255, 220, 120));
            qt.setPosition(sf::Vector2f(30.0f, 434.0f));
            window.draw(qt);
            if (qIndex < 3) {
                for (int i = 0; i < 3; i++) drawSmallBtn(window, font, ansBtn[i], opts[i], false);
            }
        }
        else if (currentLevelIdx == 1) {
            int nodeState[Graph::MAX_VERTICES] = { 0 };
            int nextExp = getNextExpected12();
            for (int i = 0; i < currentLevel.graph.vertexCount; i++) {
                if (visited12[i]) nodeState[i] = 3;
                else if (i == nextExp) nodeState[i] = 2;
                else if (inCont12[i]) nodeState[i] = 1;
            }
            renderer.drawGraphWithStates(window, font, currentLevel.graph, nodeState);
            drawSmallBtn(window, font, modeBtn[0], "BFS (QUEUE)", scoutMode == 0);
            drawSmallBtn(window, font, modeBtn[1], "DFS (STACK)", scoutMode == 1);

            string body = (scoutMode == 0) ? "Mode: BFS\nQueue: " : "Mode: DFS\nStack: ";
            if (scoutMode == 0) {
                if (qFront12 >= qBack12) body += "(empty)";
                for (int i = qFront12; i < qBack12; i++) body += currentLevel.graph.vertices[q12[i]].label + " ";
            }
            else {
                cleanStack12();
                if (stTop12 == 0) body += "(empty)";
                for (int i = 0; i < stTop12; i++) if (!visited12[st12[i]]) body += currentLevel.graph.vertices[st12[i]].label + " ";
            }
            body += "\n\nVisited (" + to_string(orderCount12) + "/" + to_string(currentLevel.graph.vertexCount) + ")";
            body += "\nComponents: " + to_string(compFound12);
            body += "\nCycle: " + string(cycleFound12 ? "YES" : "No yet") + "\n\n" + feedback;
            statePanel.drawCustom(window, font, "SCOUTING STATE", body);

            sf::Text cLbl; cLbl.setFont(font); cLbl.setString("Components:"); cLbl.setCharacterSize(16);
            cLbl.setFillColor(sf::Color(255, 220, 120)); cLbl.setPosition(sf::Vector2f(30.0f, 458.0f)); window.draw(cLbl);
            for (int i = 0; i < 3; i++) drawSmallBtn(window, font, compBtn[i], to_string(i + 1), compAnswer12 == (i + 1));

            sf::Text cyLbl; cyLbl.setFont(font); cyLbl.setString("Cycle?:"); cyLbl.setCharacterSize(16);
            cyLbl.setFillColor(sf::Color(255, 220, 120)); cyLbl.setPosition(sf::Vector2f(350.0f, 458.0f)); window.draw(cyLbl);
            drawSmallBtn(window, font, cycleBtn[0], "YES", cycleAnswer12 == 1);
            drawSmallBtn(window, font, cycleBtn[1], "NO", cycleAnswer12 == 0);
        }
        else if (currentLevelIdx == 2) {
            int nodeState[Graph::MAX_VERTICES] = { 0 };
            int nextU = getNextDijkstraNode();
            for (int i = 0; i < currentLevel.graph.vertexCount; i++) {
                if (settled21[i]) nodeState[i] = 3;
                else if (i == nextU) nodeState[i] = 2;
                else if (dist2[i] < GraphAlgorithms::INF) nodeState[i] = 1;
            }
            renderer.drawGraphWithStates(window, font, currentLevel.graph, nodeState);

            string body = "Distance Table (Dijkstra):\n";
            for (int i = 0; i < currentLevel.graph.vertexCount; i++) {
                body += "  " + currentLevel.graph.vertices[i].label + ": " +
                    ((dist2[i] == GraphAlgorithms::INF) ? "INF" : to_string(dist2[i])) +
                    (settled21[i] ? " [Settled]\n" : "\n");
            }
            body += "\n" + feedback;
            statePanel.drawCustom(window, font, "DIJKSTRA STATE", body);
        }
        else if (currentLevelIdx == 3) {
            int nodeState[Graph::MAX_VERTICES] = { 0 };
            for (int i = 0; i < currentLevel.graph.vertexCount; i++) {
                if (dist2[i] < GraphAlgorithms::INF) nodeState[i] = (passNum22 >= currentLevel.graph.vertexCount) ? 3 : 1;
            }
            nodeState[currentLevel.startVertex] = 2;
            renderer.drawGraphWithStates(window, font, currentLevel.graph, nodeState);

            int V = currentLevel.graph.vertexCount;
            string body = "Bellman-Ford Pass: " + to_string(passNum22) + " / " + to_string(V) + "\n\nDistances:\n";
            for (int i = 0; i < V; i++) {
                body += "  " + currentLevel.graph.vertices[i].label + ": " + ((dist2[i] == GraphAlgorithms::INF) ? "INF\n" : (to_string(dist2[i]) + "\n"));
            }
            body += "\nNeg Cycle Found: " + string(negCycleFound22 ? "YES" : "No") + "\n\n" + feedback;
            statePanel.drawCustom(window, font, "BELLMAN-FORD STATE", body);

            sf::Text cyLbl; cyLbl.setFont(font); cyLbl.setString("Source-Reachable Neg Cycle?:"); cyLbl.setCharacterSize(16);
            cyLbl.setFillColor(sf::Color(255, 220, 120)); cyLbl.setPosition(sf::Vector2f(175.0f, 458.0f)); window.draw(cyLbl);
            drawSmallBtn(window, font, cycleBtn[0], "YES", negCycleAnswer22 == 1);
            drawSmallBtn(window, font, cycleBtn[1], "NO", negCycleAnswer22 == 0);
        }
        else if (currentLevelIdx == 4) {
            int nodeState[Graph::MAX_VERTICES] = { 0 };
            if (kruStep31 < currentLevel.graph.edgeCount) {
                Edge curE = currentLevel.graph.edges[sortedEdges31[kruStep31]];
                nodeState[curE.from] = 2;
                nodeState[curE.to] = 2;
            }
            renderer.drawGraphWithStates(window, font, currentLevel.graph, nodeState, edgeState3);

            string body = "Sorted Edges (Kruskal):\n";
            for (int i = 0; i < currentLevel.graph.edgeCount; i++) {
                Edge e = currentLevel.graph.edges[sortedEdges31[i]];
                string stStr = (edgeState3[e.id] == 2) ? "[OK]" : ((edgeState3[e.id] == 3) ? "[SKIP]" : (i == kruStep31 ? "[NOW]" : ""));
                body += "  E" + to_string(e.id) + " (" + to_string(e.from) + "-" + to_string(e.to) + ", w=" + to_string(e.weight) + ") " + stStr + "\n";
            }
            body += "\nMST Edges: " + to_string(mstCount3) + "/" + to_string(currentLevel.graph.vertexCount - 1) + "\nTotal Cost: " + to_string(mstCost3) + "\n\n" + feedback;
            statePanel.drawCustom(window, font, "KRUSKAL + UNION-FIND", body);

            drawSmallBtn(window, font, acceptBtn31, "ACCEPT EDGE", false);
            drawSmallBtn(window, font, skipBtn31, "SKIP (CYCLE)", false);
        }
        else if (currentLevelIdx == 5) {
            int nodeState[Graph::MAX_VERTICES] = { 0 };
            int eId, expV, w;
            getBestPrimCrossing(eId, expV, w);
            int tempEdgeState[Graph::MAX_EDGES];
            for (int i = 0; i < Graph::MAX_EDGES; i++) tempEdgeState[i] = edgeState3[i];
            if (eId != -1) tempEdgeState[eId] = 1;

            for (int i = 0; i < currentLevel.graph.vertexCount; i++) {
                if (inTree32[i]) nodeState[i] = 3;
                else if (i == expV) nodeState[i] = 2;
            }
            renderer.drawGraphWithStates(window, font, currentLevel.graph, nodeState, tempEdgeState);

            string body = "Prim's Tree (from Vault 0):\nIn Tree (" + to_string(inTreeCount32) + "/" + to_string(currentLevel.graph.vertexCount) + "):\n  ";
            for (int i = 0; i < currentLevel.graph.vertexCount; i++) if (inTree32[i]) body += currentLevel.graph.vertices[i].label + " ";
            body += "\n\nNext Cheapest Crossing:\n  " + (expV != -1 ? (currentLevel.graph.vertices[expV].label + " (w=" + to_string(w) + ")") : "(Done)");
            body += "\n\nTotal MST Cost: " + to_string(mstCost3) + "\n\n" + feedback;
            statePanel.drawCustom(window, font, "PRIM'S MST STATE", body);
        }
        else if (currentLevelIdx == 6) {
            int nodeState[Graph::MAX_VERTICES] = { 0 };
            for (int i = 0; i < currentLevel.graph.vertexCount; i++) {
                if (scheduled41[i]) nodeState[i] = 3;
                else if (inDeg41[i] == 0) nodeState[i] = 2;
            }
            renderer.drawGraphWithStates(window, font, currentLevel.graph, nodeState);

            string body = "In-Degrees (Kahn's Algo):\n";
            for (int i = 0; i < currentLevel.graph.vertexCount; i++) {
                body += "  " + currentLevel.graph.vertices[i].label + ": " + (scheduled41[i] ? "[DONE]\n" : ("in-deg = " + to_string(inDeg41[i]) + "\n"));
            }
            body += "\nScheduled Order:\n  ";
            for (int i = 0; i < topoCount41; i++) {
                body += currentLevel.graph.vertices[topoOrder41[i]].label;
                if (i + 1 < topoCount41) body += " -> ";
            }
            body += "\n\n" + feedback;
            statePanel.drawCustom(window, font, "TOPOLOGICAL SORT", body);

            drawSmallBtn(window, font, reportCycleBtn41, "REPORT CYCLE", false);
        }
        else if (currentLevelIdx == 7) {
            int nodeState[Graph::MAX_VERTICES] = { 0 };
            int curV = getNextBipNode42();
            for (int i = 0; i < currentLevel.graph.vertexCount; i++) {
                if (color42[i] == 0) nodeState[i] = 1;
                else if (color42[i] == 1) nodeState[i] = 3;
                else if (i == curV) nodeState[i] = 2;
            }
            renderer.drawGraphWithStates(window, font, currentLevel.graph, nodeState);

            string body = "Crew Assignment (2-Coloring):\n";
            for (int i = 0; i < currentLevel.graph.vertexCount; i++) {
                string teamStr = (color42[i] == 0) ? "Team 1 (Blue)" : ((color42[i] == 1) ? "Team 2 (Green)" : "Unassigned");
                body += "  " + currentLevel.graph.vertices[i].label + ": " + teamStr + "\n";
            }
            body += "\nAssigned: " + to_string(coloredCount42) + "/" + to_string(currentLevel.graph.vertexCount) + "\n\n" + feedback;
            statePanel.drawCustom(window, font, "BIPARTITE CHECK", body);

            drawSmallBtn(window, font, team1Btn42, "TEAM 1 (BLUE)", false);
            drawSmallBtn(window, font, team2Btn42, "TEAM 2 (GREEN)", false);
        }
        else if (currentLevelIdx == 8) {
            int nodeState[Graph::MAX_VERTICES] = { 0 };
            int eState51[Graph::MAX_EDGES] = { 0 };
            for (int i = 0; i < currentLevel.graph.vertexCount; i++) if (markedArt51[i]) nodeState[i] = 3;
            for (int i = 0; i < currentLevel.graph.edgeCount; i++) if (markedBridge51[i]) eState51[i] = 2;
            renderer.drawGraphWithStates(window, font, currentLevel.graph, nodeState, eState51);

            string body = "Weak Points Progress:\n";
            body += "  Articulation Points: " + to_string(foundArt51) + " / " + to_string(fullResult.cutVertexCount) + "\n";
            body += "  Bridges: " + to_string(foundBridge51) + " / " + to_string(fullResult.chosenEdgeCount) + "\n\n" + feedback;
            statePanel.drawCustom(window, font, "WEAK POINTS (TARJAN)", body);

            drawSmallBtn(window, font, bridgeBtn51[0], "BRIDGE E0 (0-1)", markedBridge51[0]);
            drawSmallBtn(window, font, bridgeBtn51[1], "BRIDGE E1 (1-2)", markedBridge51[1]);
        }
        else if (currentLevelIdx == 9) {
            int nodeState[Graph::MAX_VERTICES] = { 0 };
            int eState52[Graph::MAX_EDGES] = { 0 };
            nodeState[currentLevel.startVertex] = 2;
            nodeState[currentLevel.targetVertex] = (flow52 == currentLevel.referenceValue) ? 3 : 1;
            for (int i = 0; i < currentLevel.graph.edgeCount; i++) {
                Edge e = currentLevel.graph.edges[i];
                if (resCap52[e.from][e.to] < e.capacity) eState52[e.id] = 2;
            }
            renderer.drawGraphWithStates(window, font, currentLevel.graph, nodeState, eState52);

            string body = "Edmonds-Karp Max Flow:\n";
            body += "  Current Flow: " + to_string(flow52) + "\n";
            body += "  Last Path: " + lastPath52 + "\n\nStreets (used / cap):\n";
            for (int i = 0; i < currentLevel.graph.edgeCount; i++) {
                Edge e = currentLevel.graph.edges[i];
                body += "  " + currentLevel.graph.vertices[e.from].label + "->" + currentLevel.graph.vertices[e.to].label +
                    ": " + to_string(e.capacity - resCap52[e.from][e.to]) + "/" + to_string(e.capacity) + "\n";
            }
            body += "\n" + feedback;
            statePanel.drawCustom(window, font, "ESCAPE CAPACITY", body);

            drawSmallBtn(window, font, pushPathBtn52, "PUSH PATH", false);
            sf::Text mcLbl; mcLbl.setFont(font); mcLbl.setString("Min-Cut ="); mcLbl.setCharacterSize(16);
            mcLbl.setFillColor(sf::Color(255, 220, 120)); mcLbl.setPosition(sf::Vector2f(220.0f, 458.0f)); window.draw(mcLbl);
            int opts[3] = { 3, 5, 6 };
            for (int i = 0; i < 3; i++) drawSmallBtn(window, font, minCutBtn52[i], to_string(opts[i]), minCutAns52 == opts[i]);
        }
    }

    string getResultMessage() const //result screen par show hone wala short summary text dega
    {
        if (currentLevelIdx == 0) return (qIndex >= 3) ? "Representations & degree/neighbors verified." : "Answer all 3 questions first.";
        if (currentLevelIdx == 1) return "Visited " + to_string(orderCount12) + " | Components=" + to_string(compFound12) + " | Cycle=" + (cycleFound12 ? "Yes" : "No");
        if (currentLevelIdx == 2) return "Shortest path cost = " + to_string(dist2[currentLevel.targetVertex]);
        if (currentLevelIdx == 3) return "Bellman-Ford dist = " + to_string(dist2[currentLevel.targetVertex]) + " | Neg Cycle=" + (negCycleFound22 ? "Yes" : "No");
        if (currentLevelIdx == 4) return "Kruskal MST edges=" + to_string(mstCount3) + " | Cost=" + to_string(mstCost3);
        if (currentLevelIdx == 5) return "Prim MST nodes=" + to_string(inTreeCount32) + " | Cost=" + to_string(mstCost3);
        if (currentLevelIdx == 6) return "Valid DAG order scheduled (" + to_string(topoCount41) + " tasks).";
        if (currentLevelIdx == 7) return "Valid 2-coloring completed (Bipartite).";
        if (currentLevelIdx == 8) return "Found " + to_string(foundArt51) + " Articulation Point & " + to_string(foundBridge51) + " Bridges.";
        if (currentLevelIdx == 9) return "Max Flow = " + to_string(flow52) + " = Min-Cut (" + to_string(minCutAns52) + ").";
        return fullResult.message;
    }

    // ================= 10 PREDEFINED CITY LEVELS =================

    static bool loadLevel(int index, LevelInfo& outLevel) //10 predefined city graphs load karega
    {
        if (index < 0 || index >= TOTAL_LEVELS) return false;

        outLevel.graph.clear();
        outLevel.levelNumber = index + 1;
        outLevel.startVertex = 0;
        outLevel.targetVertex = -1;
        outLevel.referenceValue = 0;
        outLevel.isRouteLevel = false;

        if (index == 0) { //Level 1.1: Map the City
            outLevel.act = 1;
            outLevel.code = "1.1";
            outLevel.title = "Map the City";
            outLevel.algoName = "Graph Representations";
            outLevel.instruction = "Inspect Vault 0 and its streets check degree and neighbors";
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
        else if (index == 1) { //Level 1.2: Scout the Districts
            outLevel.act = 1;
            outLevel.code = "1.2";
            outLevel.title = "Scout the Districts";
            outLevel.algoName = "BFS and DFS";
            outLevel.instruction = "Click Gold node to scout, then pick Components & Cycle.";
            outLevel.targetVertex = 4;
            outLevel.referenceValue = 2;

            outLevel.graph.addVertex(0, "Vault", 90.0f, 175.0f);
            outLevel.graph.addVertex(1, "Market", 220.0f, 115.0f);
            outLevel.graph.addVertex(2, "Station", 220.0f, 240.0f);
            outLevel.graph.addVertex(3, "Bridge", 360.0f, 175.0f);
            outLevel.graph.addVertex(4, "Airfield", 500.0f, 175.0f);
            outLevel.graph.addVertex(5, "Dock", 170.0f, 355.0f);
            outLevel.graph.addVertex(6, "Hideout", 350.0f, 355.0f);

            outLevel.graph.addEdge(0, 0, 1, 1, 0, false);
            outLevel.graph.addEdge(1, 1, 2, 1, 0, false);
            outLevel.graph.addEdge(2, 2, 0, 1, 0, false);
            outLevel.graph.addEdge(3, 1, 3, 1, 0, false);
            outLevel.graph.addEdge(4, 3, 4, 1, 0, false);
            outLevel.graph.addEdge(5, 5, 6, 1, 0, false);
        }
        else if (index == 2) { //Level 2.1: Fastest Escape (Dijkstra)
            outLevel.act = 2;
            outLevel.code = "2.1";
            outLevel.title = "Fastest Escape";
            outLevel.algoName = "Dijkstra";
            outLevel.instruction = "Find lowest cost escape route from Vault 0 to Airfield 3";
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
        else if (index == 3) { //Level 2.2: Toll Trap (Bellman-Ford)
            outLevel.act = 2;
            outLevel.code = "2.2";
            outLevel.title = "Toll Trap";
            outLevel.algoName = "Bellman-Ford";
            outLevel.instruction = "Run relaxation passes (STEP), handle -2 edge, then report Neg Cycle.";
            outLevel.targetVertex = 3;
            outLevel.referenceValue = 2;
            outLevel.isRouteLevel = false;

            outLevel.graph.addVertex(0, "Vault", 110.0f, 180.0f);
            outLevel.graph.addVertex(1, "Gate", 270.0f, 100.0f);
            outLevel.graph.addVertex(2, "Tunnel", 270.0f, 260.0f);
            outLevel.graph.addVertex(3, "Airfield", 470.0f, 180.0f);

            outLevel.graph.addEdge(0, 0, 1, 4, 0, true);
            outLevel.graph.addEdge(1, 1, 2, -2, 0, true);
            outLevel.graph.addEdge(2, 2, 3, 0, 0, true);
            outLevel.graph.addEdge(3, 0, 2, 6, 0, true);
        }
        else if (index == 4) { //Level 3.1: Build the Tunnel (Kruskal)
            outLevel.act = 3;
            outLevel.code = "3.1";
            outLevel.title = "Build the Tunnel";
            outLevel.algoName = "Kruskal and UnionFind";
            outLevel.instruction = "Connect all districts with minimum total street cost no cycles";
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
        else if (index == 5) { //Level 3.2: Power the District (Prim)
            outLevel.act = 3;
            outLevel.code = "3.2";
            outLevel.title = "Power the District";
            outLevel.algoName = "Prim";
            outLevel.instruction = "Grow a minimum spanning tree starting from Vault 0";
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
        else if (index == 6) { //Level 4.1: Schedule the Heist (Topological Sort)
            outLevel.act = 4;
            outLevel.code = "4.1";
            outLevel.title = "Schedule the Heist";
            outLevel.algoName = "Kahn Topological Sort";
            outLevel.instruction = "Order heist steps so every prerequisite happens first";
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
        else if (index == 7) { //Level 4.2: Crew Assignment (Bipartite BFS)
            outLevel.act = 4;
            outLevel.code = "4.2";
            outLevel.title = "Crew Assignment";
            outLevel.algoName = "Bipartite BFS";
            outLevel.instruction = "Split districts into 2 teams with no same team street clash";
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
        else if (index == 8) { //Level 5.1: Find Weak Point (Bridges & Articulation)
            outLevel.act = 5;
            outLevel.code = "5.1";
            outLevel.title = "Find Weak Point";
            outLevel.algoName = "Bridges and Articulation";
            outLevel.instruction = "Find critical choke point streets and districts in the city.";
            outLevel.referenceValue = 2;

            outLevel.graph.addVertex(0, "Vault", 120.0f, 180.0f);
            outLevel.graph.addVertex(1, "Hub", 290.0f, 180.0f);
            outLevel.graph.addVertex(2, "Airfield", 470.0f, 180.0f);

            outLevel.graph.addEdge(0, 0, 1, 1, 0, false);
            outLevel.graph.addEdge(1, 1, 2, 1, 0, false);
        }
        else if (index == 9) { //Level 5.2: Escape Capacity (Edmonds-Karp Max Flow)
            outLevel.act = 5;
            outLevel.code = "5.2";
            outLevel.title = "Escape Capacity";
            outLevel.algoName = "Edmonds Karp";
            outLevel.instruction = "Maximize escape flow from Vault 0 to Airfield 3";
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