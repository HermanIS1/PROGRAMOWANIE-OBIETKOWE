#include "Klasy.h"

Klasy::Klasy()
{
	klasy = nullptr;
	dlugosc = 0;
}

Klasy::Klasy(const Klasy& inne)
{
	dlugosc = inne.dlugosc;
	klasy = new int[dlugosc];
	for (int i = 0; i < dlugosc; i++)
		klasy[i] = inne.klasy[i];
}

Klasy& Klasy::operator=(const Klasy& inne)
{
	if (this != &inne)
	{
		delete[] klasy;
		dlugosc = inne.dlugosc;
		klasy = new int[dlugosc];
		for (int i = 0; i < dlugosc; i++)
			klasy[i] = inne.klasy[i];
	}
	return *this;
}

Klasy::~Klasy()
{
	delete[] klasy;
}

void Klasy::Dodaj(int klasa)
{
	int* nowe = new int[dlugosc + 1];
	for (int i = 0; i < dlugosc; i++)
		nowe[i] = klasy[i];
	nowe[dlugosc] = klasa;
	delete[] klasy;
	klasy = nowe;
	dlugosc++;
}

int Klasy::Dlugosc()
{
	return dlugosc;
}

int Klasy::operator[](int i)
{
	return klasy[i];
}
