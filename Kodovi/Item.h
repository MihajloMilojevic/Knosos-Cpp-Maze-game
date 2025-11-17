#ifndef ITEM_H
#define ITEM_H

/*
* Item.h
* Class representing a single item in the players inventory.
* Each item has a duration, which is the number of turns it can be used.
* 
* Author: Mihajlo Milojevic
* 
*/

class Item
{
public:
	Item();
	Item(int);
	int getDuration();
	void decreaseDuration();
protected:
	int duration;
	// Indicates whether the item is new (just picked up)
	// If the item is new, it will not decrease its duration on the first use.
	bool isNew;
};

#endif // !ITEM_H
