#pragma once

#include <string>
#include <memory>

struct pasazer {
	int passengerid = 0;
	int survived = 0;
	int pclass = 0;
	std::string name;
	std::string sex;
	double age = 0.0; //wartoœæ 0.0 oznacza brak danych w pliku csv
	int sibsp = 0;
	int parch = 0;
	std::string ticket;
	double fare = 0.0;
	std::string cabin;
	char embarked = '?'; //podobnie jak wczesniej wartoœæ '?' oznacza brak danych w pliku
};

class listapasazerow {
public:
	void dodaj(const pasazer& p);

private:
	struct wezel {
		pasazer dane; //dane odpowiada pojedynczemu pasazerowi
		std::unique_ptr<wezel> nastepny; //unikalny wskaznik na nastepny element listy
	};
	std::unique_ptr<wezel> glowa; //wskaznik na pierwszy element listy
};