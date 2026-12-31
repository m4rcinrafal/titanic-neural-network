#include "dataset.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>

// Odczytuje plik i zapisuje dane do listy
bool odczytpliku::odczyt() {
	std::ifstream plikcsv("train.csv");

	// Jezeli plik csv nie zostal prawidlowo otwarty funkcja zwraca falsz i konczy dzialanie
	if (!plikcsv.is_open()) return false;

	std::string linia;

	std::getline(plikcsv, linia); // Pobiera pierwszy wiersz pliku csv w celu pominiêcia go

	// Pobiera wiersze pliku csv. Nadpisuje je do zmiennej "linia" pomijajac naglowek.
	while (std::getline(plikcsv, linia)) {
		std::stringstream ss(linia); // "linia" zostaje skopiowana do ss
		std::string bufor;
		std::string imienazwisko;
		std::vector<std::string> wiersz;
		pasazer osoba;
		int j = 0;

		// Oddziela slowa od ',' usuwa '"' i zapisuje slowa do bufora
		while (std::getline(ss, bufor, ',')) {
			// Dzieki uzyciu funkcji .find  warunek wykonuje sie jeden raz niezaleznie od liczby '"'
			if (bufor.find('"') != std::string::npos) {
				bufor.erase(std::remove(bufor.begin(), bufor.end(), '"'), bufor.end());
				imienazwisko += bufor;
				j++;
			}

			// Dodaje przecinek po nazwisku
			if (j == 1) imienazwisko += ",";

			// Zapisuje imie i nazwisko do jednej komorki 
			if (j == 2) {
				wiersz.push_back(imienazwisko);
				imienazwisko.clear();
				j = 0;
			}
			// Imie nie zostaje zapisane podwojnie
			else if (j != 1) wiersz.push_back(bufor);
		}

		// Dodaje pusta komorke w przypadku braku danych w Embarked
		if (wiersz.size() == 11) wiersz.push_back("");

		// przepisuje dane z wiersza do pol obiektu osoba
		osoba.passengerid = std::stoi(wiersz[0]);
		osoba.survived = std::stoi(wiersz[1]);
		osoba.pclass = std::stoi(wiersz[2]);
		osoba.name = wiersz[3];
		osoba.sex = wiersz[4];
		if (!wiersz[5].empty()) osoba.age = std::stod(wiersz[5]);
		osoba.sibsp = std::stoi(wiersz[6]);
		osoba.parch = std::stoi(wiersz[7]);
		osoba.ticket = wiersz[8];
		osoba.fare = std::stod(wiersz[9]);
		osoba.cabin = wiersz[10];
		if (!wiersz[11].empty()) osoba.embarked = wiersz[11][0];

		// Zapisuje pasazera do wezla w liscie
		lista.dodaj(osoba);
	}

	plikcsv.close();
	return true;
}