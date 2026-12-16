#pragma once
#include <string>
#include "KolekcjaDanych.h"
#include "ObiektTab.h"

class DaneTab :
    public KolekcjaDanych
{
    ObiektTab** obiekty;
    int* klasy;
    int dlugosc;
public:
    DaneTab(std::string nazwa);
    ~DaneTab();
    int Dlugosc();
    ObiektDanych* Dane(int i);
    int Klasa(int i);
};

