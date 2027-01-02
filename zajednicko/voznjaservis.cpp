#include "voznjaservis.h"

static const int NEDJELJA = 7;
static const int TRAJANJE_CASA = 60; // minuta

static int uMinute(const Vrijeme &vrijeme)
{
    return vrijeme.getSat() * 60 + vrijeme.getMinut();
}

// Da li cas zauzima trazeni termin. Odbijeni, povuceni, istekli i otkazani casovi ga ne zauzimaju
static bool zauzima(const CasVoznje &cas, const Datum &datum, const Vrijeme &pocetak)
{
    if (cas.getStatus() != StatusCasa::NaCekanju && cas.getStatus() != StatusCasa::Potvrdjen)
        return false;
    return Vrijeme::preklapajuSe(cas.getDatum(), cas.getVrijemePocetka(), 1, datum, pocetak, 1);
}

VoznjaServis::VoznjaServis(const std::vector<CasVoznje> &casovi) : casovi(casovi)
{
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

bool VoznjaServis::kandidatSlobodan(int kandidatId, const Datum &datum, const Vrijeme &pocetak) const
{
    for (const CasVoznje &cas : casovi)
    {
        if (cas.getKandidatId() == kandidatId && zauzima(cas, datum, pocetak))
            return false;
    }
    return true;
}

bool VoznjaServis::instruktorSlobodan(int instruktorId, const Datum &datum, const Vrijeme &pocetak) const
{
    for (const CasVoznje &cas : casovi)
    {
        if (cas.getInstruktorId() == instruktorId && zauzima(cas, datum, pocetak))
            return false;
    }
    return true;
}

bool VoznjaServis::voziloSlobodno(int voziloId, const Datum &datum, const Vrijeme &pocetak) const
{
    for (const CasVoznje &cas : casovi)
    {
        if (cas.getVoziloId() == voziloId && zauzima(cas, datum, pocetak))
            return false;
    }
    return true;
}