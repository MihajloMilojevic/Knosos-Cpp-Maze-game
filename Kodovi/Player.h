#ifndef PLAYER_H
#define PLAYER_H

/*
* Player.h
 * Class representing the player in the game.
 * The player can move in the maze, has an inventory and effects.
 * The player can also use items and has a set of effects that can be applied.
 * 
 * Author: Mihajlo Milojevic
 * 
 */

#include "Inventory.h"
#include "Effects.h"
#include "MazeLib.h"

class Player
{
public:
	// Enum representing the possible directions in which the player can move.
	// Each direction corresponds to an index in the DIRECTIONS array.
	enum Directions {
		RIGHT = 0,
		LEFT = 1,
		DOWN = 2,
		UP = 3
	};

	Player(Maze&, MazeInfo&);
	// The player can move in the maze in one of the four directions.
	bool move(Directions);
	// Function that adds an effect to the player.
	void addEffect(int);
	// Function that checks if the player has a specific effect.
	bool hasEffect(int) const;
	// Function that adds an item to the player's inventory.
	void addItem(int);
	// Function that checks if the player has a specific item in their inventory.
	bool hasItem(int) const;
	// Function that uses an item from the player's inventory.
	// If the item exists, it will be used and removed from the inventory.
	void useItem(int);
	// Function that represents the passage of time in the game.
	// This function will update the state of the player's inventory and effects, decreasing the duration of effects and items.
	void tick();

	// Returns the playes's inventory and effects.
	Inventory& getInventory();
	Effects& getEffects();

protected:
	Maze& maze;
	MazeInfo& info;
	Inventory inventory;
	Effects effects;

	// The array that maps the directions to their respective row and column changes.
	const std::pair<int, int> DIRECTIONS[4]{
		{0, 1}, // RIGHT 
		{0, -1}, // LEFT
		{1, 0}, // DOWN
		{-1, 0}, // UP
		// HAS TO BE IN THIS ORDER BECAUSE OF THE ENUM
	};
};


#endif // !PLAYER_H
