#ifndef LICZBA_CALKOWITA_HPP
#define LICZBA_CALKOWITA_HPP

#include <vector>
#include <string>
#include <iostream>

class LiczbaCalkowita {
protected:

    static const int PODSTAWA = 10000;
    static const int DLUGOSC_BLOKU = 4;

    std::vector<int> cyfry;
    bool ujemna;

    void normalizuj();

public:
    LiczbaCalkowita(int n = 0);
    explicit LiczbaCalkowita(const std::string& napis);

    void wypisz(std::ostream& os = std::cout) const;

    friend std::ostream& operator<<(std::ostream& os, const LiczbaCalkowita& liczba);
};

#endif // LICZBA_CALKOWITA_HPP