#include "ColoredMazePrinter.h"

ColoredMazePrinter::ColoredMazePrinter(std::ostream& out) : BaseMazePrinter(out) {}

void ColoredMazePrinter::printCell(Maze& maze, MazeInfo& info, int row, int col)
{
	Maze::CellType cell = maze.at(row, col);
	printColoredCell(out, cell);
}

void ColoredMazePrinter::printColoredCell(std::ostream& out, Maze::CellType cell)
{
	char character = static_cast<char>(cell);
	switch (cell)
	{
	case Maze::EMPTY:
		out << character;
		break;
	case Maze::WALL:
		out << character;
		break;
	case Maze::OBJECT:
		out << "\033[36m" << character << "\033[0m";
		break;
	case Maze::PLAYER:
		out << "\033[32m" << character << "\033[0m";
		break;
	case Maze::ENTRANCE:
		out << "\033[33m" << character << "\033[0m";
		break;
	case Maze::EXIT:
		out << "\033[33m" << character << "\033[0m";
		break;
	case Maze::ENEMY:
		out << "\033[31m" << character << "\033[0m";
		break;
	default:
		out << character;
		break;
	}
}
