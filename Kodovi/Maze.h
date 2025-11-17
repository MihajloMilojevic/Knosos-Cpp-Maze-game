#ifndef MAZE_H
#define MAZE_H

/*
* Maze.h
* Class that represents a maze. Maze is a grid of cells, 
* each cell can be empty, a wall, an object, a player, an entrance, an exit or an enemy.
* This class is responsible for managing memory allocation and deallocation for the maze cells.
* It provides methods to access and modify the cells, check bounds, and resize the maze.
* 
* Author: Mihajlo Milojevic
* 
*/

#include <utility>
#include <set>
#include <iostream>

class Maze
{
public:
	/*
	* Enum representing the type of cell in the maze.
	* Each type is represented by a character provided by the specification
	*/
	enum CellType
	{
		EMPTY = ' ',
		WALL = '#',
		OBJECT = 'P',
		PLAYER = 'R',
		ENTRANCE = 'U',
		EXIT = 'I',
		ENEMY = 'M'
	};
	Maze();
	Maze(Maze&&) noexcept;	// Move constructor
	Maze(const Maze&); // Copy constructor
	Maze(int, int);	// Create a maze with specified number of rows and columns
	~Maze();
	// Resizes the maze to the specified number of rows leaving the number of columns unchanged
	void setNumberOfRows(int);
	// Resizes the maze to the specified number of columns leaving the number of rows unchanged
	void setNumberOfColumns(int);
	int getNumberOfRows() const;
	int getNumberOfColumns() const;
	// Returns a reference to the cell at the specified row and column
	CellType& at(int, int);

	// Checks if the specified row and column are within the bounds of the maze
	bool isInBounds(int, int) const;
	Maze& operator=(Maze&&) noexcept; // Move assignment operator
private:

	// Resizes the maze to the specified number of rows and columns
	// Allocates new memory for the cells and copies the existing cells to the new memory
	// If the new size is larger than the current size, the new cells are initialized to EMPTY
	void resize(int, int);

	int numberOfRows;
	int numberOfColumns;
	
	CellType* cells;
};


#endif // !MAZE_H
