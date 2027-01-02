#include "testovi.h"
#include "../zajednicko/voznjaservis.h"

static bool ispravan(const Datum &datum, const Vrijeme &pocetak, const Konfiguracija &konfiguracija)
{
    return VoznjaServis::provjeriTermin(datum, pocetak, konfiguracija).empty();
}

static void testoviTermin()
{
    Konfiguracija konfiguracija; // radno vrijeme od 08:00 do 20:00
    Datum ponedjeljak(11, 1, 2027);
    Datum subota(16, 1, 2027);
    Datum nedjelja(17, 1, 2027);
    Vrijeme::zadajTrenutno(ponedjeljak, Vrijeme(10, 0));

    provjeri("ispravan termin", ispravan(Datum(12, 1, 2027), Vrijeme(12, 0), konfiguracija));
    provjeri("subota je dozvoljena", ispravan(subota, Vrijeme(12, 0), konfiguracija));
    provjeriJednako("nedjelja nije dozvoljena",
                    VoznjaServis::provjeriTermin(nedjelja, Vrijeme(12, 0), konfiguracija),
                    "Časovi vožnje se ne održavaju nedjeljom.");
    provjeriJednako("cas pocinje na pun sat",
                    VoznjaServis::provjeriTermin(subota, Vrijeme(12, 30), konfiguracija),
                    "Čas mora početi na pun sat.");

    provjeri("prvi cas u danu", ispravan(subota, Vrijeme(8, 0), konfiguracija));
    provjeri("posljednji cas u danu", ispravan(subota, Vrijeme(19, 0), konfiguracija));
    provjeriJednako("prije radnog vremena",
                    VoznjaServis::provjeriTermin(subota, Vrijeme(7, 0), konfiguracija),
                    "Čas mora biti u radnom vremenu, od 08:00 do 20:00.");
    provjeri("cas se zavrsava poslije radnog vremena", !ispravan(subota, Vrijeme(20, 0), konfiguracija));

    provjeri("danas, kasnije", ispravan(ponedjeljak, Vrijeme(11, 0), konfiguracija));
    provjeriJednako("danas, upravo sada",
                    VoznjaServis::provjeriTermin(ponedjeljak, Vrijeme(10, 0), konfiguracija),
                    "Termin mora biti u budućnosti.");
    provjeri("danas, ranije", !ispravan(ponedjeljak, Vrijeme(9, 0), konfiguracija));
    provjeri("prethodni dan", !ispravan(Datum(9, 1, 2027), Vrijeme(12, 0), konfiguracija));

    Vrijeme::vratiStvarno();
}

void testoviVoznjaServis()
{
    testoviTermin();
}