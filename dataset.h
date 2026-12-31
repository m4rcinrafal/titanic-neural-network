#pragma once
#include "linkedlist.h"

#include <vector>
#include <string>

class odczytpliku {
public:
	// Lista jednokierunkowa przechowujaca odczytane dane pasazerow
	listapasazerow lista;
	bool odczyt();
};