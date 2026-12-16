#pragma once
#include "ObiektDanych.h"
#include "Klasy.h"

class KolekcjaDanych
{
public:
	virtual ~KolekcjaDanych() {}
	virtual int Dlugosc() = 0;
	virtual ObiektDanych* Dane(int i) = 0;
	virtual int Klasa(int i) = 0;
	::Klasy Klasy();
};

