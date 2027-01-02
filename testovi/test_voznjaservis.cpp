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

// Cas 12.01.2027. u 10:00: kandidat 1, instruktor 2, vozilo 3
static VoznjaServis saCasom(StatusCasa status)
{
    CasVoznje cas(1, 1, 2, 3, Datum(12, 1, 2027), Vrijeme(10, 0), status, "", "");
    return VoznjaServis({cas});
}

static void testoviZauzetost()
{
    Datum datum(12, 1, 2027);
    Vrijeme deset(10, 0);

    VoznjaServis potvrdjen = saCasom(StatusCasa::Potvrdjen);
    provjeri("kandidat vec ima cas", !potvrdjen.kandidatSlobodan(1, datum, deset));
    provjeri("instruktor vec ima cas", !potvrdjen.instruktorSlobodan(2, datum, deset));
    provjeri("vozilo je zauzeto", !potvrdjen.voziloSlobodno(3, datum, deset));

    provjeri("drugi kandidat je slobodan", potvrdjen.kandidatSlobodan(2, datum, deset));
    provjeri("drugi instruktor je slobodan", potvrdjen.instruktorSlobodan(1, datum, deset));
    provjeri("drugo vozilo je slobodno", potvrdjen.voziloSlobodno(1, datum, deset));

    provjeri("sat ranije je slobodno", potvrdjen.instruktorSlobodan(2, datum, Vrijeme(9, 0)));
    provjeri("sat kasnije je slobodno", potvrdjen.instruktorSlobodan(2, datum, Vrijeme(11, 0)));
    provjeri("drugi dan je slobodno", potvrdjen.instruktorSlobodan(2, Datum(13, 1, 2027), deset));

    provjeri("zahtjev na cekanju zauzima termin",
             !saCasom(StatusCasa::NaCekanju).instruktorSlobodan(2, datum, deset));
    provjeri("odbijen ne zauzima termin", saCasom(StatusCasa::Odbijen).instruktorSlobodan(2, datum, deset));
    provjeri("povucen ne zauzima termin", saCasom(StatusCasa::Povucen).instruktorSlobodan(2, datum, deset));
    provjeri("istekao ne zauzima termin", saCasom(StatusCasa::Istekao).instruktorSlobodan(2, datum, deset));
    provjeri("otkazan ne zauzima termin", saCasom(StatusCasa::Otkazan).instruktorSlobodan(2, datum, deset));

    provjeri("bez casova su svi slobodni", VoznjaServis({}).kandidatSlobodan(1, datum, deset));
}

void testoviVoznjaServis()
{
    testoviTermin();
    testoviZauzetost();
}