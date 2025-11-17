#ifndef MONOCHROMATICMAZEPRINTER_H
#define MONOCHROMATICMAZEPRINTER_H

/*
* MonochromaticMazePrinter.h
* This header file declares the MonochromaticMazePrinter class, which inherits from BaseMazePrinter.
* It provides functionality to print mazes in a monochromatic style, where all cells are printed in a single color.
* 
* Author: Mihajlo Milojevic
*/

#include "BaseMazePrinter.h"

class MonochromaticMazePrinter : public BaseMazePrinter {
public:
    MonochromaticMazePrinter(std::ostream& out);
protected:
    void printCell(Maze& maze, MazeInfo& info, int row, int col) override;
};

#endif // !MONOCHROMATICMAZEPRINTER_H