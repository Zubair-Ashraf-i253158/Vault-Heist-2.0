#pragma once
#include <string>

using namespace std;

struct LevelScoreResult
{
    bool completed;
    int stars;
    int heatUsed;
    int heatLimit;
    int mistakes;
    string reason;
};

class ScoreManager
{
public:
    //Sirf non-negative route missions (Dijkstra) ke liye: ceil(1.5 * optimalCost) + 2
    static int computeRouteHeatBudget(int optimalCost)
    {
        if (optimalCost < 0) optimalCost = 0;
        int scaledCeil = (3 * optimalCost + 1) / 2;
        return scaledCeil + 2;
    }

    //Non-negative route level (Level 2.1 Dijkstra) ke liye stars aur heat
    static LevelScoreResult evaluateRouteLevel(bool validSolution, int playerCost,
        int optimalCost, int mistakes, int heatLimit)
    {
        LevelScoreResult out;
        out.completed = false;
        out.stars = 0;
        out.heatUsed = playerCost + mistakes * 2;
        out.heatLimit = heatLimit;
        out.mistakes = mistakes;

        //Invalid result ya heat budget exhausted -> 0 stars
        if (!validSolution || out.heatUsed > heatLimit)
        {
            out.completed = false;
            out.stars = 0;
            out.reason = "Invalid route or heat budget exhausted (restart allowed)";
            return out;
        }

        out.completed = true;

        //3 stars: valid optimal result with 0 mistakes
        if (playerCost <= optimalCost && mistakes == 0)
        {
            out.stars = 3;
            out.reason = "Valid optimal route with no mistakes";
            return out;
        }

        //2 stars: within 1.25x reference cost and at most 1 mistake
        bool within125 = (playerCost * 4 <= optimalCost * 5);
        if (within125 && mistakes <= 1)
        {
            out.stars = 2;
            out.reason = "Within 1.25x reference cost with at most 1 mistake";
            return out;
        }

        //1 star: valid completion before budget exhausted
        out.stars = 1;
        out.reason = "Valid completion before heat budget exhausted";
        return out;
    }

    //Non-route levels (Act 1, Bellman-Ford, MST, Topo, Bipartite, Bridges, MaxFlow)
    static LevelScoreResult evaluateNonRouteLevel(bool validSolution, int mistakes, int maxMistakes)
    {
        LevelScoreResult out;
        out.completed = false;
        out.stars = 0;
        out.heatUsed = mistakes;
        out.heatLimit = maxMistakes;
        out.mistakes = mistakes;

        //Invalid result ya mistake budget exhausted -> 0 stars
        if (!validSolution || mistakes > maxMistakes)
        {
            out.completed = false;
            out.stars = 0;
            out.reason = "Objective not met or mistake budget exhausted (restart allowed)";
            return out;
        }

        out.completed = true;

        if (mistakes == 0)
        {
            out.stars = 3;
            out.reason = "Valid optimal result with no mistakes";
        }
        else if (mistakes == 1)
        {
            out.stars = 2;
            out.reason = "Valid completion with 1 mistake";
        }
        else
        {
            out.stars = 1;
            out.reason = "Valid completion before mistake budget exhausted";
        }

        return out;
    }
};