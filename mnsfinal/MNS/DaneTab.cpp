#include <cstdlib>
#include <fstream>
#include <iostream>
#include "DaneTab.h"

DaneTab::DaneTab(std::string nazwa)
{
	std::ifstream plik(nazwa);
	if (!plik)
	{
		std::cerr << "Nie mozna otworzyc pliku: " << nazwa << std::endl;
		exit(1);
	}

	dlugosc = 0;
	std::string wiersz;
	while (std::getline(plik, wiersz))
		if (wiersz.find_first_of("0123456789") != std::string::npos)
			dlugosc++;

	plik.clear();
	plik.seekg(0);
	int ile = 0;
	float liczba;
	while (plik >> liczba)
		ile++;

	if (!plik.eof() || dlugosc == 0 || ile % dlugosc != 0 || ile / dlugosc < 2)
	{
		std::cerr << "Zly format pliku: " << nazwa << std::endl;
		exit(1);
	}

	plik.clear();
	plik.seekg(0);
	int wymiar = ile / dlugosc - 1;
	float* wspolrzedne = new float[wymiar];
	obiekty = new ObiektTab*[dlugosc];
	klasy = new int[dlugosc];
	for (int i = 0; i < dlugosc; i++)
	{
		for (int j = 0; j < wymiar; j++)
			plik >> wspolrzedne[j];
		plik >> klasy[i];
		obiekty[i] = new ObiektTab(wspolrzedne, wymiar);
	}
	delete[] wspolrzedne;
}

DaneTab::~DaneTab()
{
	for (int i = 0; i < dlugosc; i++)
		delete obiekty[i];
	delete[] obiekty;
	delete[] klasy;
}

int DaneTab::Dlugosc()
{
	return dlugosc;
}

ObiektDanych* DaneTab::Dane(int i)
{
	return obiekty[i];
}

int DaneTab::Klasa(int i)
{
	return klasy[i];
}
