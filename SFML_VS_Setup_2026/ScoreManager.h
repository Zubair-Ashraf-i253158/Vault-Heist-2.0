#pragma once
#include <string>

using namespace std;

// Ek level ka result aur star rating store karega
struct LevelScoreResult {
    bool completed;     // level clear hua ya nahi
    int stars;          // 0 se 3 stars
    int heatUsed;       // kitni heat ya mistake penalty lagi
    int heatLimit;      // max allowed heat ya mistake budget
    int mistakes;       // kitni ghaltiyan huin
    string reason;      // short explanation
};

class ScoreManager {
public:
    // Non-negative shortest path levels ke liye heat limit formula:
    // ceil(1.5 * optimalCost) + 2
    static int computeRouteHeatBudget(int optimalCost)
    {
        if (optimalCost < 0) optimalCost = 0;
        // Integer math se ceil(1.5 * optimalCost) nikalne ka simple tareeqa:
        // (3 * optimalCost + 1) / 2
        int scaledCeil = (3 * optimalCost + 1) / 2;
        return scaledCeil + 2;
    }

    // Route-based levels (jaise Dijkstra / Bellman-Ford) ke liye score aur stars calculate karega
    static LevelScoreResult evaluateRouteLevel(bool validSolution, int playerCost,
        int optimalCost, int mistakes, int heatLimit)
    {
        LevelScoreResult out;
        out.completed = false;
        out.stars = 0;
        out.heatUsed = playerCost + mistakes * 2;
        out.heatLimit = heatLimit;
        out.mistakes = mistakes;

        // Agar solution galat hai ya heat/mistake limit cross ho gayi to 0 stars
        if (!validSolution || out.heatUsed > heatLimit) {
            out.completed = false;
            out.stars = 0;
            out.reason = "Route invalid or heat budget exceeded";
            return out;
        }

        out.completed = true;

        // 3 stars: bilkul optimal cost aur 0 mistakes
        if (playerCost <= optimalCost && mistakes == 0) {
            out.stars = 3;
            out.reason = "Optimal route with zero mistakes";
            return out;
        }

        // 2 stars: optimal cost ke 1.25x ke andar aur at most 1 mistake
        // Bina floating point ke check: playerCost * 4 <= optimalCost * 5
        bool within125 = (playerCost * 4 <= optimalCost * 5);
        if (within125 && mistakes <= 1) {
            out.stars = 2;
            out.reason = "Close to optimal route with at most one mistake";
            return out;
        }

        // 1 star: valid completion within budget
        out.stars = 1;
        out.reason = "Completed within budget";
        return out;
    }

    // Non-route levels (BFS, DFS, MST, TopoSort, Bipartite, Bridges, MaxFlow) ke liye stars
    static LevelScoreResult evaluateNonRouteLevel(bool validSolution, int mistakes, int maxMistakes)
    {
        LevelScoreResult out;
        out.completed = false;
        out.stars = 0;
        out.heatUsed = mistakes;
        out.heatLimit = maxMistakes;
        out.mistakes = mistakes;

        if (!validSolution || mistakes > maxMistakes) {
            out.completed = false;
            out.stars = 0;
            out.reason = "Objective not met or too many mistakes";
            return out;
        }

        out.completed = true;

        if (mistakes == 0) {
            out.stars = 3;
            out.reason = "Perfect execution with no mistakes";
        }
        else if (mistakes == 1) {
            out.stars = 2;
            out.reason = "Completed with one mistake";
        }
        else {
            out.stars = 1;
            out.reason = "Completed within allowed mistakes";
        }

        return out;
    }
};