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

	int szukaneId;
	std::cout << "Wyszukaj pasazera o id: ";
	std::cin >> szukaneId;

	// Wywoluje metode wyszukaj; szuka pasazera o wybranym id
	const pasazer* wynik = o.lista.wyszukaj(szukaneId);

	// Wyswietla ze nie znaleziono pasazera, lub jego imie i wiek
	if (wynik == nullptr) std::cout << "Nie ma pasazera o wskazanym id\n";
	else std::cout << "Imie i nazwisko: " << wynik->name << "\nWiek: " << wynik->age << "\n";

	return 0;
}