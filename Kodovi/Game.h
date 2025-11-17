#ifndef GAME_H
#define GAME_H

/*
* Game.h
* This header file defines the Game class, which manages the game loop, player and enemy interactions,
* and the overall game state.
* 
* 
* Author: Mihajlo Milojevic
* 
*/

#include "mazelib.h"
#include "Player.h"
#include "Enemy.h"

class Game
{
public:
	/*
	* Result enum represents the possible outcomes of the game, so that appropriate actions can be taken (user messages).
	*/
	enum Result {
		PLAYER_WON,
		PLAYER_EATEN,
		QUIT
	};

	Game(Maze&, MazeInfo&, std::ostream&, std::istream&);
	~Game();
	/*
	* Game loop. Once the game starts, it will continue until the player wins, is eaten by the enemy, or quits.
	* It will all necessary information to the user, and will handle player and enemy movements.
	*/
	void play();

	Result getResults() const;

private:
	// Game contains references to the maze, maze info, player and enemy objects,
	Maze& maze;
	MazeInfo& mazeInfo;
	Player player;
	Enemy enemy;

	// Output and input streams for user interaction.
	std::ostream& out;
	std::istream& in;

	// Printer objects for displaying the maze and player information.
	BaseMazePrinter* mazePrinter;
	BaseMazePrinter* fogOfWarPrinter; // When the player has the Fog of War effect, this printer is used to display the maze.

	/*
	* Checks the state if the game for predetermined conditions that signal the end of the game.
	* Is used by the game loop as the exit condition.
	*/
	bool isGameOver() const;
	/*
	* Prints the current state of the game to the user inculuding the maze, player inventory, and effects.
	*/
	void print();
	void clearScreen();
	/*
	* Function that handles the user input and transforms it into a player move if valid.
	* @return A pair where the first element is a boolean indicating if the player wants to quit,
	* and the second element is the direction of the move, represented by the Player::Directions enum.
	*/
	std::pair<bool, Player::Directions> getPlayerMove();
};

#endif // !GAME_H
