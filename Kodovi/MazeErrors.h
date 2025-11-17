#ifndef MAZE_ERRORS_H
#define MAZE_ERRORS_H

/*
* MazeErrors.h
* This file provides a custom exception that can be throwns when using a mazelib
* 
* Author: Mihajlo Milojevic
*/

#include <stdexcept>

// Exception thrown when a function is called that is not implemented
class not_implemented : public std::logic_error
{
public:
    not_implemented();
};

#endif // !MAZE_ERRORS_H
