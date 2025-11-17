#include "testing.h"
#include <iostream>
#include <sstream>
#include <chrono>
#include <iomanip>
#include <fstream>
#include "mazelib.h"
#include "gamelib.h"
#include "Args.h"



// Generates a maze and returns the time taken to generate it.
std::chrono::milliseconds generateMaze(Maze& maze, MazeInfo& info, int rows, int cols, int numberOfObjects, MazeGeneratorFactory::MazeGeneratorAlgorithm algorithm) {
	auto start = std::chrono::high_resolution_clock::now();
	MazeFactory::CreateMaze(maze, info, rows, cols, numberOfObjects, algorithm);
	auto stop = std::chrono::high_resolution_clock::now();
	auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(stop - start);
	return duration;
}

// Calculates the average execution time for generating a maze with given parameters over a number of runs.
static std::chrono::milliseconds averageExecutionTime(
	int rows, int cols, int numObjects, MazeGeneratorFactory::MazeGeneratorAlgorithm algrotihm, int runs = 100
) {
	std::chrono::milliseconds total(0);
	Maze maze;
	MazeInfo info;
	for (int i = 0; i < runs; ++i) {
		total += generateMaze(maze, info, rows, cols, numObjects, algrotihm);
	}
	return total / runs;
}


// Benchmark with fixed object count, variable dimensions
static void benchmarkVariableDimensions(int numObjects, MazeGeneratorFactory::MazeGeneratorAlgorithm algorithm) {
	std::cout << "Fixed numObjects = " << numObjects << "\n";
	std::cout << std::left << std::setw(10) << "Rows"
		<< std::setw(10) << "Cols"
		<< std::setw(15) << "Avg Time (ms)" << "\n";

	for (int size = 15; size <= 100; size += 5) {
		auto avg = averageExecutionTime(size, size, numObjects, algorithm);
		std::cout << std::setw(10) << size
			<< std::setw(10) << size
			<< std::setw(15) << avg.count() << "\n";
	}
	std::cout << "\n";
}

// Benchmark with fixed dimensions, variable object count
static void benchmarkVariableObjects(int rows, int cols, MazeGeneratorFactory::MazeGeneratorAlgorithm algorithm) {
	std::cout << "Fixed dimensions = " << rows << "x" << cols << "\n";
	std::cout << std::left << std::setw(15) << "NumObjects"
		<< std::setw(15) << "Avg Time (ms)" << "\n";

	for (int obj = 0; obj <= 30; obj += 2) {
		auto avg = averageExecutionTime(rows, cols, obj, algorithm);
		std::cout << std::setw(15) << obj
			<< std::setw(15) << avg.count() << "\n";
	}
	std::cout << "\n";
}

static void benchmarkTests()
{
	// Test DFS algorithm
	std::cout << "Benchmarking Maze Generation using DFS Maze Generator" << std::endl;
	benchmarkVariableDimensions(10, MazeGeneratorFactory::MazeGeneratorAlgorithm::DFS);
	benchmarkVariableObjects(50, 50, MazeGeneratorFactory::MazeGeneratorAlgorithm::DFS);

	std::cout << "\n\n\n----------------------------------------\n\n\n";
	
	// Test PRIMS algorithm

	std::cout << "Benchmarking Maze Generation using PRIMS Maze Generator" << std::endl;
	benchmarkVariableDimensions(10, MazeGeneratorFactory::MazeGeneratorAlgorithm::PRIMS);
	benchmarkVariableObjects(50, 50, MazeGeneratorFactory::MazeGeneratorAlgorithm::PRIMS);

	std::cout << "\n\n\n----------------------------------------\n\n\n";

	// Test KRUSKALs algorithm

	std::cout << "Benchmarking Maze Generation using KRUSKAL Maze Generator" << std::endl;
	benchmarkVariableDimensions(10, MazeGeneratorFactory::MazeGeneratorAlgorithm::KRUSKAL);
	benchmarkVariableObjects(50, 50, MazeGeneratorFactory::MazeGeneratorAlgorithm::KRUSKAL);
}

static std::pair<int, int> countSolavble(int rows, int cols, MazeGeneratorFactory::MazeGeneratorAlgorithm algorith, int runs) {
	int solvable = 0;
	int unsolvable = 0;

	for (int i = 0; i < runs; ++i) {

		Maze maze;
		MazeInfo info;

		generateMaze(maze, info, rows, cols, 0, algorith);

		auto path = MazeSolver::solveMaze(maze, info);
		bool check = MazeSolver::isSolvable(maze, info);
		if (check != (path.size() > 0)) {
			std::cerr << "Error: Solvability check mismatch!" << std::endl;
			exit(69);
		}

		if (path.empty()) unsolvable++;
		else solvable++;
	}

	return { solvable, unsolvable };
}

static void testSolvability() {
	std::vector<std::pair<int, int>> testCases = {
		{ 15, 15 },	//  Odd x Odd
		{ 20, 20 },	// Even x Even
		{ 25, 30 }, //  Odd x Even
		{ 30, 35 }, // Even x Odd
	};
	int runs = 1000;

	std::cout << "Testing solvability of mazes generated using DFS Algoritm" << std::endl;
	for (const std::pair<int, int>& testCase : testCases) {
		auto result = countSolavble(testCase.first, testCase.second, MazeGeneratorFactory::MazeGeneratorAlgorithm::DFS, runs);
		int solvable = result.first;
		int unsolvable = result.second;
		std::cout << "Rows: " << testCase.first << ", Cols: " << testCase.second
			<< " | Solvable: " << solvable << ", Unsolvable: " << unsolvable
			<< " | Ratio: " << static_cast<double>(solvable) / runs * 100.0 << "%" << std::endl;
	}

	std::cout << "\n\n\n----------------------------------------\n\n\n";

	std::cout << "Testing solvability of mazes generated using PRIMS Algoritm" << std::endl;
	for (const std::pair<int, int>& testCase : testCases) {
		auto result = countSolavble(testCase.first, testCase.second, MazeGeneratorFactory::MazeGeneratorAlgorithm::PRIMS, runs);
		int solvable = result.first;
		int unsolvable = result.second;
		std::cout << "Rows: " << testCase.first << ", Cols: " << testCase.second
			<< " | Solvable: " << solvable << ", Unsolvable: " << unsolvable
			<< " | Ratio: " << static_cast<double>(solvable) / runs * 100.0 << "%" << std::endl;
	}

	std::cout << "\n\n\n----------------------------------------\n\n\n";

	std::cout << "Testing solvability of mazes generated using KRUSKAL Algoritm" << std::endl;
	for (const std::pair<int, int>& testCase : testCases) {
		auto result = countSolavble(testCase.first, testCase.second, MazeGeneratorFactory::MazeGeneratorAlgorithm::KRUSKAL, runs);
		int solvable = result.first;
		int unsolvable = result.second;
		std::cout << "Rows: " << testCase.first << ", Cols: " << testCase.second
			<< " | Solvable: " << solvable << ", Unsolvable: " << unsolvable
			<< " | Ratio: " << static_cast<double>(solvable) / runs * 100.0 << "%" << std::endl;
	}
}

void runTests()
{
	std::cout << "Running benchmark tests..." << std::endl;
	std::cout << "\n\n=========================================\n\n";
	benchmarkTests();
	std::cout << "\n\n=========================================\n\n";
	std::cout << "Testing solvability of mazes with different dimensions..." << std::endl;
	testSolvability();
	std::cout << "\n\n=========================================\n\n";
	std::cout << "All tests completed." << std::endl;
}