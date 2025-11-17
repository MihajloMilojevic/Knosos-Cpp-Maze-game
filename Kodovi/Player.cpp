#include "Player.h"


Player::Player(Maze& maze, MazeInfo& mazeInfo) : maze(maze), info(mazeInfo) {}

bool Player::move(Directions direction)
{
	// Calculate the new position based on the current position and the direction
	int row = info.getPlayer().first;
	int col = info.getPlayer().second;
	std::pair<int, int> vec = DIRECTIONS[static_cast<int>(direction)];
	int newRow = row + vec.first;
	int newCol = col + vec.second;
	// Check if the new position is within bounds and handle the cell type accordingly
	if (!maze.isInBounds(newRow, newCol)) return false;
	switch (maze.at(newRow, newCol))
	{
	//Player is moving into an enemy
	case Maze::CellType::ENEMY:
		// Check if player has a sword
		if (inventory.hasItem(Inventory::SWORD)) {
			inventory.useItem(Inventory::SWORD);
			maze.at(row, col) = Maze::CellType::EMPTY;
			maze.at(newRow, newCol) = Maze::CellType::PLAYER;
			info.setPlayer(newRow, newCol);
			info.setEnemy(-1, -1);
			break;
		}
		// Player ran into an enemy without a sword he dead
		info.setPlayer(-1, -1);
		break;
		// Player is moving into the wall
	case Maze::CellType::WALL:
		// check if player has a hammer
		if (inventory.hasItem(Inventory::HAMMER)) {
			inventory.useItem(Inventory::HAMMER);
			maze.at(newRow, newCol) = Maze::CellType::PLAYER;
			maze.at(row, col) = Maze::CellType::EMPTY;
			info.setPlayer(newRow, newCol);
			break;
		}
		// Player ran into a wall without a hammer that's invalid move
		return false;
		// Player is moving into the entrance, which is not valid
	case Maze::CellType::ENTRANCE:
		return false;
	// Player is callecting an object
	case Maze::CellType::OBJECT:
		int choice;
		// Randomly choose a number between 0 and the total number of items and effects
		choice = rand() % (Inventory::ITEM_COUNT + Effects::EFFECTS_COUNT);
		// If the choice is less than the number of items, add the item to the inventory
		// else add the effect to the effects
		if (choice < Inventory::ITEM_COUNT) inventory.addItem(choice);
		else effects.addEffect(choice - Inventory::ITEM_COUNT);

		// update the maze stats
		maze.at(row, col) = Maze::CellType::EMPTY;
		maze.at(newRow, newCol) = Maze::CellType::PLAYER;
		info.setPlayer(newRow, newCol);

		break;
		// Player is moving into the empty cell
	default:
		maze.at(row, col) = Maze::CellType::EMPTY;
		maze.at(newRow, newCol) = Maze::CellType::PLAYER;
		info.setPlayer(newRow, newCol);
		break;
	}
	return true;
}

void Player::addEffect(int effect)
{
	effects.addEffect(effect);
}

bool Player::hasEffect(int effect) const
{
	return effects.hasEffect(effect);
}

void Player::addItem(int item)
{
	inventory.addItem(item);
}

bool Player::hasItem(int item) const
{
	return inventory.hasItem(item);
}

void Player::useItem(int item)
{
	inventory.useItem(item);
}

void Player::tick()
{
	inventory.tick();
	effects.tick();
}

Inventory& Player::getInventory()
{
	return inventory;
}

Effects& Player::getEffects()
{
	return effects;
}
