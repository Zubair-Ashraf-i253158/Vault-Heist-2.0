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
   
    static int computeRouteHeatBudget(int optimalCost)//Optimal cost ke mutabiq maximum heat limit nikalta hai
    {
        
        if (optimalCost < 0)
            optimalCost = 0;

        
        int scaledCeil = (3 * optimalCost + 1) / 2;
        return scaledCeil + 2;
    }

    
    static LevelScoreResult evaluateRouteLevel(bool validSolution, int playerCost,
        int optimalCost, int mistakes, int heatLimit)//Player ke route aur mistakes ke mutabiq result deta hai
    {
        LevelScoreResult out;
        out.completed = false;
        out.stars = 0;

        //Player ki cost aur mistakes se total heat calculate karta hai
        out.heatUsed = playerCost + mistakes * 2;
        out.heatLimit = heatLimit;
        out.mistakes = mistakes;

        
        if (!validSolution || out.heatUsed > heatLimit)
        {
            out.completed = false;
            out.stars = 0;
            out.reason = "Route invalid or heat budget exceeded";
            return out;
        }

        out.completed = true;

        
        if (playerCost <= optimalCost && mistakes == 0)
        {
            out.stars = 3;
            out.reason = "Optimal route with zero mistakes";
            return out;
        }

        
        bool within125 = (playerCost * 4 <= optimalCost * 5);

        
        if (within125 && mistakes <= 1)
        {
            out.stars = 2;
            out.reason = "Close to optimal route with at most one mistake";
            return out;
        }

        //Valid completion par 1 star milta hai
        out.stars = 1;
        out.reason = "Completed within budget";
        return out;
    }

    //Non route levels ke liye stars calculate karta hai
    static LevelScoreResult evaluateNonRouteLevel(bool validSolution, int mistakes, int maxMistakes)
    {
        LevelScoreResult out;
        out.completed = false;
        out.stars = 0;
        out.heatUsed = mistakes;
        out.heatLimit = maxMistakes;
        out.mistakes = mistakes;

        
        if (!validSolution || mistakes > maxMistakes)
        {
            out.completed = false;
            out.stars = 0;
            out.reason = "Objective not met or too many mistakes";
            return out;
        }

        out.completed = true;

        //Zero mistakes 3 stars
        if (mistakes == 0)
        {
            out.stars = 3;
            out.reason = "Perfect execution with no mistakes";
        }
        //Ek mistake par 2 stars
        else if (mistakes == 1)
        {
            out.stars = 2;
            out.reason = "Completed with one mistake";
        }
        //Allowed mistakes 1 star milta hai
        else
        {
            out.stars = 1;
            out.reason = "Completed within allowed mistakes";
        }

        return out;
    }
};