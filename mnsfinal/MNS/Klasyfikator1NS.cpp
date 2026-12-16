#include <limits>
#include "Klasyfikator1NS.h"

Klasyfikator1NS::Klasyfikator1NS(KolekcjaDanych* danetrn, MiaraOdleglosci odleglosc)
{
	Klasyfikator1NS::danetrn = danetrn;
	Klasyfikator1NS::odleglosc = odleglosc;
}

Klasy Klasyfikator1NS::Klasyfikuj(KolekcjaDanych* dane)
{
	Klasy klasy;
	for (int i = 0; i < dane->Dlugosc(); i++)
		klasy.Dodaj(Klasyfikuj(dane->Dane(i)));
	return klasy;
}

int Klasyfikator1NS::Klasyfikuj(ObiektDanych* dane)
{
	float odlmin = std::numeric_limits<float>::infinity();
	int indmin = -1;
	for (int i = 0; i < danetrn->Dlugosc(); i++)
	{
		float odl = odleglosc(dane, danetrn->Dane(i));
		if (odl < odlmin)
		{
			odlmin = odl;
			indmin = i;
		}
	}
	return danetrn->Klasa(indmin);
}
