#include <iostream>
#include <SFML/Graphics.hpp>
#include "LevelManager.h"
#include "GraphAlgorithms.h"
#include "Renderer.h"
#include "StatePanel.h"

using namespace std;

int main()
{
    LevelInfo lvl;
    if (!LevelManager::loadLevel(2, lvl)) {
        cout << "Failed to load level" << endl;
        return 1;
    }

    SimpleAlgoResult res = GraphAlgorithms::dijkstra(lvl.graph, lvl.startVertex);

    sf::Font font;
    if (!font.loadFromFile("assets/arial.ttf")) {
        cout << "Font not found; update path in main_check.cpp" << endl;
        return 1;
    }

    sf::RenderWindow window(sf::VideoMode(1000, 600), "Vault Heist: The Escape Network - Check");
    Renderer renderer;
    StatePanel panel;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
        }

        window.clear(sf::Color(16, 20, 28));
        renderer.drawGraph(window, font, lvl.graph, res);
        panel.draw(window, font, lvl.graph, res);
        window.display();
    }

    return 0;
}