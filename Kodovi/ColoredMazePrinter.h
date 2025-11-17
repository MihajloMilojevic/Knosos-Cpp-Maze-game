#ifndef COLOREDMAZEPRINTER_H
#define COLOREDMAZEPRINTER_H

/*
* ColoredMazePrinter.h
* This header file declares the ColoredMazePrinter class, which inherits from BaseMazePrinter.
* It provides functionality to print mazes with colored cells based on their types.
* 
* Author: Mihajlo Milojevic
*/

#include "BaseMazePrinter.h"

class ColoredMazePrinter : public BaseMazePrinter {
public:
    ColoredMazePrinter(std::ostream& out);
protected:
    void printCell(Maze& maze, MazeInfo& info, int row, int col) override;
	// Functionality to print a cell with color based on its type.
	// Its implemented as a specific function so any class derived from this can use this functionality.
	static void printColoredCell(std::ostream& out, Maze::CellType cell);
};

#endif // !COLOREDMAZEPRINTER_H