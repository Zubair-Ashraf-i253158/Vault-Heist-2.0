#pragma once
#include <string>
#include <SFML/Graphics.hpp>
#include "Graph.h"
#include "GraphAlgorithms.h"

using namespace std;


class StatePanel //Side panel algorithm ki state dikhata hai
{
private:
    sf::RectangleShape panelBox;
    sf::Vector2f position;
    sf::Vector2f size;
    sf::Color bgColor;
    sf::Color borderColor;
    sf::Color textColor;
    sf::Color accentColor;

    
    string buildSummaryText(const Graph& g, const SimpleAlgoResult& res) const//Graph aur algorithm result ki information text mein convert karta hai
    {
        string out = "";
        out += "Status: " + res.message + "\n";
        out += "Value: " + to_string(res.resultValue) + "\n";
        out += string("Cycle: ") + (res.hasCycle ? "Yes" : "No") + "\n\n";

        out += "Order / Queue / Path:\n";

        
        if (res.orderCount == 0)
        {
            out += "  none\n";
        }
        else
        {
            out += "  ";
            for (int i = 0; i < res.orderCount; i++)
            {
                int vId = res.order[i];

                
                if (vId >= 0 && vId < g.vertexCount)
                {
                    out += g.vertices[vId].label;
                }
                else
                {
                    out += to_string(vId);
                }
                if (i + 1 < res.orderCount) out += " -> ";
            }
            out += "\n";
        }

        out += "\nDistances:\n";
        bool anyDist = false;

        //Sirf valid distances ko summary mein show karta hai
        for (int i = 0; i < g.vertexCount; i++)
        {
            if (res.dist[i] != -1 && res.dist[i] != GraphAlgorithms::INF)
            {
                out += "  " + g.vertices[i].label + ": " + to_string(res.dist[i]) + "\n";
                anyDist = true;
            }
        }
        if (!anyDist) out += "  (n/a)\n";

        out += "\nSelected Edges: " + to_string(res.chosenEdgeCount) + "\n";
        out += "Cut Vertices: " + to_string(res.cutVertexCount) + "\n";
        return out;
    }

public:
    StatePanel(float x = 620.0f, float y = 70.0f, float w = 350.0f, float h = 460.0f)//Panel ki position aur size set karta hai
    {
        position = sf::Vector2f(x, y);
        size = sf::Vector2f(w, h);
        bgColor = sf::Color(45, 45, 45);
        borderColor = sf::Color(255, 120, 120);
        textColor = sf::Color(235, 240, 248);
        accentColor = sf::Color(90, 200, 160);

        
        panelBox.setPosition(position);
        panelBox.setSize(size);
        panelBox.setFillColor(bgColor);
        panelBox.setOutlineColor(borderColor);
        panelBox.setOutlineThickness(2.0f);
    }

    void setBounds(float x, float y, float w, float h)//Panel ki position aur size update karta hai
    {
        position = sf::Vector2f(x, y);
        size = sf::Vector2f(w, h);
        panelBox.setPosition(position);
        panelBox.setSize(size);
    }

    void draw(sf::RenderWindow& window, const sf::Font& font,
        const Graph& g, const SimpleAlgoResult& res)//Panel par algorithm ki state draw karta hai
    {
        window.draw(panelBox);

        
        sf::Text titleText;
        titleText.setFont(font);
        titleText.setString("ALGORITHM STATE");
        titleText.setCharacterSize(25);
        titleText.setFillColor(sf::Color(255,100,100));
        titleText.setPosition(sf::Vector2f(position.x + 14.0f, position.y + 12.0f));
        window.draw(titleText);

       
        sf::Text bodyText;
        bodyText.setFont(font);
        bodyText.setString(buildSummaryText(g, res));
        bodyText.setCharacterSize(20);
        bodyText.setFillColor(textColor);
        bodyText.setPosition(sf::Vector2f(position.x + 14.0f, position.y + 44.0f));
        window.draw(bodyText);
    }
    void drawCustom(sf::RenderWindow& window, const sf::Font& font,
        const string& title, const string& body)//Act 1 ki live state panel par show karega
    {
        window.draw(panelBox);

        sf::Text titleText;
        titleText.setFont(font);
        titleText.setString(title);
        titleText.setCharacterSize(20);
        titleText.setFillColor(sf::Color(255, 100, 100));
        titleText.setPosition(sf::Vector2f(position.x + 14.0f, position.y + 12.0f));
        window.draw(titleText);

        sf::Text bodyText;
        bodyText.setFont(font);
        bodyText.setString(body);
        bodyText.setCharacterSize(16);
        bodyText.setFillColor(textColor);
        bodyText.setPosition(sf::Vector2f(position.x + 14.0f, position.y + 44.0f));
        window.draw(bodyText);
    }
};