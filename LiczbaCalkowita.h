#ifndef LICZBA_CALKOWITA_HPP
#define LICZBA_CALKOWITA_HPP

#include <vector>
#include <string>
#include <iostream>
#include <stdexcept>

class WyjatekLiczbyCalkowitej : public std::invalid_argument {
public:
    explicit WyjatekLiczbyCalkowitej(const std::string& komunikat)
        : std::invalid_argument(komunikat) {}
};

class PustyNapisWyjatek : public WyjatekLiczbyCalkowitej {
public:
    PustyNapisWyjatek()
        : WyjatekLiczbyCalkowitej("Napis reprezentujacy liczbe nie moze byc pusty.") {}
};

class BrakCyfrWyjatek : public WyjatekLiczbyCalkowitej {
public:
    explicit BrakCyfrWyjatek(const std::string& napis)
        : WyjatekLiczbyCalkowitej("Napis \"" + napis + "\" zawiera sam znak bez cyfr.") {}
};

class NiedozwolonyZnakWyjatek : public WyjatekLiczbyCalkowitej {
private:
    char znak;
    size_t pozycja;

public:
    NiedozwolonyZnakWyjatek(char z, size_t poz)
        : WyjatekLiczbyCalkowitej("Napis zawiera niedozwolony znak '" + std::string(1, z) +
                                  "' na pozycji " + std::to_string(poz) + "."),
          znak(z), pozycja(poz) {}

    char pobierzZnak() const noexcept { return znak; }
    size_t pobierzPozycje() const noexcept { return pozycja; }
};

// Specyfikacja niezmienności:
// - wypisz(), operator+() i operator<< sa oznaczone jako const - nie modyfikuja stanu obiektu
//   (cyfry, ujemna), na ktorym sa wywolywane.
// - Parametry przekazywane przez referencje (napis, inna, liczba) sa oznaczone jako const
//   wszedzie, gdzie metoda nie modyfikuje przekazanego obiektu.
// - normalizuj() oraz operator=() nie sa const, poniewaz z zasady modyfikuja stan *this.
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
    explicit LiczbaCalkowita(const char* napis);
    LiczbaCalkowita(const LiczbaCalkowita& inna);

    LiczbaCalkowita& operator=(const LiczbaCalkowita& inna);

    void wypisz(std::ostream& os = std::cout) const;

    LiczbaCalkowita operator+(const LiczbaCalkowita& inna) const;

    friend std::ostream& operator<<(std::ostream& os, const LiczbaCalkowita& liczba);

private:
    static int porownajModul(const std::vector<int>& a, const std::vector<int>& b) noexcept;
    static std::vector<int> dodajModul(const std::vector<int>& a, const std::vector<int>& b);
    static std::vector<int> odejmijModul(const std::vector<int>& a, const std::vector<int>& b);
};

#endif // LICZBA_CALKOWITA_HPP