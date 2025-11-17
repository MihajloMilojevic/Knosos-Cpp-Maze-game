#include "Args.h"
#include <stdexcept>
#include <string>
#include <iostream>

int Args::getRows() const {
	return rows;
}

int Args::getCols() const {
    return cols;
}

int Args::getNumberOfObjects() const {
	return numberOfObjects;
}

bool Args::isTestMode() const {
	return isTesting;
}

const int MIN_ROWS = 15;
const int MIN_COLS = 15;
const int MIN_OBJECTS = 3;

Args* Args::parse(int argc, char* argv[]) { 
	/*for (int i = 0; i < argc; ++i) {
		std::cout << "Argument " << i << ": " << argv[i] << std::endl;
	}*/
    if (argc == 4) { // Expecting 3 numbers: rows, cols, numberOfObjects  
		int rows, cols, numberOfObjects;
		try {
			rows = std::stoi(argv[1]);
			cols = std::stoi(argv[2]);
			numberOfObjects = std::stoi(argv[3]);
		}
		catch (const std::invalid_argument& e) {
			throw std::invalid_argument("Invalid argument: " + std::string(e.what()));
		}
		catch (const std::out_of_range& e) {
			throw std::out_of_range("Argument out of range: " + std::string(e.what()));
		}
		if (rows < MIN_ROWS) throw std::invalid_argument("Rows must be at least " + std::to_string(MIN_ROWS) + ".");
		if (cols < MIN_COLS) throw std::invalid_argument("Columns must be at least " + std::to_string(MIN_COLS) + ".");
		if (numberOfObjects < MIN_OBJECTS) throw std::invalid_argument("Number of objects must be at least " + std::to_string(MIN_OBJECTS) + ".");
        return new Args(rows, cols, numberOfObjects);  
    } else if (argc == 2 && std::string(argv[1]) == "--test") { // Test flag   
        return new Args(0, 0, 0, true);  
    } else {  
        throw std::invalid_argument("Invalid arguments. Usage: <rows> <cols> <numberOfObjects> or --test");  
    }  
}
