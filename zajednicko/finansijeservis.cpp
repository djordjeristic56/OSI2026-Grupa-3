#include "finansijeservis.h"
#include <stdexcept>

Zaduzenje FinansijeServis::novoZaduzenje(int id, int kandidatId, VrstaZaduzenja vrsta, int iznos,
                                         const Datum &datumUpisa)
{
    if (iznos < 0)
        throw std::invalid_argument("Iznos nije ispravan.");

    return Zaduzenje(id, kandidatId, vrsta, iznos, iznos, datumUpisa, datumUpisa);
}

Zaduzenje FinansijeServis::planOdjednom(int id, int kandidatId, int iznos, const Datum &datumUpisa)
{
    return novoZaduzenje(id, kandidatId, VrstaZaduzenja::Obuka, iznos, datumUpisa);
}

std::vector<int> FinansijeServis::podijeliNaRate(int iznos, int brojRata)
{
    if (iznos < 0 || brojRata < 1)
        throw std::invalid_argument("Iznos ili broj rata nije ispravan.");

    int rata = iznos / brojRata;
    int ostatak = iznos % brojRata;

    std::vector<int> rate(brojRata, rata);
    rate.back() += ostatak;
    return rate;
}

std::vector<Zaduzenje> FinansijeServis::planNaRate(int prviId, int kandidatId, int iznos, int brojRata,
                                                   int maxBrojRata, const Datum &datumUpisa)
{
    if (brojRata < 2 || brojRata > maxBrojRata)
        throw std::invalid_argument("Broj rata nije ispravan.");

    std::vector<Zaduzenje> plan;
    int id = prviId;
    Datum dospijece = datumUpisa;
    for (int rata : podijeliNaRate(iznos, brojRata))
    {
        plan.push_back(Zaduzenje(id, kandidatId, VrstaZaduzenja::Obuka, rata, rata, datumUpisa, dospijece));
        id++;
        dospijece = dospijece.dodajDane(30);
    }
    return plan;
}

StatusZaduzenja FinansijeServis::status(const Zaduzenje &zaduzenje)
{
    if (zaduzenje.getPreostalo() == 0)
        return StatusZaduzenja::Placeno;
    if (zaduzenje.getPreostalo() == zaduzenje.getIznos())
        return StatusZaduzenja::Neplaceno;
    return StatusZaduzenja::DjelimicnoPlaceno;
}

int FinansijeServis::ukupanDug(const std::vector<Zaduzenje> &zaduzenja, int kandidatId)
{
    int dug = 0;
    for (const Zaduzenje &zaduzenje : zaduzenja)
    {
        if (zaduzenje.getKandidatId() == kandidatId)
            dug += zaduzenje.getPreostalo();
    }
    return dug;
}

int FinansijeServis::dospjeliDug(const std::vector<Zaduzenje> &zaduzenja, int kandidatId, const Datum &danas)
{
    int dug = 0;
    for (const Zaduzenje &zaduzenje : zaduzenja)
    {
        if (zaduzenje.getKandidatId() == kandidatId && zaduzenje.getDatumDospijeca() <= danas)
            dug += zaduzenje.getPreostalo();
    }
    return dug;
}
