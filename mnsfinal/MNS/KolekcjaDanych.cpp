#include "KolekcjaDanych.h"

Klasy KolekcjaDanych::Klasy()
{
	::Klasy klasy;
	for (int i = 0; i < Dlugosc(); i++)
		klasy.Dodaj(Klasa(i));
	return klasy;
}
