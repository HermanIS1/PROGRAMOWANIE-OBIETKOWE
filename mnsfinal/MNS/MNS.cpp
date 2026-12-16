#include <cmath>
#include <iostream>
#include "Klasyfikator1NS.h"
#include "DaneTab.h"

float OdlegloscEuklidesowa(ObiektDanych* jeden, ObiektDanych* dwa) {
    ObiektTab* a = (ObiektTab*)jeden;
    ObiektTab* b = (ObiektTab*)dwa;
    float suma = 0;
    for (int i = 0; i < a->Dlugosc(); i++) {
        float roznica = (*a)[i] - (*b)[i];
        suma += roznica * roznica;
    }
    return sqrt(suma);
}

float OcenaKlasyfikacji(Klasy jeden, Klasy dwa) {
    float licznik = 0;
    for (int i = 0; i < jeden.Dlugosc(); i++) {
        if (jeden[i] == dwa[i]) {
            licznik++;
        }
    }
    return licznik/jeden.Dlugosc();
}

int main()
{
    KolekcjaDanych *k1 = new DaneTab("iris-raw-half1.dat");
    Klasyfikator1NS klasyfikator(k1, OdlegloscEuklidesowa);
    KolekcjaDanych *k2 = new DaneTab("iris-raw-half2.dat");
    
    Klasy klasy = klasyfikator.Klasyfikuj(k2);
    float dokladnosc = OcenaKlasyfikacji(klasy, k2->Klasy());
    std::cout << "Dokładność klasyfikacji: " << dokladnosc;

    delete k1;
    delete k2;
}
