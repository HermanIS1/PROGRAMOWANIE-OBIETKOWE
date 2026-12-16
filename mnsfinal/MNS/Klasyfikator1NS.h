#pragma once
#include "Klasyfikator.h"
#include "KolekcjaDanych.h"

typedef float (*MiaraOdleglosci)(ObiektDanych*, ObiektDanych*);

class Klasyfikator1NS :
    public Klasyfikator
{
    KolekcjaDanych* danetrn;
    MiaraOdleglosci odleglosc;
public: 
    Klasyfikator1NS(KolekcjaDanych* danetrn, MiaraOdleglosci odleglosc);
    Klasy Klasyfikuj(KolekcjaDanych* dane);
    int Klasyfikuj(ObiektDanych* dane);
};

