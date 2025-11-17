#include "BaseMazePrinter.h"

BaseMazePrinter::BaseMazePrinter(std::ostream& out) : out(out) {}

BaseMazePrinter::BaseMazePrinter(const BaseMazePrinter& other) : out(other.out) {}

BaseMazePrinter::BaseMazePrinter(const BaseMazePrinter&&) noexcept : out(out) {}

void BaseMazePrinter::printMaze(Maze& maze, MazeInfo& info)
{
	for (int row = 0; row < maze.getNumberOfRows(); ++row)
	{
		for (int col = 0; col < maze.getNumberOfColumns(); ++col) {
			printCell(maze, info, row, col);
		}
		out << std::endl;
	}
}
