#ifndef MAZEFACTORY_H
#define MAZEFACTORY_H

/*
* MazeFactory.h
* This file provides a factory for creating mazes using different algorithms.
* It handles the creation of mazes based on specified parameters and algorithms.
* Maze Generator is created and destroyed by this factory.
* 
* Author: Mihajlo Milojevic
* 
*/

#include "Maze.h"
#include "MazeGeneratorFactory.h"

class MazeFactory
{
public:
	// This funci
	static void CreateMaze(Maze&, MazeInfo&, int, int, int, MazeGeneratorFactory::MazeGeneratorAlgorithm);
};

#endif // !MAZEFACTORY_H
