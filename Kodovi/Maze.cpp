#include "Maze.h"
#include "MazeErrors.h"
#include <set>

Maze::Maze(): 
	numberOfRows(0), 
	numberOfColumns(0), 
	cells(nullptr)
{}

Maze::Maze(Maze&& other) noexcept :
	numberOfRows(other.numberOfRows),
	numberOfColumns(other.numberOfColumns),
	cells(other.cells)
{
	other.numberOfRows = 0;
	other.numberOfColumns = 0;
	other.cells = nullptr;
}

Maze::Maze(const Maze& other) : 
	numberOfRows(other.numberOfRows), 
	numberOfColumns(other.numberOfColumns),
	cells(new CellType[other.numberOfRows * other.numberOfColumns])
{
	for (int row = 0; row < numberOfRows; ++row)
	{
		for (int col = 0; col < numberOfColumns; ++col)
		{
			at(row, col) = other.cells[row * numberOfColumns + col];
		}
	}
}

Maze::Maze(int numberOfRows, int numberOfColumns):
	numberOfRows(numberOfRows),
	numberOfColumns(numberOfColumns),
	cells(new CellType[numberOfRows * numberOfColumns])
{
	for (int i = 0; i < numberOfRows * numberOfColumns; ++i)
	{
		cells[i] = CellType::EMPTY;
	}
}

Maze::~Maze()
{
	delete[] cells;
}

void Maze::setNumberOfRows(int newNumberOfRows)
{
	resize(newNumberOfRows, numberOfColumns);
}

void Maze::setNumberOfColumns(int newNumberOfColumns)
{
	resize(numberOfRows, newNumberOfColumns);
}

int Maze::getNumberOfRows() const
{
	return numberOfRows;
}

int Maze::getNumberOfColumns() const
{
	return numberOfColumns;
}

Maze::CellType& Maze::at(int row, int col)
{
	if (row < 0 || row >= numberOfRows || col < 0 || col >= numberOfColumns)
		throw std::out_of_range("Invalid cell coordinates");
	return cells[row * numberOfColumns + col];
}

bool Maze::isInBounds(int row, int col) const
{
	return row >= 0 && row < numberOfRows && col >= 0 && col < numberOfColumns;
}


void Maze::resize(int newNumberOfRows, int newNumberOfColumns)
{
	CellType* newCells = new CellType[newNumberOfRows * newNumberOfColumns];
	for (int i = 0; i < newNumberOfRows; ++i)
	{
		for (int j = 0; j < newNumberOfColumns; ++j)
		{
			if (i < numberOfRows && j < numberOfColumns && cells != nullptr)
				newCells[i * newNumberOfColumns + j] = at(i, j);
			else
				newCells[i * newNumberOfColumns + j] = CellType::EMPTY;
		}
	}
	delete[] cells;
	cells = newCells;
	numberOfRows = newNumberOfRows;
	numberOfColumns = newNumberOfColumns;
}

Maze& Maze::operator=(Maze&& other) noexcept
{
	if (this == &other)
		return *this;
	cells = other.cells;
	numberOfRows = other.numberOfRows;
	numberOfColumns = other.numberOfColumns;
	other.cells = nullptr;
	other.numberOfRows = 0;
	other.numberOfColumns = 0;
	return *this;
}
