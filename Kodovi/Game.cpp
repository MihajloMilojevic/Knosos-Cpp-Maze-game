#include "Game.h"

Game::Game(Maze& maze, MazeInfo& mazeInfo, std::ostream& out, std::istream& in)
	: maze(maze), mazeInfo(mazeInfo), out(out), in(in), 
	player(maze, mazeInfo), enemy(maze, mazeInfo, player),
	mazePrinter(new ColoredMazePrinter(out)), fogOfWarPrinter(new FogOfWarColoredMazePrinter(out))
{}

Game::~Game()
{
	delete mazePrinter;
	delete fogOfWarPrinter;
}

void Game::play()
{
	// Game loop
	while (!isGameOver()) {
		// Clear the screen and print the current state of the maze
		clearScreen();
		print();
		bool quit = false;
		bool isValidMove = true;
		// Loop until a valid move is made or the player decides to quit
		do {
			// Get the player's move input and check if it is quit command
			std::pair<bool, Player::Directions> move = getPlayerMove();
			if (move.first) {
				quit = true;
				break;
			}
			// Attempt to move the player in the specified direction
			isValidMove = player.move(move.second);
		} while (!isValidMove);
		// If the player has quit or the game is over, break the loop
		if (quit) break;
		if (isGameOver()) break;
		// Move the enemy after the player has moved
		enemy.move();
		// Tick the player to update any effects and inventory items
		player.tick();
	}
	clearScreen();
}

Game::Result Game::getResults() const
{
	// Check if the player has reached the exit
	if (mazeInfo.getPlayer() == mazeInfo.getExit()) return PLAYER_WON;
	// Check if the enemy has been defeated (by sword)
	if (mazeInfo.getEnemy() == std::make_pair(-1, -1)) return PLAYER_WON;
	// Check if the player has been eaten by the enemy - they will be in the same cell (by info, not maze)
	if (mazeInfo.getPlayer() == mazeInfo.getEnemy()) return PLAYER_EATEN;
	// Check if the player has been eaten by the enemy - player will be removed
	if (mazeInfo.getPlayer() == std::make_pair(-1, -1)) return PLAYER_EATEN;
	// If none of the above conditions are met, the player has quit the game
	return QUIT;
}

bool Game::isGameOver() const
{
	// Check if the player or enemy is not in the maze (removed)
	if (mazeInfo.getPlayer() == std::make_pair(-1, -1)) return true;
	if (mazeInfo.getEnemy() == std::make_pair(-1, -1)) return true;
	// Check if the player was eaten by enemy
	if (mazeInfo.getPlayer() == mazeInfo.getEnemy()) return true;
	// Check if the player has reached the exit
	if (mazeInfo.getPlayer() == mazeInfo.getExit()) return true;
	// Othervise the game is not over
	return false;
}

void Game::print()
{
	// // Get the appropriate printer
	BaseMazePrinter* currentPrinter = mazePrinter;
	if (player.hasEffect(Effects::FogOfWar)) currentPrinter = fogOfWarPrinter;
	// Print maze
	currentPrinter->printMaze(maze, mazeInfo);
	// Print Effects
	if (player.hasEffect(Effects::FogOfWar)) {
		out << "Fog of War is active for " << player.getEffects()[Effects::FogOfWar] << " moves" << std::endl;
	}
	// Print the inventory
	Inventory playerInventory = player.getInventory();
	for (auto& item : Inventory::ALL) {
		if (player.hasItem(item.first)) {
			out << item.second << ": \t";
			for (auto& it : playerInventory[item.first]) {
				out << it.getDuration() << " ";
			}
			out << std::endl;
		}
	}
}

void Game::clearScreen()
{
	#ifdef _WIN32
		system("cls");
	#else
		system("clear");
	#endif
}

std::pair<bool, Player::Directions> Game::getPlayerMove()
{
	do {
		out << "Enter move (WASD) or Q to exit: ";
		std::string input;
		in >> input;
		if (input.empty()) continue;
		if (input == "MMCCSWORD") {
			player.addItem(Inventory::SWORD);
			continue;
		}
		if (input == "MMCCSHIELD") {
			player.addItem(Inventory::SHIELD);
			continue;
		}
		if (input == "MMCCHAMMER") {
			player.addItem(Inventory::HAMMER);
			continue;
		}
		if (input == "MMCCFOG") {
			player.addEffect(Effects::FogOfWar);
			continue;
		}
		if (input == "MMCCMILK") {
			player.getEffects()[Effects::FogOfWar] = 0;
			continue;
		}
		switch (toupper(input[0]))
		{
		case 'W':
			return std::make_pair(false, Player::UP);
		case 'A':
			return std::make_pair(false, Player::LEFT);
		case 'S':
			return std::make_pair(false, Player::DOWN);
		case 'D':
			return std::make_pair(false, Player::RIGHT);
		case 'Q':
			return std::make_pair(true, Player::RIGHT);
		}
		out << "Invalid move" << std::endl;
	} while (true);
}
