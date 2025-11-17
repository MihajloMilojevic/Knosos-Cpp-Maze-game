#include <iostream>
#include <sstream>
#include <chrono>
#include <fstream>
#include "mazelib.h"
#include "gamelib.h"
#include "Args.h"
#include "testing.h"

// Function that generates a maze and returns the time taken to generate it.
std::chrono::microseconds generateMaze(Maze& maze, MazeInfo& info, int rows, int cols, int numberOfObjects);
// Function that runs the game, creating the maze, running the game loop, and printing the results.
void playGame(Args* args);
// Function that prints the game results to the output stream.
void printGameResults(std::ostream& out, Game::Result result);
// Output file name for saving the game result.
const std::string OUTPUT_FILE = "game_result.txt";
// Function that saves the game result to a file, including the maze and the game result.
void saveGameResult(Maze& maze, MazeInfo& info, Game::Result result);

// Function that prints the game rools
void printGameRules();

// !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
// MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN
// !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

int main(int argc, char* argv[]) {

	// Parse the command line arguments
	Args* args = nullptr;
	try {
		args = Args::parse(argc, argv);
	}
	catch (std::exception err) {
		std::cerr << "An error occured while parsing arguments" << std::endl;
		std::cerr << "Usage: <rows> <cols> <numberOfObjects> or --test" << std::endl;
		return 1; // Invalid arguments
	}
	if (!args) {
		return 1; // Invalid arguments
	}

	if (args->isTestMode()) {
		runTests();
	}
	else {
		playGame(args);
	}

	delete args;
	std::cout << "Thanks for playing!" << std::endl;
	return 0;
}


// !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
// MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN
// !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!


void playGame(Args* args) {
	bool newGame = true;
	do {
		Maze maze;
		MazeInfo info;

		printGameRules();

		// Generate the maze and measure the time taken
		auto duration = generateMaze(maze, info, args->getRows(), args->getCols(), args->getNumberOfObjects());

		std::cout << "Maze " << maze.getNumberOfRows() << "x" << maze.getNumberOfColumns() << " with " 
			<< info.getNumberOfObjects()<< " generated in " << duration.count() << " microseconds" << std::endl;
		std::string wait;
		std::cout << "Press enter to continue...";
		std::getline(std::cin, wait);

		Game game(maze, info, std::cout, std::cin);

		// Gameloop
		game.play();

		// Message to the user after the game ends
		printGameResults(std::cout, game.getResults());
		
		// Save the game result to a file
		saveGameResult(maze, info, game.getResults());

		// Ask the user if they want to play again
		std::cout << "Play again? (y/n): ";
		std::string response;
		do {
			std::cin >> response;
		} while (response.empty());
		newGame = tolower(response[0]) == 'y';

	} while (newGame);
}

std::chrono::microseconds generateMaze(Maze& maze, MazeInfo& info, int rows, int cols, int numberOfObjects) {
	std::chrono::microseconds duration(0);
	MazeGeneratorFactory::MazeGeneratorAlgorithm algorithms[] = {
		MazeGeneratorFactory::KRUSKAL,
		MazeGeneratorFactory::PRIMS,
		MazeGeneratorFactory::DFS,
	};
	int algorithmIndex = 0;
	int failedAttempts = 0;
	while (true) {
		auto start = std::chrono::high_resolution_clock::now();
		MazeFactory::CreateMaze(maze, info, rows, cols, numberOfObjects, algorithms[algorithmIndex]);
		auto stop = std::chrono::high_resolution_clock::now();
		auto duration = std::chrono::duration_cast<std::chrono::microseconds>(stop - start);
		if (MazeSolver::isSolvable(maze, info)) return duration;
		//Loop throught 0, 1, 2 and every 3rd time change the algorithm
		failedAttempts = (failedAttempts + 1) % 3; 
		if (!failedAttempts) {
			algorithmIndex = (algorithmIndex + 1) % (sizeof(algorithms) / sizeof(algorithms[0]));
		}
	}
	
}

void printGameResults(std::ostream& out, Game::Result result) {
	switch (result) {
		case Game::PLAYER_WON:
			out << "You won!" << std::endl;
			break;
		case Game::PLAYER_EATEN:
			out << "You were eaten!" << std::endl;
			break;
		case Game::QUIT:
			out << "You quit!" << std::endl;
			break;
		default:
			out << "Unknown result!" << std::endl;
			break;
	}
}

void saveGameResult(Maze& maze, MazeInfo& info, Game::Result result) {
	std::ofstream outputFile(OUTPUT_FILE);
	BaseMazePrinter* printer = new MonochromaticMazePrinter(outputFile);
	printer->printMaze(maze, info);
	printGameResults(outputFile, result);
	outputFile.close();
}

void printGameRules() {
	std::cout << "Welcome to the Maze Game!" << std::endl;
	std::cout << "You will be placed in a randomly generated maze." << std::endl;
	std::cout << "Your goal is to find the exit while avoiding the minotaur." << std::endl;
	std::cout << "Use the A S D W to move around or Q to quit." << std::endl;
	std::cout << "You are represented as R in the maze, The minotaur as M. Exit is I." << std::endl;
	std::cout << "You can also collect objects represented by P." << std::endl;
	std::cout << "If you collect any of the P objects you will get one of the following:" << std::endl;
	std::cout << "\t SHEILD - while having a sheild in your inventory minotaur cannot eat you" << std::endl;
	std::cout << "\t SWORD - while having a sword in your inventory you can kill the minotaur" << std::endl;
	std::cout << "\t HAMMER - while having a hammer in your inventory you can destroy walls" << std::endl;
	std::cout << "\t FOG OF WAR - an effects that shrinks your view to the maze" << std::endl;
	std::cout << "Every item or effect has a duration of 3 moves. Once you use an object it's destroied and cannot be used again." << std::endl;
	std::cout << "If you don't use them by the end of their duration they will dissapear" << std::endl;
	std::cout << "Good luck!" << std::endl;
}