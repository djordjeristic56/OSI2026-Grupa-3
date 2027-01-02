#include "voznjaservis.h"
#include <algorithm>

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

static bool uGrupi(int kandidatId, int grupaId, const std::vector<Grupa> &grupe)
{
    for (const Grupa &grupa : grupe)
    {
        const std::vector<int> &kandidati = grupa.getKandidati();
        if (grupa.getId() == grupaId)
            return std::find(kandidati.begin(), kandidati.end(), kandidatId) != kandidati.end();
    }
    return false;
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

bool VoznjaServis::imaNastavu(int kandidatId, const Datum &datum, const Vrijeme &pocetak,
                              const std::vector<Grupa> &grupe,
                              const std::vector<std::shared_ptr<TerminNastave>> &termini)
{
    for (const std::shared_ptr<TerminNastave> &termin : termini)
    {
        if (uGrupi(kandidatId, termin->getGrupaId(), grupe)
            && Vrijeme::preklapajuSe(termin->getDatum(), termin->getVrijemePocetka(), termin->getBrojCasova(),
                                     datum, pocetak, 1))
            return true;
    }
    return false;
}

bool VoznjaServis::voziloIspravno(const Vozilo &vozilo, Kategorija kategorija, const Datum &datum,
                                  const std::vector<ServisVozila> &servisi)
{
    if (vozilo.getKategorija() != kategorija || vozilo.getIstekRegistracije() < datum)
        return false;

    // Dok je vozilo na servisu, datum zavrsetka nije upisan
    for (const ServisVozila &servis : servisi)
    {
        if (servis.getVoziloId() == vozilo.getId() && !servis.getDatumZavrsetka().has_value())
            return false;
    }
    return true;
}