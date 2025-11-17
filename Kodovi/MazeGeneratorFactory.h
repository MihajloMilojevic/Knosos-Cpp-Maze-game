#ifndef MAZEGENERATORFACTORY_H
#define MAZEGENERATORFACTORY_H

/*
* MazeGeneratorFactory.h
* 
* Factory class for creating instances of MazeGenerator based on the specified algorithm implementation.
* This class provides a static method to create a MazeGenerator object based on the selected algorithm.
* Available algorithms are provided in the MazeGeneratorAlgorithm enum.
* 
* Author: Mihajlo Milojevic
* 
*/

#include "MazeGenerator.h"

class MazeGeneratorFactory
{
public:
	enum MazeGeneratorAlgorithm
	{
		DFS,
		PRIMS,
		KRUSKAL
	};
	static MazeGenerator* CreateMazeGenerator(MazeGeneratorAlgorithm algorithm);
};

#endif // MAZEGENERATORFACTORY_H