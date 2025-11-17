#include "Inventory.h"
#include <stdexcept>


const std::pair<int, std::string> Inventory::ALL[ITEM_COUNT] = { 
	{SHIELD, "Shield"}, 
	{SWORD, "Sword"}, 
	{HAMMER, "Hammer"}
};

Inventory::Inventory() {}

std::list<Item>& Inventory::operator[](int index)
{
	if (!isValidIndex(index))
		throw std::out_of_range("Index out of range");
	return items[index];
}

const std::list<Item>& Inventory::operator[](int index) const
{
	if (!isValidIndex(index))
		throw std::out_of_range("Index out of range");
	return items[index];
}

void Inventory::addItem(int item)
{
	if (!isValidIndex(item))
		throw std::out_of_range("Index out of range");

	Item newItem;
	items[item].push_back(newItem);
}

void Inventory::useItem(int item)
{
	if (!isValidIndex(item))
		throw std::out_of_range("Index out of range");
	if (items[item].empty())
		throw std::logic_error("No items to use");
	items[item].pop_front();
}

bool Inventory::hasItem(int item) const
{
	if (!isValidIndex(item))
		throw std::out_of_range("Index out of range");
	return !items[item].empty();
}

void Inventory::tick()
{
	// Loop through each item type and decrease the duration of each item
	// if the duration reaches 0, remove the item from the list
	for (int i = 0; i < ITEM_COUNT; ++i)
	{

		auto it = items[i].begin();
		while(it != items[i].end())
		{
			it->decreaseDuration();
			if (it->getDuration() == 0)
				it = items[i].erase(it);
			else
				++it;
		}
	}
}

bool Inventory::isValidIndex(int index) const
{
	return index >= 0 && index < ITEM_COUNT;
}
