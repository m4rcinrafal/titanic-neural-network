#include "linkedlist.h"

#include <iostream>
#include <memory>

void listapasazerow::dodaj(const pasazer& p) {
	std::unique_ptr<wezel> nowywezel(std::make_unique<wezel>());

	nowywezel->dane = p;

	if (glowa == nullptr) {
		glowa = std::move(nowywezel);
		return;
	}

	wezel* akt = glowa.get();
	while (akt->nastepny != nullptr) {
		akt = akt->nastepny.get();
	}

	akt->nastepny = std::move(nowywezel);
}