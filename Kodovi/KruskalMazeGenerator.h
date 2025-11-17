#ifndef KRUSKALMAZEGENERATOR_H
#define KRUSKALMAZEGENERATOR_H

#include "MazeGenerator.h"
#include "Maze.h"

class KruskalMazeGenerator :
    public MazeGenerator
{
public:
	MazeInfo generateMaze(Maze*, int) override;
protected:
	// Override the generatePaths method from MazeGenerator base class
	void generatePaths(Maze*) override;
	void generateEntrance(Maze*) override;
	void generateExit(Maze*) override;
};


#endif // !KRUSKALMAZEGENERATOR_H
