#include "MazeInfo.h"

MazeInfo::MazeInfo() : numberOfObjects(0) {}
MazeInfo::MazeInfo(int numOfObjects) : numberOfObjects(numOfObjects) {}
void MazeInfo::setNumberOfObjects(int newNumberOfObjects)
{
	numberOfObjects = newNumberOfObjects;
	objects.clear();
}

int MazeInfo::getNumberOfObjects() const
{
    return numberOfObjects;
}

void MazeInfo::setEntrance(int row, int col)
{
	entrance = std::make_pair(row, col);
}

void MazeInfo::setExit(int row, int col)
{
	exit = std::make_pair(row, col);
}

void MazeInfo::setPlayer(int row, int col)
{
	player = std::make_pair(row, col);
}

void MazeInfo::setEnemy(int row, int col)
{
	enemy = std::make_pair(row, col);
}

void MazeInfo::addObject(int row, int col)
{
	objects.insert(std::make_pair(row, col));
}

void MazeInfo::removeObject(int row, int col)
{
	objects.erase(std::make_pair(row, col));
}

std::pair<int, int> MazeInfo::getEntrance() const
{
    return entrance;
}

std::pair<int, int> MazeInfo::getExit() const
{
    return exit;
}

std::pair<int, int> MazeInfo::getPlayer() const
{
    return player;
}

std::pair<int, int> MazeInfo::getEnemy() const
{
    return enemy;
}

std::set<std::pair<int, int>> MazeInfo::getObjects() const
{
    return objects;
}
