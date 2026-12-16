#include "Wielomian.h"
#include <iostream>
#include <cstdlib>
#include <string>

using namespace std;

void pomidOdstepy(const char *&napis)
{
    while (*napis == ' ' || *napis == '\t')
        napis++;
}

void Wielomian::Normalizuj()
{
    while (stopien > 0 && wsp[stopien] == 0)
        stopien--;
}

int rozpoznajStopien(const char napis[])
{
    int n = 0;

    for (int i = 0; napis[i] != '\0'; ++i)
    {
        if (napis[i] == 'x')
        {
            int j = i + 1;

            while (napis[j] == ' ' || napis[j] == '\t')
                j++;

            int s = 1;

            if (napis[j] == '^')
            {
                j++;

                while (napis[j] == ' ' || napis[j] == '\t')
                    j++;

                char *r;
                s = strtol(&napis[j], &r, 10);

                if (r == &napis[j] || s < 0)
                    return -1;
            }

            if (s > n)
                n = s;
        }
    }

    return n;
}

const char *analizujJednomian(const char napis[], int stopien, double wsp[])
{
    const char *poczatek = napis;

    double liczbaR = 1;
    int liczbaC = 0;
    int znak = 1;

    pomidOdstepy(napis);

    if (*napis == '-')
    {
        znak = -1;
        napis++;
    }
    else if (*napis == '+')
        napis++;

    pomidOdstepy(napis);

    if (*napis == '+' || *napis == '-' || *napis == '\0')
        return poczatek;

    if (*napis == 'x')
        liczbaR = 1;
    else
    {
        char *r;
        liczbaR = strtod(napis, &r);

        if (r == napis)
            return poczatek;

        napis = r;
    }

    pomidOdstepy(napis);

    if (*napis == 'x')
    {
        napis++;
        pomidOdstepy(napis);

        if (*napis == '^')
        {
            napis++;
            pomidOdstepy(napis);

            char *r;
            liczbaC = strtol(napis, &r, 10);

            if (r == napis || liczbaC < 0)
                return poczatek;

            napis = r;
        }
        else
            liczbaC = 1;
    }

    if (liczbaC > (int)stopien)
        return poczatek;

    wsp[liczbaC] += znak * liczbaR;

    pomidOdstepy(napis);

    return napis;
}

int analizujJednomiany(const char napis[], int stopien, double wsp[])
{
    pomidOdstepy(napis);

    if (*napis == '\0')
        return 0;

    while (*napis != '\0')
    {
        const char *nowy = analizujJednomian(napis, stopien, wsp);

        if (nowy == napis)
            return 0;

        napis = nowy;
        pomidOdstepy(napis);

        if (*napis == '\0')
            return 1;

        if (*napis != '+' && *napis != '-')
            return 0;
    }

    return 1;
}

BazaWielomianu::BazaWielomianu(int stopien, bool poprawny)
{
    BazaWielomianu::stopien = stopien;
    BazaWielomianu::poprawny = poprawny;
}

void BazaWielomianu::Pokaz(ostream &wyj) const
{
    bool pierwszy = true;

    for (int i = stopien; i >= 0; i--)
    {
        double wspolczynnik = (*this)[i];

        if (wspolczynnik == 0)
            continue;

        if (!pierwszy)
            wyj << (wspolczynnik < 0 ? " - " : " + ");
        else if (wspolczynnik < 0)
            wyj << "-";

        double wartosc = wspolczynnik < 0
                             ? -wspolczynnik
                             : wspolczynnik;

        if (i == 0 || wartosc != 1)
            wyj << wartosc;

        if (i > 0)
        {
            wyj << "x";

            if (i > 1)
                wyj << "^" << i;
        }

        pierwszy = false;
    }

    if (pierwszy)
        wyj << "0";

    wyj << endl;
}

Wielomian BazaWielomianu::Pochodna() const
{
    if (stopien == 0)
    {
        double tab[1] = {0};
        return Wielomian(tab, 1);
    }

    double *nowaWsp = new double[stopien];

    for (int i = 1; i <= stopien; i++)
        nowaWsp[i - 1] = (*this)[i] * i;

    Wielomian wynik(nowaWsp, stopien);
    delete[] nowaWsp;
    return wynik;
}

double BazaWielomianu::operator()(double punkt) const
{
    double wynik = (*this)[stopien];

    for (int i = stopien - 1; i >= 0; i--)
        wynik = wynik * punkt + (*this)[i];

    return wynik;
}

Wielomian::Wielomian()
{
    stopien = 0;
    wsp = new double[1];
    wsp[0] = 0;
    poprawny = true;
}

Wielomian::Wielomian(const char *napis)
{
    int s = rozpoznajStopien(napis);

    if (s < 0)
    {
        stopien = 0;
        wsp = new double[1];
        wsp[0] = 0;
        poprawny = false;
        return;
    }

    stopien = s;
    wsp = new double[stopien + 1];

    for (int i = 0; i <= stopien; i++)
        wsp[i] = 0;

    poprawny = analizujJednomiany(napis, stopien, wsp);

    if (!poprawny)
    {
        delete[] wsp;

        stopien = 0;
        wsp = new double[1];
        wsp[0] = 0;
    }

    Normalizuj();
}

Wielomian::Wielomian(const double tab[], int liczba)
{
    if (liczba <= 0)
    {
        stopien = 0;
        wsp = new double[1];
        wsp[0] = 0;
        poprawny = true;
        return;
    }

    stopien = liczba - 1;
    wsp = new double[liczba];

    for (int i = 0; i < liczba; i++)
        wsp[i] = tab[i];

    poprawny = true;

    Normalizuj();
}

Wielomian::Wielomian(const BazaWielomianu &w)
    : BazaWielomianu(w)
{
    wsp = new double[stopien + 1];

    for (int i = 0; i <= stopien; i++)
        wsp[i] = w[i];
}

Wielomian::Wielomian(const Wielomian &w)
    : BazaWielomianu(w)
{
    wsp = new double[stopien + 1];

    for (int i = 0; i <= stopien; i++)
        wsp[i] = w.wsp[i];
}

Wielomian::~Wielomian()
{
    delete[] wsp;
}

Wielomian &Wielomian::operator+=(const BazaWielomianu &w)
{
    if (stopien < w.Stopien())
    {
        double *nowaT = new double[w.Stopien() + 1];

        for (int i = 0; i <= stopien; ++i)
            nowaT[i] = wsp[i];

        for (int i = stopien + 1; i <= w.Stopien(); i++)
            nowaT[i] = 0;

        delete[] wsp;

        wsp = nowaT;
        stopien = w.Stopien();
    }

    for (int i = 0; i <= w.Stopien(); i++)
        wsp[i] += w[i];

    poprawny = poprawny && w.Poprawny();

    Normalizuj();

    return *this;
}

Wielomian &Wielomian::operator-=(const BazaWielomianu &w)
{
    if (stopien < w.Stopien())
    {
        double *nowaT = new double[w.Stopien() + 1];

        for (int i = 0; i <= stopien; i++)
            nowaT[i] = wsp[i];

        for (int i = stopien + 1; i <= w.Stopien(); i++)
            nowaT[i] = 0;

        delete[] wsp;

        wsp = nowaT;
        stopien = w.Stopien();
    }

    for (int i = 0; i <= w.Stopien(); i++)
        wsp[i] -= w[i];

    poprawny = poprawny && w.Poprawny();

    Normalizuj();

    return *this;
}

Wielomian &Wielomian::operator*=(const BazaWielomianu &w)
{
    double *nowaT = new double[stopien + w.Stopien() + 1];

    for (int i = 0; i <= stopien + w.Stopien(); i++)
        nowaT[i] = 0;

    for (int i = 0; i <= stopien; i++)
    {
        for (int j = 0; j <= w.Stopien(); j++)
        {
            nowaT[i + j] += wsp[i] * w[j];
        }
    }

    delete[] wsp;

    wsp = nowaT;
    stopien = stopien + w.Stopien();
    poprawny = poprawny && w.Poprawny();

    Normalizuj();

    return *this;
}

Wielomian &Wielomian::operator/=(const BazaWielomianu &w)
{
    bool zerowy = true;

    for (int i = 0; i <= w.Stopien(); i++)
    {
        if (w[i] != 0)
            zerowy = false;
    }

    if (zerowy || !w.Poprawny())
    {
        poprawny = false;
        return *this;
    }

    if (w[w.Stopien()] == 0)
    {
        poprawny = false;
        return *this;
    }

    if (stopien < w.Stopien())
    {
        delete[] wsp;

        wsp = new double[1];
        wsp[0] = 0;
        stopien = 0;
        poprawny = poprawny && w.Poprawny();

        return *this;
    }

    double *nowaT = new double[stopien - w.Stopien() + 1];
    double *dzielna = new double[stopien + 1];

    for (int i = 0; i <= stopien - w.Stopien(); i++)
        nowaT[i] = 0;

    for (int i = 0; i <= stopien; i++)
        dzielna[i] = wsp[i];

    for (int k = stopien - w.Stopien(); k >= 0; k--)
    {
        nowaT[k] = dzielna[k + w.Stopien()] / w[w.Stopien()];

        Jednomian skladnik(nowaT[k], k);

        Wielomian iloczyn = w * skladnik;

        for (int i = 0; i <= w.Stopien(); i++)
        {
            dzielna[i + k] -= iloczyn[i + k];
        }

        dzielna[k + w.Stopien()] = 0;
    }

    delete[] wsp;
    delete[] dzielna;
    wsp = nowaT;
    stopien -= w.Stopien();
    poprawny = poprawny && w.Poprawny();

    return *this;
}

Wielomian &Wielomian::operator=(const Wielomian &w)
{
    if (this == &w)
        return *this;

    delete[] wsp;

    stopien = w.stopien;
    wsp = new double[stopien + 1];

    for (int i = 0; i <= stopien; i++)
        wsp[i] = w.wsp[i];

    poprawny = w.poprawny;

    return *this;
}

Wielomian &Wielomian::operator%=(const BazaWielomianu &w)
{
    bool zerowy = true;

    for (int i = 0; i <= w.Stopien(); i++)
    {
        if (w[i] != 0)
            zerowy = false;
    }

    if (zerowy || !w.Poprawny())
    {
        poprawny = false;
        return *this;
    }

    if (w[w.Stopien()] == 0)
    {
        poprawny = false;
        return *this;
    }

    if (stopien < w.Stopien())
    {
        poprawny = poprawny && w.Poprawny();
        return *this;
    }

    double *reszta = new double[stopien + 1];
    int aktStopien = stopien;

    for (int i = 0; i <= stopien; i++)
        reszta[i] = wsp[i];

    for (int k = aktStopien - w.Stopien(); k >= 0; k--)
    {
        double mnoznikDzielnika = reszta[k + w.Stopien()] / w[w.Stopien()];

        for (int i = 0; i <= w.Stopien(); i++)
        {
            reszta[i + (k)] -= w[i] * mnoznikDzielnika;
        }

        reszta[k + w.Stopien()] = 0;
    }

    aktStopien = w.Stopien() - 1;

    delete[] wsp;

    if (aktStopien == -1)
    {
        stopien = 0;
        wsp = new double[1];
        wsp[0] = 0;
    }
    else
    {
        stopien = aktStopien;
        wsp = new double[stopien + 1];

        for (int i = 0; i <= stopien; i++)
            wsp[i] = reszta[i];
    }

    poprawny = poprawny && w.Poprawny();

    delete[] reszta;
    Normalizuj();
    return *this;
}

double Wielomian::operator[](int i) const
{
    if (i < 0 || i > stopien)
        return 0;

    return wsp[i];
}

void Jednomian::Normalizuj()
{
    if (wsp == 0)
        stopien = 0;
}

Jednomian::Jednomian(double wspolczynnik, int stopien)
    : BazaWielomianu(stopien)
{
    wsp = wspolczynnik;

    if (stopien < 0)
    {
        wsp = 0;
        poprawny = false;
    }

    Normalizuj();
}

double Jednomian::operator[](int i) const
{
    if (i != stopien)
        return 0;

    return wsp;
}

Jednomian &Jednomian::operator*=(const Jednomian &j)
{
    wsp *= j.wsp;
    stopien += j.stopien;
    poprawny = poprawny && j.poprawny;

    Normalizuj();

    return *this;
}

Jednomian &Jednomian::operator/=(const Jednomian &j)
{
    if (j.wsp == 0 || !j.poprawny)
    {
        poprawny = false;
        return *this;
    }

    if (stopien < j.stopien)
        wsp = 0;
    else
    {
        wsp /= j.wsp;
        stopien -= j.stopien;
    }

    Normalizuj();

    return *this;
}

Jednomian &Jednomian::operator%=(const Jednomian &j)
{
    if (j.wsp == 0 || !j.poprawny)
    {
        poprawny = false;
        return *this;
    }

    if (stopien >= j.stopien)
        wsp = 0;

    Normalizuj();

    return *this;
}

Wielomian operator+(const BazaWielomianu &a, const BazaWielomianu &b)
{
    Wielomian wynik(a);

    wynik += b;

    return wynik;
}

Wielomian operator-(const BazaWielomianu &a, const BazaWielomianu &b)
{
    Wielomian wynik(a);

    wynik -= b;

    return wynik;
}

Wielomian operator*(const BazaWielomianu &a, const BazaWielomianu &b)
{
    Wielomian wynik(a);

    wynik *= b;

    return wynik;
}

Wielomian operator/(const BazaWielomianu &a, const BazaWielomianu &b)
{
    Wielomian wynik(a);

    wynik /= b;

    return wynik;
}

Wielomian operator%(const BazaWielomianu &a, const BazaWielomianu &b)
{
    Wielomian wynik(a);

    wynik %= b;

    return wynik;
}

Jednomian operator*(const Jednomian &a, const Jednomian &b)
{
    Jednomian wynik(a);

    wynik *= b;

    return wynik;
}

Jednomian operator/(const Jednomian &a, const Jednomian &b)
{
    Jednomian wynik(a);

    wynik /= b;

    return wynik;
}

Jednomian operator%(const Jednomian &a, const Jednomian &b)
{
    Jednomian wynik(a);

    wynik %= b;

    return wynik;
}

Wielomian operator+(const BazaWielomianu &w, double liczba)
{
    return w + Jednomian(liczba, 0);
}

Wielomian operator+(double liczba, const BazaWielomianu &w)
{
    return Jednomian(liczba, 0) + w;
}

Wielomian operator-(const BazaWielomianu &w, double liczba)
{
    return w - Jednomian(liczba, 0);
}

Wielomian operator-(double liczba, const BazaWielomianu &w)
{
    return Jednomian(liczba, 0) - w;
}

Wielomian operator*(const BazaWielomianu &w, double liczba)
{
    return w * Jednomian(liczba, 0);
}

Wielomian operator*(double liczba, const BazaWielomianu &w)
{
    return Jednomian(liczba, 0) * w;
}

Wielomian operator/(const BazaWielomianu &w, double liczba)
{
    return w / Jednomian(liczba, 0);
}

Jednomian operator*(const Jednomian &j, double liczba)
{
    return j * Jednomian(liczba, 0);
}

Jednomian operator*(double liczba, const Jednomian &j)
{
    return Jednomian(liczba, 0) * j;
}

Jednomian operator/(const Jednomian &j, double liczba)
{
    return j / Jednomian(liczba, 0);
}

ostream &operator<<(ostream &wyj, const BazaWielomianu &w)
{
    w.Pokaz(wyj);
    return wyj;
}

istream &operator>>(istream &wej, Wielomian &w)
{
    string napis;
    getline(wej >> ws, napis);
    w = Wielomian(napis.c_str());
    return wej;
}
