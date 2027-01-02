#include "voznjaservis.h"

static const int NEDJELJA = 7;
static const int TRAJANJE_CASA = 60; // minuta

static int uMinute(const Vrijeme &vrijeme)
{
    return vrijeme.getSat() * 60 + vrijeme.getMinut();
}

std::string VoznjaServis::provjeriTermin(const Datum &datum, const Vrijeme &pocetak,
                                         const Konfiguracija &konfiguracija)
{
    if (pocetak.getMinut() != 0)
        return "Čas mora početi na pun sat.";
    if (datum.danUSedmici() == NEDJELJA)
        return "Časovi vožnje se ne održavaju nedjeljom.";

    // Cas se mora i zavrsiti u radnom vremenu
    Vrijeme pocetakRada = konfiguracija.getVrijeme(Parametar::POCETAK_RADA);
    Vrijeme krajRada = konfiguracija.getVrijeme(Parametar::KRAJ_RADA);
    if (pocetak < pocetakRada || uMinute(pocetak) + TRAJANJE_CASA > uMinute(krajRada))
        return "Čas mora biti u radnom vremenu, od " + pocetakRada.uTekst() + " do " + krajRada.uTekst() + ".";

    Datum danas;
    Vrijeme sada;
    Vrijeme::trenutno(danas, sada);
    if (datum < danas || (datum == danas && pocetak <= sada))
        return "Termin mora biti u budućnosti.";

    return "";
}