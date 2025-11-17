#ifndef DFSMAZEGENERATOR_H
#define DFSMAZEGENERATOR_H

/*
* DFSMazeGenerator.h
* This class implements a maze generator using the Depth-First Search (DFS) algorithm.
* 
* Author: Mihajlo Milojevic
* 
*/

#include "MazeGenerator.h"
class DFSMazeGenerator : public MazeGenerator
{
protected:
	// Override the generatePaths method from MazeGenerator base class
	void generatePaths(Maze*) override;
};



#endif // !DFSMAZEGENERATOR_H