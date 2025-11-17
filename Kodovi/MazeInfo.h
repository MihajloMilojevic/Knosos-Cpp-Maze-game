#ifndef MAZEINFO_H
#define MAZEINFO_H

/*
* MazeInfo.h
* This file provides a class that holds information about the maze, including
* the number of objects, entrance, exit, player position, enemy position, and
* a set of objects within the maze. It provides methods to set and get these values.
* Maybe this should be inside Maze class, but when creating an object model, this was overlooked
* and now its too much work to change it, and I don't feel like doing it right now. :)
* 
* Author: Mihajlo Milojevic
*/

#include <utility>
#include <set>

class MazeInfo
{
private:
	int numberOfObjects;
	std::pair<int, int> entrance;
	std::pair<int, int> exit;
	std::pair<int, int> player;
	std::pair<int, int> enemy;
	// dfs
	std::set<std::pair<int, int>> objects;

public:
	MazeInfo();
	MazeInfo(int);
	void setNumberOfObjects(int);
	int getNumberOfObjects() const;
	void setEntrance(int, int);
	void setExit(int, int);
	void setPlayer(int, int);
	void setEnemy(int, int);
	void addObject(int, int);
	void removeObject(int, int);
	std::pair<int, int> getEntrance() const;
	std::pair<int, int> getExit() const;
	std::pair<int, int> getPlayer() const;
	std::pair<int, int> getEnemy() const;
	std::set<std::pair<int, int>> getObjects() const;
};



#endif