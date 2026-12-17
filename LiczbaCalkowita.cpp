#include "LiczbaCalkowita.h"
#include <iomanip>
#include <stdexcept>
#include <cctype>
#include <algorithm>
#include <cstdlib>

void LiczbaCalkowita::normalizuj() {
    while (cyfry.size() > 1 && cyfry.back() == 0) {
        cyfry.pop_back();
    }
    if (cyfry.size() == 1 && cyfry[0] == 0) {
        ujemna = false;
    }
}

LiczbaCalkowita::LiczbaCalkowita(int n) : ujemna(n < 0) {
    if (n == 0) {
        cyfry.push_back(0);
        return;
    }

    while (n != 0) {
        cyfry.push_back(std::abs(n % PODSTAWA));
        n /= PODSTAWA;
    }
}

LiczbaCalkowita::LiczbaCalkowita(const char* napis)
    : LiczbaCalkowita(napis != nullptr
                      ? std::string(napis)
                      : throw std::invalid_argument("Wskaznik na napis nie moze byc nullptr.")) {
}

LiczbaCalkowita::LiczbaCalkowita(const std::string& napis) : ujemna(false) {
    if (napis.empty()) {
        throw PustyNapisWyjatek();
    }

    int start = 0;
    if (napis[0] == '-') {
        ujemna = true;
        start = 1;
    } else if (napis[0] == '+') {
        start = 1;
    }

    if (start == static_cast<int>(napis.length())) {
        throw BrakCyfrWyjatek(napis);
    }

    for (size_t i = start; i < napis.length(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(napis[i]))) {
            throw NiedozwolonyZnakWyjatek(napis[i], i);
        }
    }

    for (int i = static_cast<int>(napis.length()); i > start; i -= DLUGOSC_BLOKU) {
        int poczatekBloku = std::max(start, i - DLUGOSC_BLOKU);
        int dlugosc = i - poczatekBloku;
        int wartoscBloku = std::stoi(napis.substr(poczatekBloku, dlugosc));
        cyfry.push_back(wartoscBloku);
    }

    normalizuj();
}

LiczbaCalkowita::LiczbaCalkowita(const LiczbaCalkowita& inna)
    : cyfry(inna.cyfry), ujemna(inna.ujemna) {
}

LiczbaCalkowita& LiczbaCalkowita::operator=(const LiczbaCalkowita& inna) {
    if (this != &inna) {
        cyfry = inna.cyfry;
        ujemna = inna.ujemna;
    }
    return *this;
}

int LiczbaCalkowita::porownajModul(const std::vector<int>& a, const std::vector<int>& b) noexcept {
    if (a.size() != b.size()) {
        return a.size() < b.size() ? -1 : 1;
    }
    for (int i = static_cast<int>(a.size()) - 1; i >= 0; --i) {
        if (a[i] != b[i]) {
            return a[i] < b[i] ? -1 : 1;
        }
    }
    return 0;
}

std::vector<int> LiczbaCalkowita::dodajModul(const std::vector<int>& a, const std::vector<int>& b) {
    std::vector<int> wynik;
    int przeniesienie = 0;
    size_t n = std::max(a.size(), b.size());
    for (size_t i = 0; i < n || przeniesienie != 0; ++i) {
        int suma = przeniesienie;
        if (i < a.size()) suma += a[i];
        if (i < b.size()) suma += b[i];
        wynik.push_back(suma % PODSTAWA);
        przeniesienie = suma / PODSTAWA;
    }
    return wynik;
}

std::vector<int> LiczbaCalkowita::odejmijModul(const std::vector<int>& a, const std::vector<int>& b) {
    std::vector<int> wynik;
    int pozyczka = 0;
    for (size_t i = 0; i < a.size(); ++i) {
        int roznica = a[i] - pozyczka - (i < b.size() ? b[i] : 0);
        if (roznica < 0) {
            roznica += PODSTAWA;
            pozyczka = 1;
        } else {
            pozyczka = 0;
        }
        wynik.push_back(roznica);
    }
    return wynik;
}

LiczbaCalkowita LiczbaCalkowita::operator+(const LiczbaCalkowita& inna) const {
    LiczbaCalkowita wynik;
    if (ujemna == inna.ujemna) {
        wynik.cyfry = dodajModul(cyfry, inna.cyfry);
        wynik.ujemna = ujemna;
    } else {
        int porownanie = porownajModul(cyfry, inna.cyfry);
        if (porownanie == 0) {
            wynik.cyfry = {0};
            wynik.ujemna = false;
        } else if (porownanie > 0) {
            wynik.cyfry = odejmijModul(cyfry, inna.cyfry);
            wynik.ujemna = ujemna;
        } else {
            wynik.cyfry = odejmijModul(inna.cyfry, cyfry);
            wynik.ujemna = inna.ujemna;
        }
    }
    wynik.normalizuj();
    return wynik;
}

void LiczbaCalkowita::wypisz(std::ostream& os) const {
    if (!os.good()) {
        throw std::ios_base::failure("Strumien wyjsciowy jest w stanie bledu.");
    }
    if (cyfry.empty()) {
        throw std::logic_error("Nieprawidlowy stan obiektu: brak cyfr do wypisania.");
    }

    if (ujemna) {
        os << '-';
    }

    os << cyfry.back();

    for (int i = static_cast<int>(cyfry.size()) - 2; i >= 0; --i) {
        os << std::setw(DLUGOSC_BLOKU) << std::setfill('0') << cyfry[i];
    }
}

std::ostream& operator<<(std::ostream& os, const LiczbaCalkowita& liczba) {
    liczba.wypisz(os);
    return os;
}