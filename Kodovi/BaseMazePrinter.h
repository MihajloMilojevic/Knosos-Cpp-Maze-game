#ifndef BASEMAZEPRINTER_H
#define BASEMAZEPRINTER_H

/*
* BaseMazePrinter.h
* This header file declares the BaseMazePrinter class, which serves as an abstract base class for printing mazes.
* It includes methods to print the maze and its cells, and is designed to be inherited by specific maze printer implementations.
* 
* 
* Author: Mihajlo Milojevic
*/

#include <iostream>
#include "Maze.h"
#include "MazeInfo.h"

class BaseMazePrinter
{
public:
	// Constructor that takes an output stream reference for printing the maze.
	// This is output stream is where the maze will be printed.
	BaseMazePrinter(std::ostream&);
	BaseMazePrinter(const BaseMazePrinter&);
	BaseMazePrinter(const BaseMazePrinter&&) noexcept;
	// Print maze method that takes a Maze object and a MazeInfo object.
	// It loops through the maze and calls printCell for each cell.
	virtual void printMaze(Maze&, MazeInfo&);
protected:
	// Pure virtual function that must be implemented by derived classes to print a specific cell in the maze
	// based on its coordinates.
	virtual void printCell(Maze&, MazeInfo&, int, int) = 0;

	std::ostream& out;
};

#endif // !BASEMAZEPRINTER_H
