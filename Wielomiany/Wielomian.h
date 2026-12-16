#include <iostream>

class Wielomian;

class BazaWielomianu
{
protected:
    int stopien;
    bool poprawny;

    BazaWielomianu(int stopien = 0, bool poprawny = true);

public:
    virtual ~BazaWielomianu() {}

    int Stopien() const { return stopien; }
    bool Poprawny() const { return poprawny; }

    void Pokaz(std::ostream &wyj = std::cout) const;

    Wielomian Pochodna() const;

    double operator()(double punkt) const;
    virtual double operator[](int i) const = 0;
};

class Wielomian : public BazaWielomianu
{
private:
    double *wsp;

    void Normalizuj();

public:
    Wielomian();
    Wielomian(const char *napis);
    Wielomian(const double tab[], int liczba);
    Wielomian(const BazaWielomianu &w);
    Wielomian(const Wielomian &w);
    ~Wielomian();

    Wielomian &operator+=(const BazaWielomianu &w);
    Wielomian &operator-=(const BazaWielomianu &w);
    Wielomian &operator*=(const BazaWielomianu &w);
    Wielomian &operator/=(const BazaWielomianu &w);
    Wielomian &operator%=(const BazaWielomianu &w);

    Wielomian &operator=(const Wielomian &w);

    double operator[](int i) const;
};

class Jednomian : public BazaWielomianu
{
private:
    double wsp;

    void Normalizuj();

public:
    Jednomian(double wspolczynnik, int stopien);

    Jednomian &operator*=(const Jednomian &j);
    Jednomian &operator/=(const Jednomian &j);
    Jednomian &operator%=(const Jednomian &j);

    double operator[](int i) const;
};

Wielomian operator+(const BazaWielomianu &a, const BazaWielomianu &b);
Wielomian operator-(const BazaWielomianu &a, const BazaWielomianu &b);
Wielomian operator*(const BazaWielomianu &a, const BazaWielomianu &b);
Wielomian operator/(const BazaWielomianu &a, const BazaWielomianu &b);
Wielomian operator%(const BazaWielomianu &a, const BazaWielomianu &b);

Jednomian operator*(const Jednomian &a, const Jednomian &b);
Jednomian operator/(const Jednomian &a, const Jednomian &b);
Jednomian operator%(const Jednomian &a, const Jednomian &b);

Wielomian operator+(const BazaWielomianu &w, double liczba);
Wielomian operator+(double liczba, const BazaWielomianu &w);

Wielomian operator-(const BazaWielomianu &w, double liczba);
Wielomian operator-(double liczba, const BazaWielomianu &w);

Wielomian operator*(const BazaWielomianu &w, double liczba);
Wielomian operator*(double liczba, const BazaWielomianu &w);
Jednomian operator*(const Jednomian &j, double liczba);
Jednomian operator*(double liczba, const Jednomian &j);

Wielomian operator/(const BazaWielomianu &w, double liczba);
Jednomian operator/(const Jednomian &j, double liczba);

std::ostream &operator<<(std::ostream &wyj, const BazaWielomianu &w);
std::istream &operator>>(std::istream &wej, Wielomian &w);

void pomidOdstepy(const char *&napis);
int rozpoznajStopien(const char napis[]);
const char *analizujJednomian(const char napis[], int stopien, double wsp[]);
int analizujJednomiany(const char napis[], int stopien, double wsp[]);
