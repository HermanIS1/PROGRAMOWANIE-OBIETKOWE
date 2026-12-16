#include "ObiektTab.h"

ObiektTab::ObiektTab(float* wspolrzedne, int dlugosc)
{
	ObiektTab::dlugosc = dlugosc;
	ObiektTab::wspolrzedne = new float[dlugosc];
	for (int i = 0; i < dlugosc; i++)
		ObiektTab::wspolrzedne[i] = wspolrzedne[i];
}

ObiektTab::~ObiektTab()
{
	delete[] wspolrzedne;
}

int ObiektTab::Dlugosc()
{
	return dlugosc;
}

float ObiektTab::operator[](int i)
{
	return wspolrzedne[i];
}
