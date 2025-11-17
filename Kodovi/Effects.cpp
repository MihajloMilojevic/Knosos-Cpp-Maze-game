#include "Effects.h"

const std::pair<int, std::string> Effects::ALL[EFFECTS_COUNT] = { {FogOfWar, "Fog of War"} };

Effects::Effects()
{
	for (int i = 0; i < EFFECTS_COUNT; i++)
		effects[i] = 0;
}

int& Effects::operator[](int index)
{
	if (index < 0 || index >= EFFECTS_COUNT)
		throw "Index out of bounds";
	return effects[index];
}

const int& Effects::operator[](int index) const
{
	if (index < 0 || index >= EFFECTS_COUNT)
		throw "Index out of bounds";
	return effects[index];
}

bool Effects::hasEffect(int effect) const
{
	if (effect < 0 || effect >= EFFECTS_COUNT)
		throw "Index out of bounds";
	return effects[effect] > 0;
}

void Effects::addEffect(int effect)
{
	addEffect(effect, 3);
}

void Effects::addEffect(int effect, int duration)
{
	if (effect < 0 || effect >= EFFECTS_COUNT)
		throw "Index out of bounds";
	if (effects[effect] == 0)
		effects[effect] = duration + 1;	// +1 because in the current tick the duration will be decremented
	else
		effects[effect] += duration;
}


void Effects::removeEffect(int effect)
{
	if (effect < 0 || effect >= EFFECTS_COUNT)
		throw "Index out of bounds";
	--effects[effect];
	if (effects[effect] < 0)
		effects[effect] = 0;
}

void Effects::tick()
{
	for (int i = 0; i < EFFECTS_COUNT; ++i)
		if (effects[i] > 0) 
			--effects[i];
}
