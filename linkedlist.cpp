#include "linkedlist.h"

#include <iostream>
#include <fstream>

// Konstruktor kopiujacy liste pasazerow
listapasazerow::listapasazerow(const listapasazerow& zrodlo) {
	const wezel* akt = zrodlo.glowa.get();

	// Tworzy kopie listy wezel po wezle
	while (akt != nullptr) {
		dodaj(akt->dane);
		akt = akt->nastepny.get();
	}
}

//
//listapasazerow& listapasazerow::operator= (const listapasazerow& zrodlo) {
//
//}

// Metoda dodajaca kopie pasazera "p" na koniec listy
void listapasazerow::dodaj(const pasazer& p) {
	// Tworzy nowy wezel zawierajacy miejsce na dane pasazera i wskaznik na kolejny wezel
	std::unique_ptr<wezel> nowywezel = std::make_unique<wezel>();

	// Kopiuje dane pasazera do wezla
	nowywezel->dane = p;

	// Pusta lista: nowy wezel zostaje pierwszym elementem
	if (glowa == nullptr) {
		glowa = std::move(nowywezel);
		return;
	}

	// Przechodzi przez liste az dojdzie do ostatniego elementu
	wezel* aktualny = glowa.get();
	while (aktualny->nastepny != nullptr) {
		aktualny = aktualny->nastepny.get();
	}

	// Podpina utworzony wezel na koniec listy
	aktualny->nastepny = std::move(nowywezel);
}

// Zapisuje dane pasazerow do strumienia (plik lub ekran)
void listapasazerow::zapisz(std::ostream& os) const {
	// Tworzy wskaznik na pierwszy wezel; const, poniewaz nie chcemy edytowac danych
	const wezel* aktwezel = glowa.get();

	// Zapisuje kazdego pasazera w osobnej linii, pola oddzielone ';'
	while (aktwezel != nullptr) {
		os << aktwezel->dane.passengerid << ";";
		os << aktwezel->dane.survived << ";";
		os << aktwezel->dane.pclass << ";";
		os << aktwezel->dane.name << ";";
		os << aktwezel->dane.sex << ";";
		os << aktwezel->dane.age << ";";
		os << aktwezel->dane.sibsp << ";";
		os << aktwezel->dane.parch << ";";
		os << aktwezel->dane.ticket << ";";
		os << aktwezel->dane.fare << ";";
		os << aktwezel->dane.cabin << ";";
		os << aktwezel->dane.embarked << '\n';

		// Przechodzi do kolejnego wezla
		aktwezel = aktwezel->nastepny.get();
	}
}

// Wyszukuje pasazera po podanym id
const pasazer* listapasazerow::wyszukaj(int id)const {
	const wezel* szukany = glowa.get();

	// Idzie po liscie,az znajdzie id lub lista sie skonczy
	while (szukany != nullptr && szukany->dane.passengerid != id) {
		szukany = szukany->nastepny.get();
	}

	// Nie ma pasazera o wskazanym id
	if (szukany == nullptr) return nullptr;

	// Zwraca adres danych znalezionego pasazera
	return &szukany->dane;
}