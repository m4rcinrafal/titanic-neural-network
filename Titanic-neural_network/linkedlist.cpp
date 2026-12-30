#include "linkedlist.h"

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