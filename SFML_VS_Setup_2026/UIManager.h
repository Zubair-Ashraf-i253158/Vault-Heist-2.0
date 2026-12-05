#pragma once
#include <string>
#include <SFML/Graphics.hpp>
#include "LevelManager.h"
#include "ScoreManager.h"

using namespace std;

// Main Menu, Campaign Map aur Result View draw aur handle karega
class UIManager {
private:
    // Screen mode ke liye simple integer codes (enum ke bajay):
    // 0 = Main Menu, 1 = Campaign Map, 2 = Level Gameplay, 3 = Result View
    int screenMode;

    // Har level (0..9) ke stars aur completion status plain arrays mein
    int levelStars[LevelManager::TOTAL_LEVELS];
    bool levelCompleted[LevelManager::TOTAL_LEVELS];

    // Campaign map cards ke bounds (0..9)
    sf::FloatRect levelCardBounds[LevelManager::TOTAL_LEVELS];

    // Main menu buttons ke bounds
    sf::FloatRect startBtnBounds;
    sf::FloatRect guideBtnBounds;
    sf::FloatRect exitBtnBounds;

    // Result view buttons ke bounds
    sf::FloatRect nextBtnBounds;
    sf::FloatRect retryBtnBounds;
    sf::FloatRect mapBtnBounds;

    bool showGuideBox;

public:
    UIManager()
    {
        screenMode = 0;
        showGuideBox = false;

        for (int i = 0; i < LevelManager::TOTAL_LEVELS; i++) {
            levelStars[i] = 0;
            levelCompleted[i] = false;
            int col = i % 2;
            int row = i / 2;
            levelCardBounds[i] = sf::FloatRect(
                90.0f + col * 420.0f,
                110.0f + row * 82.0f,
                380.0f,
                68.0f
            );
        }

        startBtnBounds = sf::FloatRect(350.0f, 240.0f, 300.0f, 52.0f);
        guideBtnBounds = sf::FloatRect(350.0f, 310.0f, 300.0f, 52.0f);
        exitBtnBounds = sf::FloatRect(350.0f, 380.0f, 300.0f, 52.0f);

        nextBtnBounds = sf::FloatRect(230.0f, 450.0f, 160.0f, 46.0f);
        retryBtnBounds = sf::FloatRect(415.0f, 450.0f, 160.0f, 46.0f);
        mapBtnBounds = sf::FloatRect(600.0f, 450.0f, 175.0f, 46.0f);
    }

    int getScreenMode() const { return screenMode; }
    void setScreenMode(int mode) { screenMode = mode; }

    void recordLevelResult(int levelIndex, const LevelScoreResult& scoreRes)
    {
        if (levelIndex < 0 || levelIndex >= LevelManager::TOTAL_LEVELS) return;
        if (scoreRes.completed) {
            levelCompleted[levelIndex] = true;
        }
        if (scoreRes.stars > levelStars[levelIndex]) {
            levelStars[levelIndex] = scoreRes.stars;
        }
    }

    // Mouse click handle karega aur selected level index return karega (-1 agar koi level select na hua)
    int handleClick(float mx, float my, sf::RenderWindow& window, int& currentLevelIdx)
    {
        sf::Vector2f pt(mx, my);

        // 0: Main Menu
        if (screenMode == 0) {
            if (startBtnBounds.contains(pt)) {
                screenMode = 1;
                showGuideBox = false;
                return -1;
            }
            if (guideBtnBounds.contains(pt)) {
                showGuideBox = !showGuideBox;
                return -1;
            }
            if (exitBtnBounds.contains(pt)) {
                window.close();
                return -1;
            }
        }
        // 1: Campaign Map (5 Acts, 10 Levels)
        else if (screenMode == 1) {
            for (int i = 0; i < LevelManager::TOTAL_LEVELS; i++) {
                if (levelCardBounds[i].contains(pt)) {
                    currentLevelIdx = i;
                    screenMode = 2;
                    return i;
                }
            }
        }
        // 3: Result View
        else if (screenMode == 3) {
            if (nextBtnBounds.contains(pt)) {
                if (currentLevelIdx + 1 < LevelManager::TOTAL_LEVELS) {
                    currentLevelIdx++;
                    screenMode = 2;
                    return currentLevelIdx;
                }
                else {
                    screenMode = 1;
                    return -1;
                }
            }
            if (retryBtnBounds.contains(pt)) {
                screenMode = 2;
                return currentLevelIdx;
            }
            if (mapBtnBounds.contains(pt)) {
                screenMode = 1;
                return -1;
            }
        }

        return -1;
    }

    void drawMainMenu(sf::RenderWindow& window, const sf::Font& font)
    {
        sf::Text title;
        title.setFont(font);
        title.setString("VAULT HEIST: ECHOES OF THE LIVING VAULT");
        title.setCharacterSize(28);
        title.setFillColor(sf::Color(110, 225, 175));
        title.setPosition(sf::Vector2f(145.0f, 110.0f));
        window.draw(title);

        sf::Text sub;
        sub.setFont(font);
        sub.setString("Escape from Vault to Airfield Across 5 Acts & 10 Graph Missions");
        sub.setCharacterSize(16);
        sub.setFillColor(sf::Color(195, 205, 220));
        sub.setPosition(sf::Vector2f(235.0f, 155.0f));
        window.draw(sub);

        drawButton(window, font, startBtnBounds, "START CAMPAIGN", sf::Color(45, 130, 100));
        drawButton(window, font, guideBtnBounds, "INSTRUCTIONS", sf::Color(55, 85, 135));
        drawButton(window, font, exitBtnBounds, "EXIT", sf::Color(130, 55, 65));

        if (showGuideBox) {
            sf::RectangleShape box(sf::Vector2f(640.0f, 95.0f));
            box.setPosition(sf::Vector2f(180.0f, 450.0f));
            box.setFillColor(sf::Color(28, 34, 46));
            box.setOutlineColor(sf::Color(110, 225, 175));
            box.setOutlineThickness(1.5f);
            window.draw(box);

            sf::Text info;
            info.setFont(font);
            info.setString("Pick a mission on the Campaign Map, inspect live algorithm state,\nand keep heat/mistakes low to earn up to 3 stars.");
            info.setCharacterSize(14);
            info.setFillColor(sf::Color(235, 240, 248));
            info.setPosition(sf::Vector2f(195.0f, 464.0f));
            window.draw(info);
        }
    }

    void drawCampaignMap(sf::RenderWindow& window, const sf::Font& font)
    {
        sf::Text header;
        header.setFont(font);
        header.setString("CAMPAIGN MAP — 5 ACTS / 10 MISSIONS");
        header.setCharacterSize(24);
        header.setFillColor(sf::Color(110, 225, 175));
        header.setPosition(sf::Vector2f(240.0f, 42.0f));
        window.draw(header);

        for (int i = 0; i < LevelManager::TOTAL_LEVELS; i++) {
            LevelInfo info;
            LevelManager::loadLevel(i, info);

            sf::RectangleShape card(sf::Vector2f(levelCardBounds[i].width, levelCardBounds[i].height));
            card.setPosition(sf::Vector2f(levelCardBounds[i].left, levelCardBounds[i].top));
            card.setFillColor(levelCompleted[i] ? sf::Color(32, 62, 54) : sf::Color(28, 34, 46));
            card.setOutlineColor(levelCompleted[i] ? sf::Color(95, 215, 145) : sf::Color(80, 95, 120));
            card.setOutlineThickness(2.0f);
            window.draw(card);

            string starsStr = "Stars: " + to_string(levelStars[i]) + "/3";
            string line = "Act " + to_string(info.act) + " [" + info.code + "] " +
                info.title + " (" + info.algoName + ")  |  " + starsStr;

            sf::Text txt;
            txt.setFont(font);
            txt.setString(line);
            txt.setCharacterSize(13);
            txt.setFillColor(sf::Color(240, 244, 250));
            txt.setPosition(sf::Vector2f(levelCardBounds[i].left + 12.0f, levelCardBounds[i].top + 22.0f));
            window.draw(txt);
        }
    }

    void drawResultView(sf::RenderWindow& window, const sf::Font& font,
        const LevelInfo& lvl, const LevelScoreResult& scoreRes, const string& algoMsg)
    {
        sf::RectangleShape panel(sf::Vector2f(640.0f, 320.0f));
        panel.setPosition(sf::Vector2f(180.0f, 95.0f));
        panel.setFillColor(sf::Color(26, 31, 42));
        panel.setOutlineColor(scoreRes.completed ? sf::Color(95, 215, 145) : sf::Color(215, 85, 85));
        panel.setOutlineThickness(2.5f);
        window.draw(panel);

        sf::Text status;
        status.setFont(font);
        status.setString(scoreRes.completed ? "MISSION CLEARED!" : "MISSION FAILED");
        status.setCharacterSize(26);
        status.setFillColor(scoreRes.completed ? sf::Color(110, 235, 165) : sf::Color(235, 100, 100));
        status.setPosition(sf::Vector2f(210.0f, 118.0f));
        window.draw(status);

        string details = "";
        details += "Mission: [" + lvl.code + "] " + lvl.title + " (" + lvl.algoName + ")\n";
        details += "Stars Earned: " + to_string(scoreRes.stars) + " / 3\n";
        details += "Heat / Mistakes: " + to_string(scoreRes.heatUsed) + " / " + to_string(scoreRes.heatLimit) + "\n";
        details += "Algorithm Note: " + algoMsg + "\n";
        details += "Explanation: " + scoreRes.reason;

        sf::Text body;
        body.setFont(font);
        body.setString(details);
        body.setCharacterSize(16);
        body.setFillColor(sf::Color(235, 240, 248));
        body.setPosition(sf::Vector2f(210.0f, 170.0f));
        window.draw(body);

        drawButton(window, font, nextBtnBounds, "NEXT LEVEL", sf::Color(45, 130, 100));
        drawButton(window, font, retryBtnBounds, "RESTART", sf::Color(145, 105, 40));
        drawButton(window, font, mapBtnBounds, "CAMPAIGN", sf::Color(55, 85, 135));
    }

private:
    void drawButton(sf::RenderWindow& window, const sf::Font& font,
        const sf::FloatRect& rect, const string& label, sf::Color fill)
    {
        sf::RectangleShape btn(sf::Vector2f(rect.width, rect.height));
        btn.setPosition(sf::Vector2f(rect.left, rect.top));
        btn.setFillColor(fill);
        btn.setOutlineColor(sf::Color(225, 235, 245));
        btn.setOutlineThickness(1.5f);
        window.draw(btn);

        sf::Text txt;
        txt.setFont(font);
        txt.setString(label);
        txt.setCharacterSize(15);
        txt.setFillColor(sf::Color::White);
        txt.setPosition(sf::Vector2f(rect.left + 18.0f, rect.top + 14.0f));
        window.draw(txt);
    }
};
