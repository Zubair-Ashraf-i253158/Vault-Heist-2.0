#pragma once
#include <cmath>
#include <string>
#include <SFML/Graphics.hpp>
#include "Graph.h"
#include "GraphAlgorithms.h"

using namespace std;


class Renderer {
private:
    float nodeRadius;
    sf::Color neutralNodeColor;
    sf::Color visitedNodeColor;
    sf::Color cutNodeColor;
    sf::Color edgeColor;
    sf::Color chosenEdgeColor;
    sf::Color labelColor;
    sf::Color weightColor;

    
    bool isEdgeChosen(const SimpleAlgoResult& res, int edgeId) const
    {
        for (int i = 0; i < res.chosenEdgeCount; i++) {
            if (res.chosenEdges[i] == edgeId) return true;
        }
        return false;
    }

    
    bool isCutVertex(const SimpleAlgoResult& res, int vId) const
    {
        for (int i = 0; i < res.cutVertexCount; i++) {
            if (res.cutVertices[i] == vId) return true;
        }
        return false;
    }

    //Check karega ke vertex ID order mein visited hai ya nahi
    bool isVisitedVertex(const SimpleAlgoResult& res, int vId) const
    {
        for (int i = 0; i < res.orderCount; i++) {
            if (res.order[i] == vId) return true;
        }
        return false;
    }

public:
    Renderer(float radius = 22.0f)
    {
        nodeRadius = radius;
        neutralNodeColor = sf::Color::Black;
        visitedNodeColor = sf::Color(255,80,80);
        cutNodeColor = sf::Color(215, 75, 75);
        edgeColor = sf::Color(150, 165, 185);
        chosenEdgeColor = sf::Color(85, 215, 120);
        labelColor = sf::Color(245, 248, 252);
        weightColor = sf::Color::White;
    }

    void drawGraph(sf::RenderWindow& window, const sf::Font& font,
        const Graph& g, const SimpleAlgoResult& res)
    {
        //Pehle sab streets edges draw karega
        for (int i = 0; i < g.edgeCount; i++) {
            const Edge& e = g.edges[i];
            if (e.from < 0 || e.from >= g.vertexCount || e.to < 0 || e.to >= g.vertexCount) {
                continue;
            }

            sf::Vector2f p1(g.vertices[e.from].x, g.vertices[e.from].y);
            sf::Vector2f p2(g.vertices[e.to].x, g.vertices[e.to].y);

            float dx = p2.x - p1.x;
            float dy = p2.y - p1.y;
            float len = sqrt(dx * dx + dy * dy);
            if (len < 1.0f) continue;

            float angleDeg = atan2(dy, dx) * 180.0f / 3.14159265f;
            sf::Color lineCol = isEdgeChosen(res, e.id) ? chosenEdgeColor : edgeColor;

            sf::RectangleShape line(sf::Vector2f(len, isEdgeChosen(res, e.id) ? 4.0f : 2.5f));
            line.setPosition(p1);
            line.setRotation(angleDeg);
            line.setFillColor(lineCol);
            window.draw(line);

            //Edge weight ya capacity midpoint 
            string tag = "";
            if (e.capacity > 0) {
                tag = "c:" + to_string(e.capacity);
            }
            else {
                tag = "w:" + to_string(e.weight);
            }
            if (e.directed) {
                tag += " ->";
            }

            sf::Text wText;
            wText.setFont(font);
            wText.setString(tag);
            wText.setCharacterSize(16);
            wText.setFillColor(weightColor);
            wText.setPosition(sf::Vector2f((p1.x + p2.x) * 0.5f - 14.0f,
                (p1.y + p2.y) * 0.5f - 16.0f));
            window.draw(wText);
        }

        //Ab sab districts vertices draw karega
        for (int i = 0; i < g.vertexCount; i++) {
            const Vertex& v = g.vertices[i];

            sf::Color fillCol = neutralNodeColor;
            if (isCutVertex(res, v.id)) {
                fillCol = cutNodeColor;
            }
            else if (isVisitedVertex(res, v.id)) {
                fillCol = visitedNodeColor;
            }

            sf::CircleShape circle(nodeRadius);
            circle.setOrigin(sf::Vector2f(nodeRadius, nodeRadius));
            circle.setPosition(sf::Vector2f(v.x, v.y));
            circle.setFillColor(fillCol);
            circle.setOutlineThickness(2.5f);
            circle.setOutlineColor(sf::Color(220, 230, 240));
            window.draw(circle);

            sf::Text vText;
            vText.setFont(font);
            vText.setString(v.label);
            vText.setCharacterSize(15);
            vText.setFillColor(labelColor);
            vText.setPosition(sf::Vector2f(v.x - nodeRadius, v.y + nodeRadius + 4.0f));
            window.draw(vText);
        }
    }
    //Mouse click par konsa vertex click hua uska ID return karega -1 agar koi nahi
    int getClickedVertex(const Graph& g, float mx, float my) const
    {
        for (int i = 0; i < g.vertexCount; i++) {
            float dx = mx - g.vertices[i].x;
            float dy = my - g.vertices[i].y;
            if (dx * dx + dy * dy <= (nodeRadius + 6.0f) * (nodeRadius + 6.0f)) {
                return g.vertices[i].id;
            }
        }
        return -1;
    }

    //nodeState 0=unvisited, 1=frontier blue, 2=selected gold, 3=visited green
    //edgeState  0=normal, 1=candidate(gold), 2=accepted(green), 3=rejected(red)
    void drawGraphWithStates(sf::RenderWindow& window, const sf::Font& font,
        const Graph& g, const int nodeState[], const int edgeState[] = nullptr)
    {
        for (int i = 0; i < g.edgeCount; i++) {
            const Edge& e = g.edges[i];
            if (e.from < 0 || e.from >= g.vertexCount || e.to < 0 || e.to >= g.vertexCount) continue;

            sf::Vector2f p1(g.vertices[e.from].x, g.vertices[e.from].y);
            sf::Vector2f p2(g.vertices[e.to].x, g.vertices[e.to].y);

            float dx = p2.x - p1.x;
            float dy = p2.y - p1.y;
            float len = sqrt(dx * dx + dy * dy);
            if (len < 1.0f) continue;

            sf::Color eCol = edgeColor;
            float thickness = 2.5f;
            if (edgeState != nullptr) {
                if (edgeState[e.id] == 1) { eCol = sf::Color(245, 200, 60); thickness = 4.5f; }      // Gold
                else if (edgeState[e.id] == 2) { eCol = sf::Color(85, 215, 120); thickness = 4.5f; } // Green
                else if (edgeState[e.id] == 3) { eCol = sf::Color(215, 75, 75); thickness = 2.5f; }  // Red
            }

            float angleDeg = atan2(dy, dx) * 180.0f / 3.14159265f;
            sf::RectangleShape line(sf::Vector2f(len, thickness));
            line.setPosition(p1);
            line.setRotation(angleDeg);
            line.setFillColor(eCol);
            window.draw(line);

            sf::Text wText;
            wText.setFont(font);
            wText.setString("w:" + to_string(e.weight));
            wText.setCharacterSize(15);
            wText.setFillColor(weightColor);
            wText.setPosition(sf::Vector2f((p1.x + p2.x) * 0.5f - 14.0f,
                (p1.y + p2.y) * 0.5f - 16.0f));
            window.draw(wText);
        }

        for (int i = 0; i < g.vertexCount; i++) {
            const Vertex& v = g.vertices[i];
            sf::Color fillCol = sf::Color(55, 60, 72);
            sf::Color outCol = sf::Color(220, 230, 240);
            if (nodeState[v.id] == 1) fillCol = sf::Color(55, 115, 200);
            else if (nodeState[v.id] == 2) { fillCol = sf::Color(220, 175, 45); outCol = sf::Color::White; }
            else if (nodeState[v.id] == 3) fillCol = sf::Color(45, 165, 125);

            sf::CircleShape circle(nodeRadius);
            circle.setOrigin(sf::Vector2f(nodeRadius, nodeRadius));
            circle.setPosition(sf::Vector2f(v.x, v.y));
            circle.setFillColor(fillCol);
            circle.setOutlineThickness(2.5f);
            circle.setOutlineColor(outCol);
            window.draw(circle);

            sf::Text idTxt;
            idTxt.setFont(font);
            idTxt.setString(to_string(v.id));
            idTxt.setCharacterSize(16);
            idTxt.setFillColor(sf::Color::White);
            idTxt.setPosition(sf::Vector2f(v.x - 5.0f, v.y - 10.0f));
            window.draw(idTxt);

            sf::Text vText;
            vText.setFont(font);
            vText.setString(v.label);
            vText.setCharacterSize(14);
            vText.setFillColor(labelColor);
            vText.setPosition(sf::Vector2f(v.x - nodeRadius, v.y + nodeRadius + 4.0f));
            window.draw(vText);
        }
    }
};