#pragma once
#include <cmath>
#include <string>
#include <SFML/Graphics.hpp>
#include "Graph.h"
#include "GraphAlgorithms.h"

using namespace std;

// City graph (districts aur streets) ko screen par draw karega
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

    // Check karega ke edge ID chosenEdges mein hai ya nahi
    bool isEdgeChosen(const SimpleAlgoResult& res, int edgeId) const
    {
        for (int i = 0; i < res.chosenEdgeCount; i++) {
            if (res.chosenEdges[i] == edgeId) return true;
        }
        return false;
    }

    // Check karega ke vertex ID cutVertices mein hai ya nahi
    bool isCutVertex(const SimpleAlgoResult& res, int vId) const
    {
        for (int i = 0; i < res.cutVertexCount; i++) {
            if (res.cutVertices[i] == vId) return true;
        }
        return false;
    }

    // Check karega ke vertex ID order mein visited hai ya nahi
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
        neutralNodeColor = sf::Color(60, 72, 92);
        visitedNodeColor = sf::Color(45, 145, 130);
        cutNodeColor = sf::Color(215, 75, 75);
        edgeColor = sf::Color(150, 165, 185);
        chosenEdgeColor = sf::Color(85, 215, 120);
        labelColor = sf::Color(245, 248, 252);
        weightColor = sf::Color(245, 205, 90);
    }

    void drawGraph(sf::RenderWindow& window, const sf::Font& font,
        const Graph& g, const SimpleAlgoResult& res)
    {
        // 1. Pehle sab streets (edges) draw karega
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

            // Edge weight ya capacity midpoint par likhega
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
            wText.setCharacterSize(13);
            wText.setFillColor(weightColor);
            wText.setPosition(sf::Vector2f((p1.x + p2.x) * 0.5f - 14.0f,
                (p1.y + p2.y) * 0.5f - 16.0f));
            window.draw(wText);
        }

        // 2. Ab sab districts (vertices) draw karega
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
            vText.setCharacterSize(13);
            vText.setFillColor(labelColor);
            vText.setPosition(sf::Vector2f(v.x - nodeRadius, v.y + nodeRadius + 4.0f));
            window.draw(vText);
        }
    }
};