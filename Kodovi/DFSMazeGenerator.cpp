#include "DFSMazeGenerator.h"
#include <algorithm>
#include <iostream>
#include <random>
#include <stack>

bool shouldSkip(Maze* maze, int row, int col)
{
	if (row <= 0 || row >= maze->getNumberOfRows() - 1 || col <= 0 || col >= maze->getNumberOfColumns() - 1)
		return true;
	int count = 0;
	for (auto direction : MazeGenerator::directions) {
		int newRow = row + direction.first;
		int newCol = col + direction.second;
		if (maze->isInBounds(newRow, newCol))
			if (maze->at(newRow, newCol) == Maze::CellType::EMPTY)
				++count;
	}
	return count > 1;
}

void DFSMazeGenerator::generatePaths(Maze* maze)
{
	std::pair<int, int> start = mazeInfo.getEntrance();
	++start.first;
	std::stack<std::pair<int, int> > stack;
	stack.push(start);
	while (!stack.empty()) {
		std::pair<int, int> current = stack.top();
		stack.pop();
		if (shouldSkip(maze, current.first, current.second)) continue;
		maze->at(current.first, current.second) = Maze::CellType::EMPTY;
		int indecies[] = { 0, 1, 2, 3 };
		std::shuffle(std::begin(indecies), std::end(indecies), std::default_random_engine(std::random_device()()));
		for (int index : indecies) {
			int newRow = current.first + MazeGenerator::directions[index].first;
			int newCol = current.second + MazeGenerator::directions[index].second;
			if (maze->isInBounds(newRow, newCol) && maze->at(newRow, newCol) == Maze::CellType::WALL) {
				stack.push(std::make_pair(newRow, newCol));
			}
		}
	}
	maze->at(mazeInfo.getExit().first-1, mazeInfo.getExit().second) = Maze::CellType::EMPTY;
}

