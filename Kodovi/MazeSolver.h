#ifndef MAZESOLVER_H
#define MAZESOLVER_H

/*
* MazeSolver.h
* This header file declares the MazeSolver class, which provides functionality to solve mazes.
* It includes methods to find a path through a given maze based on the provided maze information.
* The MazeSolver class is designed to work with the Maze class and MazeInfo structure.
* 
* Author: Mihajlo Milojevic
*/

#include <vector>
#include "Maze.h"
#include "MazeInfo.h"

class MazeSolver
{
public:
	// Takes a Maze object and a MazeInfo object, and returns a vector of pairs representing the path through the maze.
	static std::vector<std::pair<int, int> > solveMaze(Maze& maze, const MazeInfo& info);
	static bool isSolvable(Maze& maze, const MazeInfo& info);

};

#endif // MAZESOLVER_H