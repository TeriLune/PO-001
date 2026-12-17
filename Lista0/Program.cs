using System;

namespace Lista0
{
    class Program
    {
        private static void TestInt(int wartosc, string opis)
        {
            LiczbaCalkowita l = new LiczbaCalkowita(wartosc);
            Console.Write($"[int] {opis} ({wartosc}) -> ");
            l.Wypisz();
            Console.WriteLine();
        }

        private static void TestString(string? napis, string opis)
        {
            string repr = napis is null ? "null" : $"\"{napis}\"";
            try
            {
                LiczbaCalkowita l = new LiczbaCalkowita(napis!);
                Console.Write($"[str] {opis} ({repr}) -> ");
                l.Wypisz();
                Console.WriteLine();
            }
            catch (ArgumentNullException e)
            {
                Console.WriteLine($"[str] {opis} ({repr}) -> WYJĄTEK (ArgumentNullException): {e.Message}");
            }
            catch (PustyNapisWyjatek e)
            {
                Console.WriteLine($"[str] {opis} ({repr}) -> WYJĄTEK (PustyNapisWyjatek): {e.Message}");
            }
            catch (BrakCyfrWyjatek e)
            {
                Console.WriteLine($"[str] {opis} ({repr}) -> WYJĄTEK (BrakCyfrWyjatek): {e.Message}");
            }
            catch (NiedozwolonyZnakWyjatek e)
            {
                Console.WriteLine($"[str] {opis} ({repr}) -> WYJĄTEK (NiedozwolonyZnakWyjatek [znak='{e.Znak}', poz={e.Pozycja}]): {e.Message}");
            }
            catch (WyjatekLiczbyCalkowitej e)
            {
                Console.WriteLine($"[str] {opis} ({repr}) -> WYJĄTEK (WyjatekLiczbyCalkowitej): {e.Message}");
            }
            catch (Exception e)
            {
                Console.WriteLine($"[str] {opis} ({repr}) -> WYJĄTEK ({e.GetType().Name}): {e.Message}");
            }
        }

        static void Main(string[] args)
        {
            Console.WriteLine("=== TESTY KONSTRUKTORA OD INT ===");
            TestInt(0, "Zero");
            TestInt(7, "Pojedyncza cyfra");
            TestInt(10000, "Dokładnie podstawa (granica bloku)");
            TestInt(-9999, "Granica jednego bloku ujemna");
            TestInt(123456789, "Standardowa liczba dodatnia");
            TestInt(-100000005, "Liczba z zerami w środku bloku");
            TestInt(int.MaxValue, "int.MaxValue");
            TestInt(int.MinValue, "int.MinValue");

            Console.WriteLine("\n=== TESTY KONSTRUKTORA OD NAPISU ===");
            TestString("0", "Zero z napisu");
            TestString("-0", "Minus zero (powinno znormalizować do 0)");
            TestString("-00000000", "Wiele zer z minusem");
            TestString("00000123456", "Zera wiodące dodatnie");
            TestString("-0001000000000000000000000005", "Duża liczba z zerami w środku i na początku");
            TestString("999999999999999999999999999999999999999999", "Bardzo duża liczba (42 dziewiątki)");
            TestString("+12345678901234567890", "Jawny znak plus");

            Console.WriteLine("\n=== TESTY BŁĘDNYCH DANYCH (OBSŁUGA WYJĄTKÓW) ===");
            TestString(null, "Wartość null");
            TestString("", "Pusty napis");
            TestString("-", "Sam znak minus");
            TestString("+", "Sam znak plus");
            TestString("1234a5678", "Litera w środku");
            TestString("12 34", "Spacja w środku");
            TestString(" 1234", "Spacja na początku");
            TestString("--123", "Podwójny znak minus");
            TestString("12.34", "Liczba zmiennoprzecinkowa (kropka)");

            Console.WriteLine("\n=== TESTY KONSTRUKTORA KOPIUJĄCEGO I OPERATORA PRZYPISANIA ===");
            LiczbaCalkowita a = new LiczbaCalkowita(12345);
            LiczbaCalkowita b = new LiczbaCalkowita(a);
            Console.WriteLine($"[kopia] a = {a}, b(a) = {b}");

            LiczbaCalkowita c = new LiczbaCalkowita(-1);
            c.Przypisz(a);
            Console.WriteLine($"[przypisanie] c = a -> c = {c}");

            Console.WriteLine("\n=== TESTY DODAWANIA ===");
            Console.WriteLine($"{new LiczbaCalkowita(123)} + {new LiczbaCalkowita(877)} = {new LiczbaCalkowita(123) + new LiczbaCalkowita(877)}");
            Console.WriteLine($"{new LiczbaCalkowita(-500)} + {new LiczbaCalkowita(300)} = {new LiczbaCalkowita(-500) + new LiczbaCalkowita(300)}");
            Console.WriteLine($"{new LiczbaCalkowita(500)} + {new LiczbaCalkowita(-300)} = {new LiczbaCalkowita(500) + new LiczbaCalkowita(-300)}");
            Console.WriteLine($"{new LiczbaCalkowita(-500)} + {new LiczbaCalkowita(-300)} = {new LiczbaCalkowita(-500) + new LiczbaCalkowita(-300)}");
            Console.WriteLine($"{new LiczbaCalkowita("999999999999999999")} + {new LiczbaCalkowita(1)} = {new LiczbaCalkowita("999999999999999999") + new LiczbaCalkowita(1)}");
            Console.WriteLine($"{new LiczbaCalkowita(100)} + {new LiczbaCalkowita(-100)} = {new LiczbaCalkowita(100) + new LiczbaCalkowita(-100)}");
        }
    }
}
