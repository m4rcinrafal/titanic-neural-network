#include "dataset.h"

#include <iostream>
#include <fstream>

int main() {
	odczytpliku o;

	// Wywolanie metody wczytujacej dane i zapisujacej do listy
	if (o.odczyt() == false) {
		std::cout << "Nie udalo sie otworzyc pliku train.csv\n";
		return 1;
	}

	// Utworzenie pliku na dane pasazerow
	std::ofstream pasazerowietxt("pasazerowie.txt");
	if (!pasazerowietxt.is_open()) {
		std::cout << "Nie udalo sie otworzyc pliku pasazerowie.txt\n";
		return 1;
	}

	// Zapisanie do pliku danych z listy 
	o.lista.zapisz(pasazerowietxt);

	return 0;
}