#include "MazeGenerator.h"
#include "MazeErrors.h"
#include <ctime>

const std::pair<int, int> MazeGenerator::directions[4] = {
	{0, 1},
	{0, -1},
	{1, 0},
	{-1, 0}
};

MazeGenerator::MazeGenerator()
{
	srand(time(nullptr));
}

MazeInfo MazeGenerator::generateMaze(Maze* maze, int numberOfObjects)
{
	mazeInfo.setNumberOfObjects(numberOfObjects);
	initializeMaze(maze);
	generateEntrance(maze);
	generateExit(maze);
	generatePaths(maze);
	generatePlayer(maze);
	generateEnemy(maze);
	generateObjects(maze);
	return mazeInfo;
}

void MazeGenerator::initializeMaze(Maze* maze)
{
	for (int i = 0; i < maze->getNumberOfRows(); ++i) {
		for (int j = 0; j < maze->getNumberOfColumns(); ++j) {
			maze->at(i, j) = Maze::CellType::WALL;
		}
	}
}

void MazeGenerator::generateEntrance(Maze* maze) {
	int entranceCol = rand() % (maze->getNumberOfColumns() - 2) + 1;
	maze->at(0, entranceCol) = Maze::CellType::ENTRANCE;
	mazeInfo.setEntrance(0, entranceCol);
}


void MazeGenerator::generateExit(Maze* maze)
{
	int exitCol = rand() % (maze->getNumberOfColumns() - 2) + 1;
	maze->at(maze->getNumberOfRows() - 1, exitCol) = Maze::CellType::EXIT;
	mazeInfo.setExit(maze->getNumberOfRows() - 1, exitCol);
}

void MazeGenerator::generatePlayer(Maze* maze)
{
	maze->at(1, mazeInfo.getEntrance().second) = Maze::CellType::PLAYER;
	mazeInfo.setPlayer(1, mazeInfo.getEntrance().second);
}

void MazeGenerator::generateEnemy(Maze* maze)
{
	int row, col;
	int rows = maze->getNumberOfRows();
	int cols = maze->getNumberOfColumns();
	do {
		row = rand() % (rows - 2) * 2 / 3 + rows/3;
		col = rand() % (cols - 2) + 1;
	} while (maze->at(row, col) != Maze::CellType::EMPTY);
	//std::cout << row << " " << col << std::endl;
	maze->at(row, col) = Maze::CellType::ENEMY;
	mazeInfo.setEnemy(row, col);
}

void MazeGenerator::generateObjects(Maze* maze)
{
	int numberOfObjects = mazeInfo.getNumberOfObjects();
	for (int i = 0; i < numberOfObjects; ++i) {
		int row, col;
		do {
			row = rand() % (maze->getNumberOfRows() - 2) + 1;
			col = rand() % (maze->getNumberOfColumns() - 2) + 1;
		} while (maze->at(row, col) != Maze::CellType::EMPTY);
		maze->at(row, col) = Maze::CellType::OBJECT;
		mazeInfo.addObject(row, col);
	}
}