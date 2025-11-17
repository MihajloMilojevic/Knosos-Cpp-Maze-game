#include "MazeSolver.h"

// private recursive function to perform depth-first search and find the path
void dfsPath(
	Maze& maze, const MazeInfo& info, 
	std::vector<std::pair<int, int>>& path, 
	std::set<std::pair<int, int>>& visited, 
	std::vector<std::pair<int, int>>& bestPath, 
	int row, int col
)
{
	if (row < 0 || row >= maze.getNumberOfRows() || col < 0 || col >= maze.getNumberOfColumns())
		return;
	if (maze.at(row, col) == Maze::CellType::WALL)
		return;
	if (maze.at(row, col) == Maze::CellType::EXIT)
	{
		path.push_back({ row, col });
		if (bestPath.empty() || path.size() < bestPath.size())
		{
			bestPath = path;
		}
		path.pop_back();
		return;
	}
	if (visited.find({ row, col }) != visited.end())
		return;
	path.push_back({ row, col });
	visited.insert({ row, col });
	dfsPath(maze, info, path, visited, bestPath, row + 1, col);
	dfsPath(maze, info, path, visited, bestPath, row - 1, col);
	dfsPath(maze, info, path, visited, bestPath, row, col + 1);
	dfsPath(maze, info, path, visited, bestPath, row, col - 1);
	path.pop_back();
}


// private recursive function to perform depth-first search
bool dfsCheck(
	Maze& maze, const MazeInfo& info,
	std::set<std::pair<int, int>>& visited,
	int row, int col
)
{
	if (row < 0 || row >= maze.getNumberOfRows() || col < 0 || col >= maze.getNumberOfColumns())
		return false;
	if (maze.at(row, col) == Maze::CellType::WALL)
		return false;
	if (maze.at(row, col) == Maze::CellType::EXIT)
	{
		return true;
	}
	if (visited.find({ row, col }) != visited.end())
		return false;
	visited.insert({ row, col });
	bool d1 = dfsCheck(maze, info, visited, row + 1, col);
	if (d1) return true;
	bool d2 = dfsCheck(maze, info, visited, row - 1, col);
	if (d2) return true;
	bool d3 = dfsCheck(maze, info, visited, row, col + 1);
	if (d3) return true;
	bool d4 = dfsCheck(maze, info, visited, row, col - 1);
	if (d4) return true;
	return false;
}

// public static method to solve the maze
// it runs a depth-first search starting from the entrance of the maze
std::vector<std::pair<int, int>> MazeSolver::solveMaze(Maze& maze, const MazeInfo& info)
{
	std::vector<std::pair<int, int>> path;
	std::vector<std::pair<int, int>> bestPath;
	std::set<std::pair<int, int>> visited;
	dfsPath(maze, info, path, visited, bestPath, info.getEntrance().first, info.getEntrance().second);
	return bestPath;
}

bool MazeSolver::isSolvable(Maze& maze, const MazeInfo& info)
{
	std::set<std::pair<int, int>> visited;
	return dfsCheck(maze, info, visited, info.getEntrance().first, info.getEntrance().second);
}
