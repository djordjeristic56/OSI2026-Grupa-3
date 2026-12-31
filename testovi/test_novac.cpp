#include "testovi.h"
#include "../zajednicko/novac.h"

void testoviNovac()
{
    // Ispis u KM s dvije decimale
    provjeriJednako("ispis 0", Novac(0).ispis(), "0,00 KM");
    provjeriJednako("ispis 5 feninga", Novac(5).ispis(), "0,05 KM");
    provjeriJednako("ispis 13333", Novac(13333).ispis(), "133,33 KM");
    provjeriJednako("ispis 80000", Novac(80000).ispis(), "800,00 KM");
    provjeriJednako("ispis 120000", Novac(120000).ispis(), "1.200,00 KM");
    provjeriJednako("ispis 123456789", Novac(123456789).ispis(), "1.234.567,89 KM");

    provjeriJednako("ispis 99999, bez tacke", Novac(99999).ispis(), "999,99 KM");
    provjeriJednako("ispis 100000, s tackom", Novac(100000).ispis(), "1.000,00 KM");

    // Minus se pise samo jednom, na pocetku
    provjeriJednako("ispis -5", Novac(-5).ispis(), "-0,05 KM");
    provjeriJednako("ispis -150", Novac(-150).ispis(), "-1,50 KM");
    provjeriJednako("ispis -120000", Novac(-120000).ispis(), "-1.200,00 KM");

    // Ispravan unos
    Novac iznos;
    provjeri("unos 250", Novac::izTeksta("250", iznos));
    provjeriJednako("250 je 25000 feninga", iznos.getFeninzi(), 25000);
    provjeri("unos 133,35", Novac::izTeksta("133,35", iznos));
    provjeriJednako("133,35 je 13335 feninga", iznos.getFeninzi(), 13335);
    provjeri("unos 0,05", Novac::izTeksta("0,05", iznos));
    provjeriJednako("0,05 je 5 feninga", iznos.getFeninzi(), 5);

    provjeri("unos 0", Novac::izTeksta("0", iznos));
    provjeriJednako("0 je 0 feninga", iznos.getFeninzi(), 0);
    provjeri("najveci unos", Novac::izTeksta("9999999,99", iznos));
    provjeriJednako("najveci unos u feninzima", iznos.getFeninzi(), 999999999);
    provjeri("ponovo unos 0,05", Novac::izTeksta("0,05", iznos));

    // Neispravan unos ne mijenja iznos
    provjeri("prazan unos", !Novac::izTeksta("", iznos));
    provjeri("negativan broj", !Novac::izTeksta("-50", iznos));
    provjeri("slova", !Novac::izTeksta("50 KM", iznos));
    provjeri("jedna decimala", !Novac::izTeksta("50,5", iznos));
    provjeri("tri decimale", !Novac::izTeksta("50,555", iznos));
    provjeri("bez decimala poslije zareza", !Novac::izTeksta("50,", iznos));
    provjeri("bez broja prije zareza", !Novac::izTeksta(",50", iznos));
    provjeri("dva zareza", !Novac::izTeksta("1,20,00", iznos));
    provjeri("tacka umjesto zareza", !Novac::izTeksta("50.00", iznos));
    provjeri("prevelik broj", !Novac::izTeksta("12345678", iznos));
    provjeri("razmak ispred", !Novac::izTeksta(" 250", iznos));
    provjeri("razmak iza", !Novac::izTeksta("250 ", iznos));
    provjeri("slova poslije zareza", !Novac::izTeksta("50,ab", iznos));
    provjeri("tacka za hiljade", !Novac::izTeksta("1.200,00", iznos));
    provjeriJednako("iznos je ostao isti", iznos.getFeninzi(), 5);
}
