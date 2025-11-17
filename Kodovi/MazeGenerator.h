#ifndef MAZEGENERATOR_H
#define MAZEGENERATOR_H

/*
* MezeGenerator.h
* Abstract class for generating mazes. This class implements the basic structure for maze generation,
* including maze initialization, entrance and exit generation, and player and enemy placement.
* Every derived class must implement the `generatePaths` method to define the specific maze generation algorithm.
* Derived classes can also override other methods to customize the maze generation process.
* 
* Author: Mihajlo Milojevic
* 
*/

#include <utility>
#include "Maze.h"
#include "MazeInfo.h"
class MazeGenerator
{
public:
	MazeGenerator();
	/*
	* Public method to generate a maze with specific number of objects placed in it.
	*/
	virtual MazeInfo generateMaze(Maze*, int);
	static const std::pair<int, int> directions[4];
protected:
	// Step that initializes the maze and sets up the basic structure.
	// Default implementation initializes the maze with all walls.
	virtual void initializeMaze(Maze*);
	// Step that generates the entrance of the maze.
	// Default implementation places the entrance at the random column of the first row.
	virtual void generateEntrance(Maze*);
	// Step that generates the exit of the maze.
	// Default implementation places the exit at the random column of the last row.
	virtual void generateExit(Maze*);
	// Step that generates the paths of the maze.
	// No default implementation is provided, as this is the core of the maze generation algorithm 
	// and every derived class must implement it.
	virtual void generatePaths(Maze*) = 0;
	// Step that places the player in the maze.
	// Default implementation places the player at the entrance of the maze (same column, row below the entrance).
	virtual void generatePlayer(Maze*);
	// Step that places enemies in the maze.
	// Default implementation places enemies at random empty cell in the bottom 2/3 of the maze.
	// To avoid placing enemy near the player
	virtual void generateEnemy(Maze*);
	// Step that generates objects in the maze.
	// Default implementation places a random number of objects in random empty cells.
	virtual void generateObjects(Maze*);

	MazeInfo mazeInfo;
};

#endif // !MAZEGENERATOR_H

