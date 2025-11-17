#include "MazeGeneratorFactory.h"
#include "DFSMazeGenerator.h"
#include "PrimsMazeGenerator.h"
#include "KruskalMazeGenerator.h"
#include "MazeErrors.h"

MazeGenerator* MazeGeneratorFactory::CreateMazeGenerator(MazeGeneratorAlgorithm algorithm)
{
	switch (algorithm)
	{
	case DFS:
		return new DFSMazeGenerator;
	case PRIMS:
		return new PrimsMazeGenerator;
	case KRUSKAL:
		return new KruskalMazeGenerator;
	default:
		throw std::invalid_argument("Invalid algorithm");
	}
}
