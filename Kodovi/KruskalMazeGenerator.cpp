#include "KruskalMazeGenerator.h"
#include <cmath>
#include <vector>
#include <set>
#include <algorithm>


// Disjoint Set Union (Union-Find) structure
class UnionFind {
private:
	std::vector<int> parent, rank;
public:
	UnionFind(int n) : parent(n), rank(n, 0) {
		for (int i = 0; i < n; ++i)
			parent[i] = i;
	}

	int find(int x) {
		if (parent[x] != x)
			parent[x] = find(parent[x]);
		return parent[x];
	}

	bool unite(int x, int y) {
		int xr = find(x);
		int yr = find(y);
		if (xr == yr)
			return false;
		if (rank[xr] < rank[yr])
			parent[xr] = yr;
		else if (rank[xr] > rank[yr])
			parent[yr] = xr;
		else {
			parent[yr] = xr;
			rank[xr]++;
		}
		return true;
	}
};


void KruskalMazeGenerator::generatePaths(Maze* maze)
{
	// Calculate the number of rows and columns in the graph
	int rows = ceil((maze->getNumberOfRows() - 1) / 2.0);
	int cols = ceil((maze->getNumberOfColumns() - 1) / 2.0);

	// Create the graph using edge list
	// Each node in row i and column j is represented as index (i * cols + j)
	// Each element in the array is is an index of the neighboring node

	std::set<std::pair<int, int>> edgesSet;
	
	for (int i = 0; i < rows; ++i) {
		for (int j = 0; j < cols; ++j) {
			int index = i * cols + j;
			if (j == cols - 1 && maze->getNumberOfColumns() % 2 == 0) {
				// Skip the connections in the last column if the number of columns is even
				// This is because if the maze has even number of columns, the last column will be
				// used as border wall, so in case that the tree uses any of those connections
				// the maze will not be solvable
				continue;
			}
			if (i < rows - 1) { // Down
				int second = (i + 1) * cols + j;
				edgesSet.insert({ std::min(second, index), std::max(second, index) });
			}
			if (j < cols - 1) { // Right
				int second = i * cols + (j + 1);
				edgesSet.insert({ std::min(second, index), std::max(second, index) });
			}
		}
	}

	// Create the similiar graph that will represent MST
	std::vector<std::vector<int>> mstGraph(rows * cols);

	// Using the Kruskal's algorithm to find the minimum spanning tree
	std::vector<std::pair<int, int>> edges(edgesSet.begin(), edgesSet.end());
	std::random_shuffle(edges.begin(), edges.end());

	UnionFind uf(rows * cols);

	for (const auto& edge : edges) {
		int u = edge.first;
		int v = edge.second;
		if (uf.unite(u, v)) {
			mstGraph[u].push_back(v);
			mstGraph[v].push_back(u);
		}
	}
	for (int i = 0; i < rows * cols; ++i) {
		int row = i / cols * 2 + 1;
		int col = i % cols * 2 + 1;
		if (!maze->isInBounds(row, col)) {
			std::cerr << "OUT OF BOUNDS: " << row << ", " << col << std::endl;
			continue;
		}
		maze->at(row, col) = Maze::EMPTY; // Mark the cell as a empty
		for (int j : mstGraph[i]) {
			 //Going through the neighbors of the cell
			int neighborRow = j / cols * 2 + 1;
			int neighborCol = j % cols * 2 + 1;
			int emptyRow = (row + neighborRow) / 2;
			int emptyCol = (col + neighborCol) / 2;
			maze->at(emptyRow, emptyCol) = Maze::EMPTY; // Mark the cell as a empty
		}
	}


	// add border walls
	for (int i = 0; i < maze->getNumberOfRows(); ++i) {
		maze->at(i, 0) = Maze::CellType::WALL;
		maze->at(i, maze->getNumberOfColumns() - 1) = Maze::CellType::WALL;
	}
	for (int i = 0; i < maze->getNumberOfColumns(); ++i) {
		maze->at(0, i) = Maze::CellType::WALL;
		maze->at(maze->getNumberOfRows() - 1, i) = Maze::CellType::WALL;
	}
}

MazeInfo KruskalMazeGenerator::generateMaze(Maze* maze, int numberOfObjects)
{
	mazeInfo.setNumberOfObjects(numberOfObjects);
	initializeMaze(maze);
	generatePaths(maze);
	generateEntrance(maze);
	generateExit(maze);
	generatePlayer(maze);
	generateEnemy(maze);
	generateObjects(maze);
	return mazeInfo;
}

void KruskalMazeGenerator::generateEntrance(Maze* maze)
{
	std::vector<int> possibleCols;
	for (int i = 1; i < maze->getNumberOfColumns() - 1; ++i) {
		if (maze->at(1, i) == Maze::CellType::EMPTY) {
			possibleCols.push_back(i);
		}
	}
	int randomIndex = rand() % possibleCols.size();
	maze->at(0, possibleCols[randomIndex]) = Maze::CellType::ENTRANCE;
	mazeInfo.setEntrance(0, possibleCols[randomIndex]);
}

void KruskalMazeGenerator::generateExit(Maze* maze)
{
	std::vector<int> possibleCols;
	for (int i = 1; i < maze->getNumberOfColumns() - 1; ++i) {
		if (maze->at(maze->getNumberOfRows() - 2, i) != Maze::CellType::WALL) {
			possibleCols.push_back(i);
		}
	}
	int randomIndex = rand() % possibleCols.size();
	maze->at(maze->getNumberOfRows() - 1, possibleCols[randomIndex]) = Maze::CellType::EXIT;
	mazeInfo.setExit(maze->getNumberOfRows() - 1, possibleCols[randomIndex]);
}
