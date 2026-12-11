#pragma once
#include <SFML/Graphics.hpp>
#include "Core.h"

class Renderer
{
private:
	int cellSize;
	sf::VertexArray vertices;
	void addCell(int x, int y, sf::Color color);
public:

	Renderer(int cellSize = 4);
	void draw(sf::RenderWindow& window, Mesh& mesh);

};