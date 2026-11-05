#include <iostream>
#include <climits>
#include "LiczbaCalkowita.h"

void testInt(int wartosc, const std::string& opis) {
    LiczbaCalkowita l(wartosc);
    std::cout << "[int] " << opis << " (" << wartosc << ") -> ";
    l.wypisz();
    std::cout << "\n";
}

void testString(const std::string& napis, const std::string& opis) {
    try {
        LiczbaCalkowita l(napis);
        std::cout << "[str] " << opis << " (\"" << napis << "\") -> ";
        l.wypisz();
        std::cout << "\n";
    } catch (const std::exception& e) {
        std::cout << "[str] " << opis << " (\"" << napis << "\") -> WYJATEK: " << e.what() << "\n";
    }
}

int main() {
    std::cout << "=== TESTY KONSTRUKTORA OD INT ===\n";
    testInt(0, "Zero");
    testInt(7, "Pojedyncza cyfra");
    testInt(10000, "Dokladnie podstawa (granica bloku)");
    testInt(-9999, "Granica jednego bloku ujemna");
    testInt(123456789, "Standardowa liczba dodatnia");
    testInt(-100000005, "Liczba z zerami w srodku bloku");
    testInt(INT_MAX, "INT_MAX");
    testInt(INT_MIN, "INT_MIN");

    std::cout << "\n=== TESTY KONSTRUKTORA OD NAPISU ===\n";
    testString("0", "Zero z napisu");
    testString("-0", "Minus zero (powinno znormalizowac do 0)");
    testString("-00000000", "Wiele zer z minusem");
    testString("00000123456", "Zera wiodace dodatnie");
    testString("-0001000000000000000000000005", "Duza liczba z zerami w srodku i na poczatku");
    testString("999999999999999999999999999999999999999999", "Bardzo duza liczba (42 dziewiatki)");
    testString("+12345678901234567890", "Jawny znak plus");

    std::cout << "\n=== TESTY BLEDNYCH DANYCH ===\n";
    testString("", "Pusty napis");
    testString("-", "Sam znak minus");
    testString("1234a5678", "Litera w srodku");
    testString("12 34", "Spacja w srodku");

    return 0;
}