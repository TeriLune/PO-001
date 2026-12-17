using System;
using System.Collections.Generic;
using System.IO;
using System.Text;

namespace Lista0
{
    public class WyjatekLiczbyCalkowitej : FormatException
    {
        public WyjatekLiczbyCalkowitej(string komunikat) : base(komunikat) { }
    }

    public class PustyNapisWyjatek : WyjatekLiczbyCalkowitej
    {
        public PustyNapisWyjatek()
            : base("Napis reprezentujący liczbę nie może być pusty.") { }
    }

    public class BrakCyfrWyjatek : WyjatekLiczbyCalkowitej
    {
        public BrakCyfrWyjatek(string napis)
            : base($"Napis \"{napis}\" zawiera sam znak bez cyfr.") { }
    }

    public class NiedozwolonyZnakWyjatek : WyjatekLiczbyCalkowitej
    {
        public char Znak { get; }
        public int Pozycja { get; }

        public NiedozwolonyZnakWyjatek(char znak, int pozycja)
            : base($"Napis zawiera niedozwolony znak '{znak}' na pozycji {pozycja}.")
        {
            Znak = znak;
            Pozycja = pozycja;
        }
    }

    // Specyfikacja niezmienności:
    // - C# nie posiada odpowiednika metod "const" z C++, dlatego niezmienność jest wyrażana
    //   przez nietworzenie przypisań do pól wewnątrz metod, które nie powinny modyfikować stanu
    //   (np. ToString(), Wypisz(), operator +) oraz przez pole readonly dla referencji cyfry
    //   (sama referencja na listę nie może zostać zamieniona na inną po konstrukcji).
    // - Parametry typu LiczbaCalkowita przekazywane do Przypisz() i operator+ nie są modyfikowane
    //   przez te metody - jedynie odczytywane.
    public class LiczbaCalkowita
    {
        protected const int Podstawa = 10000;
        protected const int DlugoscBloku = 4;

        protected readonly List<int> cyfry;
        protected bool ujemna;

        public LiczbaCalkowita(int n = 0)
        {
            cyfry = new List<int>();
            ujemna = n < 0;

            if (n == 0)
            {
                cyfry.Add(0);
                return;
            }

            while (n != 0)
            {
                cyfry.Add(Math.Abs(n % Podstawa));
                n /= Podstawa;
            }
        }

        public LiczbaCalkowita(string napis)
        {
            if (napis is null)
            {
                throw new ArgumentNullException(nameof(napis), "Napis nie może mieć wartości null.");
            }

            if (napis.Length == 0)
            {
                throw new PustyNapisWyjatek();
            }

            cyfry = new List<int>();
            ujemna = false;

            int start = 0;
            if (napis[0] == '-')
            {
                ujemna = true;
                start = 1;
            }
            else if (napis[0] == '+')
            {
                start = 1;
            }

            if (start == napis.Length)
            {
                throw new BrakCyfrWyjatek(napis);
            }

            for (int i = start; i < napis.Length; i++)
            {
                if (!char.IsDigit(napis[i]))
                {
                    throw new NiedozwolonyZnakWyjatek(napis[i], i);
                }
            }

            for (int i = napis.Length; i > start; i -= DlugoscBloku)
            {
                int poczatekBloku = Math.Max(start, i - DlugoscBloku);
                int dlugosc = i - poczatekBloku;
                int wartoscBloku = int.Parse(napis.Substring(poczatekBloku, dlugosc));
                cyfry.Add(wartoscBloku);
            }

            Normalizuj();
        }

        public LiczbaCalkowita(LiczbaCalkowita inna)
        {
            if (inna is null)
            {
                throw new ArgumentNullException(nameof(inna));
            }

            cyfry = new List<int>(inna.cyfry);
            ujemna = inna.ujemna;
        }

        // C# nie pozwala przeciążyć operatora "=" (przypisanie referencji kopiuje tylko wskazanie
        // na obiekt). Ta metoda jest odpowiednikiem operatora przypisania z C++ - nadpisuje stan
        // bieżącego obiektu stanem obiektu "inna", wykonując głęboką kopię.
        public LiczbaCalkowita Przypisz(LiczbaCalkowita inna)
        {
            if (inna is null)
            {
                throw new ArgumentNullException(nameof(inna));
            }

            if (!ReferenceEquals(this, inna))
            {
                cyfry.Clear();
                cyfry.AddRange(inna.cyfry);
                ujemna = inna.ujemna;
            }

            return this;
        }

        private static int PorownajModul(List<int> a, List<int> b)
        {
            if (a.Count != b.Count)
            {
                return a.Count < b.Count ? -1 : 1;
            }

            for (int i = a.Count - 1; i >= 0; i--)
            {
                if (a[i] != b[i])
                {
                    return a[i] < b[i] ? -1 : 1;
                }
            }

            return 0;
        }

        private static List<int> DodajModul(List<int> a, List<int> b)
        {
            List<int> wynik = new List<int>();
            int przeniesienie = 0;
            int n = Math.Max(a.Count, b.Count);

            for (int i = 0; i < n || przeniesienie != 0; i++)
            {
                int suma = przeniesienie;
                if (i < a.Count) suma += a[i];
                if (i < b.Count) suma += b[i];
                wynik.Add(suma % Podstawa);
                przeniesienie = suma / Podstawa;
            }

            return wynik;
        }

        private static List<int> OdejmijModul(List<int> a, List<int> b)
        {
            List<int> wynik = new List<int>();
            int pozyczka = 0;

            for (int i = 0; i < a.Count; i++)
            {
                int roznica = a[i] - pozyczka - (i < b.Count ? b[i] : 0);
                if (roznica < 0)
                {
                    roznica += Podstawa;
                    pozyczka = 1;
                }
                else
                {
                    pozyczka = 0;
                }

                wynik.Add(roznica);
            }

            return wynik;
        }

        public static LiczbaCalkowita operator +(LiczbaCalkowita a, LiczbaCalkowita b)
        {
            if (a is null) throw new ArgumentNullException(nameof(a));
            if (b is null) throw new ArgumentNullException(nameof(b));

            LiczbaCalkowita wynik = new LiczbaCalkowita(0);

            if (a.ujemna == b.ujemna)
            {
                wynik.cyfry.Clear();
                wynik.cyfry.AddRange(DodajModul(a.cyfry, b.cyfry));
                wynik.ujemna = a.ujemna;
            }
            else
            {
                int porownanie = PorownajModul(a.cyfry, b.cyfry);
                wynik.cyfry.Clear();
                if (porownanie == 0)
                {
                    wynik.cyfry.Add(0);
                    wynik.ujemna = false;
                }
                else if (porownanie > 0)
                {
                    wynik.cyfry.AddRange(OdejmijModul(a.cyfry, b.cyfry));
                    wynik.ujemna = a.ujemna;
                }
                else
                {
                    wynik.cyfry.AddRange(OdejmijModul(b.cyfry, a.cyfry));
                    wynik.ujemna = b.ujemna;
                }
            }

            wynik.Normalizuj();
            return wynik;
        }

        protected void Normalizuj()
        {
            while (cyfry.Count > 1 && cyfry[cyfry.Count - 1] == 0)
            {
                cyfry.RemoveAt(cyfry.Count - 1);
            }

            if (cyfry.Count == 1 && cyfry[0] == 0)
            {
                ujemna = false;
            }
        }

        public void Wypisz(TextWriter? wyjscie = null)
        {
            wyjscie ??= Console.Out;
            wyjscie.Write(this.ToString());
        }

        public override string ToString()
        {
            if (cyfry == null || cyfry.Count == 0)
            {
                throw new InvalidOperationException("Nieprawidłowy stan obiektu: brak cyfr do wypisania.");
            }

            StringBuilder sb = new StringBuilder();
            if (ujemna)
            {
                sb.Append('-');
            }

            sb.Append(cyfry[cyfry.Count - 1]);

            for (int i = cyfry.Count - 2; i >= 0; i--)
            {
                sb.Append(cyfry[i].ToString($"D{DlugoscBloku}"));
            }

            return sb.ToString();
        }
    }
}
