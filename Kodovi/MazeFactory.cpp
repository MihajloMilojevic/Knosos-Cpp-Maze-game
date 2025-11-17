#include "MazeFactory.h"

void MazeFactory::CreateMaze(Maze& maze, MazeInfo& info, int numberOfRows, int numberOfColumns, int numberOfObjects, MazeGeneratorFactory::MazeGeneratorAlgorithm algorithm)
{
	maze.setNumberOfRows(numberOfRows);
	maze.setNumberOfColumns(numberOfColumns);
	MazeGenerator* generator = MazeGeneratorFactory::CreateMazeGenerator(algorithm);
	info = generator->generateMaze(&maze, numberOfObjects);
	delete generator;
}
