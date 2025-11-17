#include "FogOfWarColoredMazePrinter.h"

FogOfWarColoredMazePrinter::FogOfWarColoredMazePrinter(std::ostream& out) : ColoredMazePrinter(out) {}

void FogOfWarColoredMazePrinter::printCell(Maze& maze, MazeInfo& info, int row, int col)
{
	
	auto player = info.getPlayer();
	// Calulate the area of the maze that is visible to the player
	int top = player.first - FOG_OF_WAR_DIAMETER / 2;
	int bottom = player.first + FOG_OF_WAR_DIAMETER / 2;
	int left = player.second - FOG_OF_WAR_DIAMETER / 2;
	int right = player.second + FOG_OF_WAR_DIAMETER / 2;

	// Check if the current cell is within the visible area
	bool inFog = row < top || row > bottom || col < left || col > right;

	if (inFog) out << static_cast<char>(Maze::CellType::EMPTY);
	else ColoredMazePrinter::printColoredCell(out, maze.at(row, col));
}
