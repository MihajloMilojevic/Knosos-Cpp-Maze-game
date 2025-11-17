#ifndef EFFECTS_H
#define EFFECTS_H

/*
* Effects.h
* Class to represent effect that can be applied to a player.
* 
* Author: Mihajlo Milojevic
*/

#include <string>
#include <utility>

class Effects
{
public:
	/*
	* Each effect is represented by an integer so it can be easily used as index.
	*/
	static const int FogOfWar = 0;

	static const int EFFECTS_COUNT = 1; // Total number of effects
	// Array of pairs where each pair contains the effect ID and its name
	// Used for displaying effects in the UI and easier management
	static const std::pair<int, std::string> ALL[EFFECTS_COUNT];
	Effects();
	/*
	* Operator overloads for accessing effects by index
	*/
	int& operator[](int);
	const int& operator[](int) const;
	/*
	* Function that checks if player has a specific effect.
	*/
	bool hasEffect(int ) const;
	/*
	* Function to add an effect to the player. If the effect is already present, it increases its duration by 3 turns by default.
	*/
	void addEffect(int);
	/*
	* Function to add an effect with a specific duration.
	*/
	void addEffect(int, int);
	/*
	* Clears the effect from the player. If the effect is not present, it does nothing.
	*/
	void removeEffect(int);
	/*
	* Tick function that decreases the duration of all effects by 1. Represents a turn passing in the game.
	*/
	void tick();

private:
	/*
	* An array of integers representing the effects applied to the player. Each value is a duration of the effect in turns.
	*/
	int effects[EFFECTS_COUNT];
};

#endif // !EFFECTS_H
