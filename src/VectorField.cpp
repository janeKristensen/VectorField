
#include "VectorField.hpp"

VectorField::VectorField(int gridSize, int cellSize)
{
	m_gridSize = gridSize;
	m_cellSize = cellSize;
	
	for (int i = 0; i < gridSize; i++)
	{
		for (int j = 0; j < gridSize; j++)
		{
			m_grid.push_back(Cell(0, { j, i }, cellSize));
		}	
	}
}

Cell& VectorField::getCellAt(int x, int y)
{
	return m_grid.at(y * m_gridSize + x);
}

void VectorField::setValue(sf::Vector2f mousePosition)
{
	sf::Vector2i position = convertToGridPosition(mousePosition);
	for (auto& cell : m_grid)
	{
		int x = abs(cell.position.x - position.x);
		int y = abs(cell.position.y - position.y);
		cell.value = x + y;
	}
	for (auto& cell : m_grid)
	{
		setVector(cell);
	}
}

sf::Vector2i VectorField::convertToGridPosition(sf::Vector2f worldPosition)
{
	return { (int)(worldPosition.x /  m_cellSize), (int)(worldPosition.y / m_cellSize) };
}

void VectorField::setVector(Cell& cell)
{
	std::vector<Cell> neighbors = getNeighbors(cell.position);
	Cell* lowest = nullptr;
	for (int i = 0; i < neighbors.size(); i++)
	{
		if (!lowest)
		{
			lowest = &neighbors[i];
		}
		else if (neighbors[i].value < lowest->value)
		{
			lowest = &neighbors[i];
		}
	}
	if (lowest)
	{
		getCellAt(cell.position.x, cell.position.y).vector = (sf::Vector2f)(lowest->position - cell.position);
	}
}

std::vector<Cell> VectorField::getNeighbors(sf::Vector2i position)
{
	int x = position.x;
	int y = position.y;
	std::vector<Cell> neighbors;

	if (y > 0)
	{
		neighbors.push_back(getCellAt(x, y - 1));
	}
	
	neighbors.push_back(getCellAt(x, y));

	if (y < m_gridSize - 1)
	{
		neighbors.push_back(getCellAt(x, y + 1));
	}

	if (x > 0)
	{
		if (y > 0)
		{
			neighbors.push_back(getCellAt(x - 1, y - 1));
		}
		
		neighbors.push_back(getCellAt(x - 1, y));

		if (y < m_gridSize - 1)
		{
			neighbors.push_back(getCellAt(x - 1, y + 1));
		}
		
	}
	if (x < m_gridSize - 1)
	{
		if (y > 0)
		{
			neighbors.push_back(getCellAt(x + 1, y - 1));
		}

		neighbors.push_back(getCellAt(x + 1, y));

		if (y < m_gridSize - 1)
		{
			neighbors.push_back(getCellAt(x + 1, y + 1));
		}
	}

	return neighbors;
}

std::vector<Cell>& VectorField::getCells()
{
	return m_grid;
}

void VectorField::draw(sf::RenderWindow& window)
{
	texts.clear();

	for (auto& cell : getCells())
	{
		sf::RectangleShape shape = sf::RectangleShape({ (float)m_cellSize, (float)m_cellSize });
		shape.setPosition({ (float)(cell.position.x * m_cellSize), (float)(cell.position.y * m_cellSize) });
		shape.setOutlineColor(sf::Color::Black);
		shape.setOutlineThickness(2);
		shape.setFillColor(sf::Color::Red);
		auto position = shape.getPosition();
		window.draw(shape);

		std::string str = "value: " + std::to_string(cell.value) + "\n"
			+ std::format("{:.0f}", cell.vector.x) + ", " + std::format("{:.0f}", cell.vector.y);
		sf::Text text = sf::Text(font, str);
		text.setCharacterSize(32);
		text.setPosition(position);
		texts.push_back(text);

		sf::VertexArray vertices = sf::VertexArray(sf::PrimitiveType::LineStrip, 2);
		vertices[0].position = shape.getPosition() + sf::Vector2f{ (float)(m_cellSize / 2), (float)(m_cellSize / 2) };
		vertices[1].position = { 
			position.x + (m_cellSize / 2) + ((m_cellSize / 2) * cell.vector.x), 
			position.y + (m_cellSize / 2) + ((m_cellSize / 2) * cell.vector.y) 
		};
		vertices[0].color = sf::Color::Black;
		vertices[1].color = sf::Color::Black;
		window.draw(vertices);
	}

	for (auto& txt : texts)
	{
		window.draw(txt);
	}
}
