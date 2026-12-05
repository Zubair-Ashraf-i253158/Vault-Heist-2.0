#include <iostream>
#include <string>
#include <SFML/Graphics.hpp>
#include "Graph.h"
#include "UnionFind.h"
#include "GraphAlgorithms.h"
#include "Validator.h"
#include "ScoreManager.h"
#include "LevelManager.h"
#include "Renderer.h"
#include "StatePanel.h"
#include "UIManager.h"

using namespace std;

// Har level ke algorithm ko level index ke hisab se chalayega
static SimpleAlgoResult runLevelAlgorithm(int levelIndex, const LevelInfo& lvl)
{
    if (levelIndex == 0 || levelIndex == 1) {
        return GraphAlgorithms::bfs(lvl.graph, lvl.startVertex);
    }
    if (levelIndex == 2) {
        return GraphAlgorithms::dijkstra(lvl.graph, lvl.startVertex);
    }
    if (levelIndex == 3) {
        return GraphAlgorithms::bellmanFord(lvl.graph, lvl.startVertex);
    }
    if (levelIndex == 4) {
        return GraphAlgorithms::kruskal(lvl.graph);
    }
    if (levelIndex == 5) {
        return GraphAlgorithms::prim(lvl.graph, lvl.startVertex);
    }
    if (levelIndex == 6) {
        return GraphAlgorithms::topoSort(lvl.graph);
    }
    if (levelIndex == 7) {
        return GraphAlgorithms::isBipartite(lvl.graph);
    }
    if (levelIndex == 8) {
        return GraphAlgorithms::bridgesAndArticulation(lvl.graph);
    }
    return GraphAlgorithms::edmondsKarp(lvl.graph, lvl.startVertex, lvl.targetVertex);
}

// Step mode ke liye full result mein se sirf pehle 'visibleCount' order items dikhayega
static SimpleAlgoResult sliceOrderSteps(const SimpleAlgoResult& fullRes, int visibleCount)
{
    SimpleAlgoResult partial = fullRes;
    if (visibleCount < 0) visibleCount = 0;
    if (visibleCount > fullRes.orderCount) visibleCount = fullRes.orderCount;
    partial.orderCount = visibleCount;
    return partial;
}

// Level ke mutabiq result validate karega
static bool validateLevelResult(int levelIndex, const LevelInfo& lvl, const SimpleAlgoResult& fullRes)
{
    if (!fullRes.ok) return false;

    if (levelIndex == 2 || levelIndex == 3) {
        if (lvl.targetVertex >= 0 && lvl.targetVertex < lvl.graph.vertexCount) {
            ValidationCheck vc = Validator::checkShortestPath(
                lvl.graph, fullRes, lvl.startVertex, lvl.targetVertex, lvl.referenceValue
            );
            return vc.passed;
        }
        return true;
    }
    if (levelIndex == 4 || levelIndex == 5) {
        ValidationCheck vc = Validator::checkMST(lvl.graph, fullRes, lvl.referenceValue);
        return vc.passed;
    }
    if (levelIndex == 6) {
        ValidationCheck vc = Validator::checkTopoOrder(lvl.graph, fullRes);
        return vc.passed;
    }
    if (levelIndex == 7) {
        ValidationCheck vc = Validator::checkBipartiteColoring(lvl.graph, fullRes);
        return vc.passed;
    }
    if (levelIndex == 9) {
        ValidationCheck vc = Validator::checkMaxFlow(fullRes, lvl.referenceValue);
        return vc.passed;
    }

    return fullRes.orderCount > 0;
}

int main()
{
    sf::Font font;
    // Option 1: Pehle Windows ke built-in Arial font se load karega, warna assets/arial.ttf try karega
    if (!font.loadFromFile("C:/Windows/Fonts/arial.ttf") && !font.loadFromFile("assets/arial.ttf")) {
        cout << "Font load nahi hua! C:/Windows/Fonts/arial.ttf ya assets/arial.ttf check karein." << endl;
        return 1;
    }

    sf::RenderWindow window(sf::VideoMode(1000, 600), "Vault Heist: Echoes of the Living Vault");
    window.setFramerateLimit(60);

    sf::Texture backgroundTexture;
    sf::Sprite background;

    if (backgroundTexture.loadFromFile("assets/backk.png")) {
        background.setTexture(backgroundTexture);

        background.setScale(
            1000.0f / backgroundTexture.getSize().x,
            600.0f / backgroundTexture.getSize().y
        );
    }
    else {
        cout << "Background not loaded!" << endl;
    }

    UIManager ui;
    Renderer renderer;
    StatePanel statePanel(620.0f, 110.0f, 355.0f, 430.0f);

    int currentLevelIdx = 0;
    LevelInfo currentLevel;
    LevelManager::loadLevel(currentLevelIdx, currentLevel);

    SimpleAlgoResult fullResult = runLevelAlgorithm(currentLevelIdx, currentLevel);
    SimpleAlgoResult displayResult = fullResult;
    int stepIndex = fullResult.orderCount;
    int mistakes = 0;
    LevelScoreResult lastScore;
    lastScore.completed = false;
    lastScore.stars = 0;
    lastScore.heatUsed = 0;
    lastScore.heatLimit = 0;
    lastScore.mistakes = 0;
    lastScore.reason = "";

    // Gameplay screen ke buttons (Run, Step, Restart, Submit/Finish)
    sf::FloatRect runBtn(30.0f, 520.0f, 115.0f, 42.0f);
    sf::FloatRect stepBtn(158.0f, 520.0f, 115.0f, 42.0f);
    sf::FloatRect restartBtn(286.0f, 520.0f, 125.0f, 42.0f);
    sf::FloatRect finishBtn(424.0f, 520.0f, 155.0f, 42.0f);

    // Helper jo naya level load aur reset karega
    auto loadAndResetLevel = [&](int idx) {
        if (!LevelManager::loadLevel(idx, currentLevel)) return;
        currentLevelIdx = idx;
        fullResult = runLevelAlgorithm(currentLevelIdx, currentLevel);
        stepIndex = 0;
        mistakes = 0;
        displayResult = sliceOrderSteps(fullResult, stepIndex);
        };

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            // SFML 2.x standard syntax: sf::Mouse::Left
            if (event.type == sf::Event::MouseButtonPressed &&
                event.mouseButton.button == sf::Mouse::Left) {
                float mx = static_cast<float>(event.mouseButton.x);
                float my = static_cast<float>(event.mouseButton.y);

                int prevMode = ui.getScreenMode();
                int pickedLevel = ui.handleClick(mx, my, window, currentLevelIdx);

                if (pickedLevel != -1) {
                    loadAndResetLevel(pickedLevel);
                }
                else if (prevMode == 2 && ui.getScreenMode() == 2) {
                    sf::Vector2f pt(mx, my);

                    if (runBtn.contains(pt)) {
                        stepIndex = fullResult.orderCount;
                        displayResult = fullResult;
                    }
                    else if (stepBtn.contains(pt)) {
                        if (stepIndex < fullResult.orderCount) {
                            stepIndex++;
                        }
                        else {
                            mistakes++;
                        }
                        displayResult = sliceOrderSteps(fullResult, stepIndex);
                    }
                    else if (restartBtn.contains(pt)) {
                        loadAndResetLevel(currentLevelIdx);
                    }
                    else if (finishBtn.contains(pt)) {
                        bool isValid = validateLevelResult(currentLevelIdx, currentLevel, fullResult);
                        if (currentLevel.isRouteLevel) {
                            int budget = ScoreManager::computeRouteHeatBudget(currentLevel.referenceValue);
                            int cost = (fullResult.resultValue > 0) ? fullResult.resultValue : currentLevel.referenceValue;
                            lastScore = ScoreManager::evaluateRouteLevel(
                                isValid, cost, currentLevel.referenceValue, mistakes, budget
                            );
                        }
                        else {
                            lastScore = ScoreManager::evaluateNonRouteLevel(isValid, mistakes, 3);
                        }
                        ui.recordLevelResult(currentLevelIdx, lastScore);
                        ui.setScreenMode(3);
                    }
                }
            }
        }

        window.clear(sf::Color(16, 20, 28));
        window.draw(background);

        if (ui.getScreenMode() == 0) {
            ui.drawMainMenu(window, font);
        }
        else if (ui.getScreenMode() == 1) {
            ui.drawCampaignMap(window, font);
        }
        else if (ui.getScreenMode() == 2) {
            // Top mission info bar
            string headerStr = "[" + currentLevel.code + "] " + currentLevel.title +
                " (" + currentLevel.algoName + ")  |  Mistakes: " + to_string(mistakes);
            sf::Text topText;
            topText.setFont(font);
            topText.setString(headerStr);
            topText.setCharacterSize(17);
            topText.setFillColor(sf::Color(110, 225, 175));
            topText.setPosition(sf::Vector2f(30.0f, 22.0f));
            window.draw(topText);

            sf::Text instText;
            instText.setFont(font);
            instText.setString(currentLevel.instruction);
            instText.setCharacterSize(14);
            instText.setFillColor(sf::Color(210, 218, 230));
            instText.setPosition(sf::Vector2f(30.0f, 50.0f));
            window.draw(instText);

            renderer.drawGraph(window, font, currentLevel.graph, displayResult);
            statePanel.draw(window, font, currentLevel.graph, displayResult);

            // Control buttons draw karega
            sf::FloatRect btns[4] = { runBtn, stepBtn, restartBtn, finishBtn };
            string labels[4] = { "RUN", "STEP", "RESTART", "COMPLETE" };
            sf::Color cols[4] = {
                sf::Color(45, 130, 100),
                sf::Color(55, 95, 145),
                sf::Color(145, 105, 40),
                sf::Color(95, 70, 140)
            };
            for (int i = 0; i < 4; i++) {
                sf::RectangleShape b(sf::Vector2f(btns[i].width, btns[i].height));
                b.setPosition(sf::Vector2f(btns[i].left, btns[i].top));
                b.setFillColor(cols[i]);
                b.setOutlineColor(sf::Color(225, 235, 245));
                b.setOutlineThickness(1.5f);
                window.draw(b);

                sf::Text t;
                t.setFont(font);
                t.setString(labels[i]);
                t.setCharacterSize(14);
                t.setFillColor(sf::Color::White);
                t.setPosition(sf::Vector2f(btns[i].left + 16.0f, btns[i].top + 12.0f));
                window.draw(t);
            }
        }
        else if (ui.getScreenMode() == 3) {
            ui.drawResultView(window, font, currentLevel, lastScore, fullResult.message);
        }

        window.display();
    }

    return 0;
}