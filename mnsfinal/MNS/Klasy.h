#pragma once
class Klasy
{
	int* klasy;
	int dlugosc;
public:
	Klasy();
	Klasy(const Klasy& inne);
	Klasy& operator=(const Klasy& inne);
	~Klasy();
	void Dodaj(int klasa);
	int Dlugosc();
	int operator[](int i);
};

