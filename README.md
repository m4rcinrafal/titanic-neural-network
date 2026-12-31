# Titanic Neural Network 

Prosta sieć neuronowa napisana od zera w C++, która na podstawie danych pasażera przewiduje, czy przeżył katastrofę Titanica.

## Założenia projektu

Projekt zaliczeniowy z programowania w C++ (3. semestr). Wymagania narzucały własną strukturę danych (bez kontenerów STL, na inteligentnych wskaźnikach) z wyszukiwaniem, sortowaniem i serializacją. Dlatego dane pasażerów przechowuję we własnej liście jednokierunkowej, choć do samej sieci wystarczyłby `std::vector`.

## Planowane funkcje

- wczytywanie danych 891 pasażerów z `train.csv`,
- własna lista jednokierunkowa na `std::unique_ptr`: dodawanie, wyszukiwanie, sortowanie, zapis do pliku,
- konstruktory i operatory przypisania (kopiujące i przenoszące), z kopią głęboką,
- przygotowanie danych: wybór cech, zamiana tekstu na liczby, uzupełnianie braków, skalowanie,
- sieć neuronowa: propagacja w przód, funkcja kosztu, propagacja wsteczna, trening,
- ocena na zbiorze testowym.

## Struktura

- `linkedlist.h`, `linkedlist.cpp` - struktura pasażera i lista
- `dataset.h`, `dataset.cpp` - wczytywanie danych
- `neuron.h`, `neuron.cpp` - neuron
- `main.cpp` - przebieg programu

## Dane

Zbiór Titanic z Kaggle.
