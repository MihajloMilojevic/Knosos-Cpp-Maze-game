#ifndef INVENTORY_H
#define INVENTORY_H

/*
* 
* Inventory.h
* Class that manages the player's inventory in the game.
* 
* Author: Mihajlo Milojevic
* 
*/

#include <string>
#include <list>
#include "Item.h"

class Inventory
{
public:
	// List of item types in the inventory.
	static const int SHIELD = 0;
	static const int SWORD = 1;
	static const int HAMMER = 2;

	// Total number of item types in the inventory.
	static const int ITEM_COUNT = 3;
	// List of all items in the inventory, represented as pairs of item type and item name.
	static const std::pair<int, std::string> ALL[ITEM_COUNT];
	Inventory();
	// Operator to return the list of items in the inventory for a specific item type.
	std::list<Item>& operator[](int);
	const std::list<Item>& operator[](int) const;
	// Function to add an item of specified type to the inventory.
	void addItem(int);
	// Function to use an item of specified type from the inventory. 
	// This function will remove the item from the inventory if it exists.
	void useItem(int);
	// Function to check if the inventory contains an item of specified type.
	// Returns true if the item exists in the inventory, false otherwise.
	// This function doesn't change the state of the inventory.
	bool hasItem(int) const;
	// Function representing the passage of time in the game.
	// It will update the state of the items in the inventory, such as reducing the durability of items.
	// And it will remove items that have no durability left.
	void tick();

private:
	// List of items in the inventory, indexed by item type.
	std::list<Item> items[ITEM_COUNT];
	
	// Check if the given index is valid item type for the inventory.
	bool isValidIndex(int) const;
};


#endif // !INVENTORY_H
