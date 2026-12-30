#include "dataset.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>

// Metoda zwraca prawda/falsz, odczytuje plik i zapisuje dane do macierzy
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

			// Zapisuje imie i nazwisko do jednej komorki macierzy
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

		// Zapis pojedynczych slow bufora do jednego wiersza macierzy
		macierzt.push_back(wiersz);
	}

	// Kontrolne wyswietlenie macierzy
	for (int i = 0; i < macierzt.size(); i++) {
		for (int j = 0; j < macierzt[i].size(); j++) {
			std::cout << macierzt[i][j];
		}

		std::cout << " ||ilosc komorek macierzy: " << macierzt[i].size() << "   " << i + 2 << "\n";
	}

	plikcsv.close();
	return true;
}