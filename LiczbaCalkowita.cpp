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

LiczbaCalkowita::LiczbaCalkowita(const std::string& napis) : ujemna(false) {
    if (napis.empty()) {
        throw std::invalid_argument("Napis nie moze byc pusty.");
    }

    int start = 0;
    if (napis[0] == '-') {
        ujemna = true;
        start = 1;
    } else if (napis[0] == '+') {
        start = 1;
    }

    if (start == static_cast<int>(napis.length())) {
        throw std::invalid_argument("Napis zawiera sam znak bez cyfr.");
    }

    for (size_t i = start; i < napis.length(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(napis[i]))) {
            throw std::invalid_argument("Napis zawiera niedozwolony znak: " + std::string(1, napis[i]));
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

void LiczbaCalkowita::wypisz(std::ostream& os) const {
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