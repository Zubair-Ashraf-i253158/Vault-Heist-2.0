#include <iostream>
#include <string>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "LevelManager.h"
#include "Renderer.h"
#include "StatePanel.h"
#include "UIManager.h"

using namespace std;

int main()//game start karega
{
    sf::Font font;
    if (!font.loadFromFile("C:/Windows/Fonts/arial.ttf") && !font.loadFromFile("assets/arial.ttf")) {
        cout << "Font load nahi hua!" << endl;
        return 1;
    }

    sf::RenderWindow window(sf::VideoMode(1000, 600), "Vault Heist 2.0 by Abdullah and Zubair");//game window create karega
    window.setFramerateLimit(60);

    //1. Background music load aur loop par chalayega
    sf::Music bgMusic;
    if (bgMusic.openFromFile("assets/backk.ogg") || bgMusic.openFromFile("assests/backk.ogg")) {
        bgMusic.setLoop(true);
        bgMusic.setVolume(55.0f);
        bgMusic.play();
    }

    //2. Menu, campaign aur gameplay ke backgrounds load karega
    sf::Texture backgroundTexture, campaignTexture, gameTexture;
    sf::Sprite background, campaignBackground, gameBackground;

    if (backgroundTexture.loadFromFile("assests/backk.png")) {
        background.setTexture(backgroundTexture);
        background.setScale(1000.0f / backgroundTexture.getSize().x, 600.0f / backgroundTexture.getSize().y);
    }
    if (campaignTexture.loadFromFile("assests/Heist.jpg")) {
        campaignBackground.setTexture(campaignTexture);
        campaignBackground.setScale(1000.0f / campaignTexture.getSize().x, 600.0f / campaignTexture.getSize().y);
    }
    if (gameTexture.loadFromFile("assests/back1.jpg")) {
        gameBackground.setTexture(gameTexture);
        gameBackground.setScale(1000.0f / gameTexture.getSize().x, 600.0f / gameTexture.getSize().y);
    }

    UIManager ui;
    Renderer renderer;
    StatePanel statePanel(620.0f, 110.0f, 355.0f, 430.0f);
    LevelManager levels;//saare 10 levels ka logic aur state handle karega

    levels.startLevel(0);//starting mein level 1.1 load hoga

    //bottom control buttons ke positions
    sf::FloatRect runBtn(30.0f, 520.0f, 115.0f, 42.0f);
    sf::FloatRect stepBtn(158.0f, 520.0f, 115.0f, 42.0f);
    sf::FloatRect restartBtn(286.0f, 520.0f, 125.0f, 42.0f);
    sf::FloatRect finishBtn(424.0f, 520.0f, 155.0f, 42.0f);

    while (window.isOpen())//jab tak window open hai game chalta rahega
    {
        sf::Event event;
        while (window.pollEvent(event))//window ke events check karega
        {
            if (event.type == sf::Event::Closed)//window close hone par
            {
                window.close();
            }
            if (event.type == sf::Event::KeyPressed &&
                event.key.code == sf::Keyboard::Escape)//ESC dabane par pichli screen par jayega
            {
                if (ui.getScreenMode() == 1) {
                    ui.setScreenMode(0);//Campaign Map se Main Menu par
                }
                else if (ui.getScreenMode() == 2 || ui.getScreenMode() == 3) {
                    ui.setScreenMode(1);//Gameplay ya Result View se Campaign Map par
                }
            }

            if (event.type == sf::Event::MouseButtonPressed &&
                event.mouseButton.button == sf::Mouse::Left)//mouse left click handle karega
            {
                float mx = (float)event.mouseButton.x;
                float my = (float)event.mouseButton.y;

                int prevMode = ui.getScreenMode();
                int pickedLevel = ui.handleClick(mx, my, window, levels.currentLevelIdx);

                if (pickedLevel != -1)//campaign map ya result screen se level select hone par
                {
                    levels.startLevel(pickedLevel);
                }
                else if (prevMode == 2 && ui.getScreenMode() == 2)//gameplay screen ke clicks
                {
                    sf::Vector2f pt(mx, my);

                    if (runBtn.contains(pt)) levels.handleRun();//poora algorithm run karega
                    else if (stepBtn.contains(pt)) levels.handleStep();//ek step aage badhayega
                    else if (restartBtn.contains(pt)) levels.startLevel(levels.currentLevelIdx);//level restart karega
                    else if (finishBtn.contains(pt)) levels.finishNow();//manually complete check karega
                    else levels.handleBoardClick(mx, my, renderer);//graph nodes aur level buttons handle karega

                    //auto-complete ya auto-fail hone par direct result screen kholega
                    if (levels.levelWon || levels.levelLost) {
                        ui.recordLevelResult(levels.currentLevelIdx, levels.lastScore);
                        ui.setScreenMode(3);
                    }
                }
            }
        }

        window.clear(sf::Color(16, 20, 28));//screen clear karega

        if (ui.getScreenMode() == 0) {
            window.draw(background);
            ui.drawMainMenu(window, font);//main menu draw
        }
        else if (ui.getScreenMode() == 1) {
            window.draw(campaignBackground);
            ui.drawCampaignMap(window, font);//campaign map draw
        }
        else if (ui.getScreenMode() == 2) {
            window.draw(gameBackground);
            levels.drawGameplay(window, font, renderer, statePanel);//active level ka graph aur HUD draw

            //bottom buttons (RUN, STEP, RESTART, COMPLETE) draw karega
            sf::FloatRect btns[4] = { runBtn, stepBtn, restartBtn, finishBtn };
            string labels[4] = { "RUN", "STEP", "RESTART", "COMPLETE" };
            for (int i = 0; i < 4; i++) {
                sf::RectangleShape b(sf::Vector2f(btns[i].width, btns[i].height));
                b.setPosition(sf::Vector2f(btns[i].left, btns[i].top));
                b.setFillColor(sf::Color::Black);
                b.setOutlineColor(sf::Color(255, 100, 100));
                b.setOutlineThickness(1.5f);
                window.draw(b);

                sf::Text t;
                t.setFont(font);
                t.setString(labels[i]);
                t.setCharacterSize(20);
                t.setFillColor(sf::Color::White);
                t.setPosition(sf::Vector2f(btns[i].left + 16.0f, btns[i].top + 10.0f));
                window.draw(t);
            }
        }
        else if (ui.getScreenMode() == 3) {
            ui.drawResultView(window, font, levels.currentLevel, levels.lastScore, levels.getResultMessage());//result screen show
        }

        window.display();//frame screen par show karega
    }

    return 0;
}