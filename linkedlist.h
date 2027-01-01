#pragma once

#include <string>
#include <memory>
#include <ostream>

struct pasazer {
	int passengerid = 0;
	int survived = 0;
	int pclass = 0;
	std::string name;
	std::string sex;
	double age = 0.0; // Wartosc 0.0 oznacza brak danych w pliku csv
	int sibsp = 0;
	int parch = 0;
	std::string ticket;
	double fare = 0.0;
	std::string cabin;
	char embarked = '?'; // Podobnie jak wczesniej wartosc '?' oznacza brak danych w pliku
};

class listapasazerow {
public:
	// Konstruktory i operatory przypisania
	listapasazerow() = default;
	listapasazerow(const listapasazerow& zrodlo);
	listapasazerow(listapasazerow&& zrodlo) = default;
	listapasazerow& operator= (const listapasazerow& zrodlo);
	listapasazerow& operator= (listapasazerow&& zrodlo) = default;

	void dodaj(const pasazer& p);
	void zapisz(std::ostream& os) const;
	const pasazer* wyszukaj(int id) const;

private:
	struct wezel {
		// Dane odpowiadaja pojedynczemu pasazerowi
		pasazer dane;
		// Wskaznik na nastepny wezel
		std::unique_ptr<wezel> nastepny;
	};

	// Wskaznik na pierwszy element listy
	std::unique_ptr<wezel> glowa;
};