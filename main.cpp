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
    } catch (const PustyNapisWyjatek& e) {
        std::cout << "[str] " << opis << " (\"" << napis << "\") -> WYJATEK (PustyNapisWyjatek): " << e.what() << "\n";
    } catch (const BrakCyfrWyjatek& e) {
        std::cout << "[str] " << opis << " (\"" << napis << "\") -> WYJATEK (BrakCyfrWyjatek): " << e.what() << "\n";
    } catch (const NiedozwolonyZnakWyjatek& e) {
        std::cout << "[str] " << opis << " (\"" << napis << "\") -> WYJATEK (NiedozwolonyZnakWyjatek [znak='"
                  << e.pobierzZnak() << "', poz=" << e.pobierzPozycje() << "]): " << e.what() << "\n";
    } catch (const WyjatekLiczbyCalkowitej& e) {
        std::cout << "[str] " << opis << " (\"" << napis << "\") -> WYJATEK (WyjatekLiczbyCalkowitej): " << e.what() << "\n";
    } catch (const std::exception& e) {
        std::cout << "[str] " << opis << " (\"" << napis << "\") -> WYJATEK (std::exception): " << e.what() << "\n";
    }
}

void testCString(const char* napis, const std::string& opis) {
    std::string repr = (napis == nullptr) ? "nullptr" : ("\"" + std::string(napis) + "\"");
    try {
        LiczbaCalkowita l(napis);
        std::cout << "[c-str] " << opis << " (" << repr << ") -> ";
        l.wypisz();
        std::cout << "\n";
    } catch (const std::invalid_argument& e) {
        std::cout << "[c-str] " << opis << " (" << repr << ") -> WYJATEK (std::invalid_argument): " << e.what() << "\n";
    } catch (const std::exception& e) {
        std::cout << "[c-str] " << opis << " (" << repr << ") -> WYJATEK (std::exception): " << e.what() << "\n";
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

    std::cout << "\n=== TESTY BLEDNYCH DANYCH (OBSLUGA WYJATKOW) ===\n";
    testCString(nullptr, "Wskaznik nullptr");
    testString("", "Pusty napis");
    testString("-", "Sam znak minus");
    testString("+", "Sam znak plus");
    testString("1234a5678", "Litera w srodku");
    testString("12 34", "Spacja w srodku");
    testString(" 1234", "Spacja na poczatku");
    testString("--123", "Podwojny znak minus");
    testString("12.34", "Liczba zmiennoprzecinkowa (kropka)");

    std::cout << "\n=== TESTY KONSTRUKTORA KOPIUJACEGO I OPERATORA PRZYPISANIA ===\n";
    LiczbaCalkowita a(12345);
    LiczbaCalkowita b(a);
    std::cout << "[kopia] a = " << a << ", b(a) = " << b << "\n";

    LiczbaCalkowita c(-1);
    c = a;
    std::cout << "[przypisanie] c = a -> c = " << c << "\n";

    std::cout << "\n=== TESTY DODAWANIA ===\n";
    std::cout << LiczbaCalkowita(123) << " + " << LiczbaCalkowita(877) << " = " << (LiczbaCalkowita(123) + LiczbaCalkowita(877)) << "\n";
    std::cout << LiczbaCalkowita(-500) << " + " << LiczbaCalkowita(300) << " = " << (LiczbaCalkowita(-500) + LiczbaCalkowita(300)) << "\n";
    std::cout << LiczbaCalkowita(500) << " + " << LiczbaCalkowita(-300) << " = " << (LiczbaCalkowita(500) + LiczbaCalkowita(-300)) << "\n";
    std::cout << LiczbaCalkowita(-500) << " + " << LiczbaCalkowita(-300) << " = " << (LiczbaCalkowita(-500) + LiczbaCalkowita(-300)) << "\n";
    std::cout << LiczbaCalkowita("999999999999999999") << " + " << LiczbaCalkowita(1) << " = " << (LiczbaCalkowita("999999999999999999") + LiczbaCalkowita(1)) << "\n";
    std::cout << LiczbaCalkowita(100) << " + " << LiczbaCalkowita(-100) << " = " << (LiczbaCalkowita(100) + LiczbaCalkowita(-100)) << "\n";

    return 0;
}