#ifndef ARGS_H
#define ARGS_H

/*
* Args.h
* This header file declares the Args class, which is responsible for parsing command-line arguments.
* 
* Author: Mihajlo Milojevic
*/

class Args
{
private:
	int rows;
	int cols;
	int numberOfObjects;
	bool isTesting;
	Args(int r, int c, int n, bool test = false)
		: rows(r), cols(c), numberOfObjects(n), isTesting(test) {
	}
public:	
	// Getters
	int getRows() const;
	int getCols() const;
	int getNumberOfObjects() const;
	bool isTestMode() const;
	// Static method to parse command-line arguments and return an Args object.
	static Args* parse(int argc, char* argv[]);
};

#endif // !ARGS_H
