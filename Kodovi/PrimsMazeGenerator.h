#ifndef PRIMSMAZEGENERATOR_H
#define PRIMSMAZEGENERATOR_H

/*
* PrimsMazeGenerator.h
* This class implements a maze generator using the Prims algorithm.
*
* Author: Mihajlo Milojevic
*
*/
#include "MazeGenerator.h"
#include <vector>

class PrimsMazeGenerator : public MazeGenerator
{
public:
	MazeInfo generateMaze(Maze*, int) override;
private:
	void generatePaths(Maze*) override;
	void generateEntrance(Maze*) override;
	void generateExit(Maze*) override;
};


#endif // !PRIMSMAZEGENERATOR_H
