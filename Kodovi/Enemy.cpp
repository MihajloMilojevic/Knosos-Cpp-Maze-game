#include "Enemy.h"

Enemy::Enemy(Maze& maze, MazeInfo& info, Player& player): maze(maze), info(info), player(player) {}



bool Enemy::move()
{
	// Get the current position of the enemy
	int row = info.getEnemy().first;
	int col = info.getEnemy().second;
	// If the enemy is not placed, return false - no move is made
	if (row == -1 && col == -1) return false;
	// Check each direction and find a valid neighbour cell to move to
	// Valid neighbour cells are those that are not walls, not the entrance, not the exit
	std::vector<std::pair<int, int>> validNeigbours;
	for (auto& dir : DIRECTIONS) {
		int newRow = row + dir.first;
		int newCol = col + dir.second;
		if (!maze.isInBounds(newRow, newCol)) continue;
		if (maze.at(newRow, newCol) == Maze::CellType::WALL) continue;
		if (maze.at(newRow, newCol) == Maze::CellType::ENTRANCE) continue;
		if (maze.at(newRow, newCol) == Maze::CellType::EXIT) continue;
		// If Player is next to the enemy, the enemy will move towards the player
		// This will be the only valid neighbour
		if (maze.at(newRow, newCol) == Maze::CellType::PLAYER) {
			validNeigbours.clear();
			validNeigbours.push_back({ newRow, newCol });
			break;
		}
		validNeigbours.push_back({ newRow, newCol });
	}
	// If there are no valid neighbours, the enemy cannot move
	if (validNeigbours.empty()) return false;
	// Randomly select one of the valid neighbours to move to
	std::pair<int, int> cell = validNeigbours[rand() % validNeigbours.size()];
	int newRow = cell.first;
	int newCol = cell.second;
	// If the new cell is the player, check if the player has a shield
	if (maze.at(newRow, newCol) == Maze::CellType::PLAYER) {
		// Check if player has a shield
		if (player.hasItem(Inventory::SHIELD)) {
			player.useItem(Inventory::SHIELD);
			return true;
		}
		// Enemy ran into a player without a shield player is dead
		info.setPlayer(-1, -1);
	}
	// Update the maze state
	maze.at(row, col) = Maze::CellType::EMPTY;
	maze.at(newRow, newCol) = Maze::CellType::ENEMY;
	info.setEnemy(newRow, newCol);
	return true;
}