#pragma once
#include "SFML/Graphics.hpp"
#include <iostream>

class Cell {
public:
	int value;
	sf::Vector2f vector;
	sf::Vector2i position;
	int size;
	Cell(int val, sf::Vector2i pos, int size) : value(val), position(pos), size(size) {}
};

class VectorField{
public:
	VectorField(int gridSize, int cellSize);
	Cell& getCellAt(int x, int y);
	void setValue(sf::Vector2f mousePosition);
	void setVector(Cell& cell);
	std::vector<Cell> getNeighbors(sf::Vector2i position);
	sf::Vector2i convertToGridPosition(sf::Vector2f worldPosition);
	std::vector<Cell>& getCells();
	void draw(sf::RenderWindow& window);

private:
	int m_gridSize = 0;
	int m_cellSize = 0;
	std::vector<Cell> m_grid;
	sf::Font font = sf::Font("Gabriola.ttf");
	std::vector<sf::Text> texts;
};