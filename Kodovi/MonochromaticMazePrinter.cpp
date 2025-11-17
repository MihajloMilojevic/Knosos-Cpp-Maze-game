#include "MonochromaticMazePrinter.h"

MonochromaticMazePrinter::MonochromaticMazePrinter(std::ostream& out) : BaseMazePrinter(out) {}

void MonochromaticMazePrinter::printCell(Maze& maze, MazeInfo& info, int row, int col)
{
	// Simply print the cell as a character without any color formatting
	Maze::CellType cell = maze.at(row, col);
	char character = static_cast<char>(cell);
	out << character;
}