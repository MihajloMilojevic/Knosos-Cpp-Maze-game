#include "Item.h"

Item::Item(): duration(3), isNew(true) {}

Item::Item(int duration) : duration(duration), isNew(true) {}

int Item::getDuration()
{
	return duration;
}

void Item::decreaseDuration()
{
	// If the item is new, we don't decrease the duration because it was just created - in the current tick
	if (isNew) {
		isNew = false;
		return;
	}
	--duration;
}
