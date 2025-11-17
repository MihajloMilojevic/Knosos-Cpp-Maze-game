#ifndef ENEMY_H
#define ENEMY_H

/*
* Enemy.h
* Class that represents an enemy in the game, currently this is a minotaur.
* 
* Author: Mihajlo Milojevic
*/

#include "Inventory.h"
#include "Effects.h"
#include "MazeLib.h"
#include "Player.h"

class Enemy
{
public:

	Enemy(Maze&, MazeInfo&, Player&);
	/*
	* The only relevant method for the enemy is the move method since that is the only acction it can take.
	*/
	bool move();

protected:
	// Enemy needs access to the maze, maze info and player to be able to move.
	Maze& maze;
	MazeInfo& info;
	Player& player;

	// Vector of pairs representing the directions in which the enemy can move. 
	// Each par represents a change in row and column associated with a direction.	
	std::vector<std::pair<int, int>> DIRECTIONS = { {0, 1}, {0, -1}, {1, 0}, {-1, 0} };
};

#endif // !ENEMY_H
