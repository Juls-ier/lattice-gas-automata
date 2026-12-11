#include "Renderer.h"


Renderer::Renderer(int cellSize) : cellSize(cellSize), vertices(sf::Quads){}

static const sf::Color WALL_COLOR(215, 220, 230);

static const sf::Color PARTICLE_COLORS[5] = {
    sf::Color(0, 0, 0),        
    sf::Color(70, 170, 255),   
    sf::Color(60, 225, 200),   
    sf::Color(255, 205, 80),    
    sf::Color(255, 90, 100)   
};


void Renderer::addCell(int x, int y, sf::Color color)
{
    float s = static_cast<float>(cellSize);
    float px = x * s;
    float py = y * s;
    vertices.append(sf::Vertex(sf::Vector2f(px, py), color));
    vertices.append(sf::Vertex(sf::Vector2f(px + s, py), color));
    vertices.append(sf::Vertex(sf::Vector2f(px + s, py + s), color));
    vertices.append(sf::Vertex(sf::Vector2f(px, py + s), color));
}

void Renderer::draw(sf::RenderWindow& window, Mesh& mesh)
{
    vertices.clear();

    for (int y = 0; y < mesh.H; ++y)
        for (int x = 0; x < mesh.W; ++x)
        {
            if (mesh.isWall(x, y))
            {
                addCell(x, y, WALL_COLOR);
                continue;
            }
            int n = mesh.particleCount(x, y);
            if (n > 0)
                addCell(x, y, PARTICLE_COLORS[n > 4 ? 4 : n]);
        }

    window.draw(vertices);
}
