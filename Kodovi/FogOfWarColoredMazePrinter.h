#ifndef FOGOFWARCOLOREDMAZEPRINTER_H
#define FOGOFWARCOLOREDMAZEPRINTER_H

/*
* FogOfWarColoredMazePrinter.h
* This header file declares the FogOfWarColoredMazePrinter class, which inherits from ColoredMazePrinter.
* It provides functionality to print mazes with a fog of war effect, revealing only a certain radius around the player.
* 
* Author: Mihajlo Milojevic
* 
*/

#include "ColoredMazePrinter.h"

class FogOfWarColoredMazePrinter : public ColoredMazePrinter {
public:
	FogOfWarColoredMazePrinter(std::ostream& out);
	const int FOG_OF_WAR_DIAMETER = 3;	// rxr square around the player
protected:
	void printCell(Maze& maze, MazeInfo& info, int row, int col) override;
};


#endif // !FOGOFWARCOLOREDMAZEPRINTER_H
