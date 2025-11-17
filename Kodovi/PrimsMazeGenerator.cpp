#include "PrimsMazeGenerator.h"
#include "Maze.h"
#include <vector>
#include <random>

MazeInfo PrimsMazeGenerator::generateMaze(Maze* maze, int numberOfObjects)
{
	mazeInfo.setNumberOfObjects(numberOfObjects);
	initializeMaze(maze);
	generatePaths(maze);
	generateEntrance(maze);
	generateExit(maze);
	generatePlayer(maze);
	generateEnemy(maze);
	generateObjects(maze);
	return mazeInfo;
}

void PrimsMazeGenerator::generatePaths(Maze* maze)
{
	std::vector<std::pair<int, int>> open;
	// starting point
	int randomRow = rand() % (maze->getNumberOfRows() - 2) + 1;
	int randomCol = rand() % (maze->getNumberOfColumns() - 2) + 1;
	std::pair<int, int> start = std::make_pair(randomRow, randomCol);
	maze->at(start.first, start.second) = Maze::CellType::EMPTY;

	open.push_back(start);
	
	while (open.size()) {
		int randomIndex = rand() % open.size();
		std::pair<int, int> current = open[randomIndex];
		open.erase(open.begin() + randomIndex);
		std::vector<std::pair<int, int>> neighbors;
		if (current.first - 2 >= 0) {
			neighbors.push_back(std::make_pair(current.first - 2, current.second));
		}
		if (current.first + 2 < maze->getNumberOfRows()) {
			neighbors.push_back(std::make_pair(current.first + 2, current.second));
		}
		if (current.second - 2 >= 0) {
			neighbors.push_back(std::make_pair(current.first, current.second - 2));
		}
		if (current.second + 2 < maze->getNumberOfColumns()) {
			neighbors.push_back(std::make_pair(current.first, current.second + 2));
		}
		for (auto neighbor : neighbors) {
			if (maze->at(neighbor.first, neighbor.second) == Maze::CellType::WALL) {
				maze->at(neighbor.first, neighbor.second) = Maze::CellType::EMPTY;
				maze->at(neighbor.first + (current.first - neighbor.first) / 2, neighbor.second + (current.second - neighbor.second) / 2) = Maze::CellType::EMPTY;
				open.push_back(neighbor);
			}
		}
	}

	// add border walls
	for (int i = 0; i < maze->getNumberOfRows(); ++i) {
		maze->at(i, 0) = Maze::CellType::WALL;
		maze->at(i, maze->getNumberOfColumns() - 1) = Maze::CellType::WALL;
	}
	for (int i = 0; i < maze->getNumberOfColumns(); ++i) {
		maze->at(0, i) = Maze::CellType::WALL;
		maze->at(maze->getNumberOfRows() - 1, i) = Maze::CellType::WALL;
	}
}

void PrimsMazeGenerator::generateEntrance(Maze* maze)
{
	std::vector<int> possibleCols;
	for (int i = 1; i < maze->getNumberOfColumns() - 1; ++i) {
		if (maze->at(1, i) == Maze::CellType::EMPTY) {
			possibleCols.push_back(i);
		}
	}
	int randomIndex = rand() % possibleCols.size();
	maze->at(0, possibleCols[randomIndex]) = Maze::CellType::ENTRANCE;
	mazeInfo.setEntrance(0, possibleCols[randomIndex]);
}

void PrimsMazeGenerator::generateExit(Maze* maze)
{
	std::vector<int> possibleCols;
	for (int i = 1; i < maze->getNumberOfColumns() - 1; ++i) {
		if (maze->at(maze->getNumberOfRows() - 2, i) != Maze::CellType::WALL) {
			possibleCols.push_back(i);
		}
	}
	int randomIndex = rand() % possibleCols.size();
	maze->at(maze->getNumberOfRows() - 1, possibleCols[randomIndex]) = Maze::CellType::EXIT;
	mazeInfo.setExit(maze->getNumberOfRows() - 1, possibleCols[randomIndex]);
}

