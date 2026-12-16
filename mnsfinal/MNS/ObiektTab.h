#pragma once
#include "ObiektDanych.h"

class ObiektTab :
    public ObiektDanych
{
    float* wspolrzedne;
    int dlugosc;
public:
    ObiektTab(float* wspolrzedne, int dlugosc);
    ~ObiektTab();
    int Dlugosc();
    float operator[](int i);
};

