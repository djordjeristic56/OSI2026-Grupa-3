#include "pitanjeservis.h"
#include "csvfajl.h"
#include <algorithm>
#include <stdexcept>

static bool prazan(const std::string &tekst)
{
    return tekst.find_first_not_of(' ') == std::string::npos;
}

PitanjeServis::PitanjeServis(const std::vector<Pitanje> &pitanja) : pitanja(pitanja)
{
}

int PitanjeServis::novaOznaka() const
{
    int najveca = 0;
    for (const Pitanje &pitanje : pitanja)
        najveca = std::max(najveca, pitanje.getId());
    return najveca + 1;
}

int PitanjeServis::pozicija(int id) const
{
    for (std::size_t i = 0; i < pitanja.size(); i++)
    {
        if (pitanja[i].getId() == id)
            return static_cast<int>(i);
    }
    return -1;
}

int PitanjeServis::pozicijaAktivnog(int id) const
{
    int mjesto = pozicija(id);
    if (mjesto == -1)
        throw std::invalid_argument("Pitanje s tom oznakom ne postoji.");
    if (!pitanja[mjesto].getAktivno())
        throw std::invalid_argument("Pitanje je već deaktivirano.");
    return mjesto;
}

std::string PitanjeServis::provjeri(const std::string &oblast, const std::string &tekst,
                                    const std::vector<std::string> &odgovori, int tacanOdgovor, int bodovi)
{
    if (prazan(oblast))
        return "Oblast ne smije biti prazna.";
    if (prazan(tekst))
        return "Tekst pitanja ne smije biti prazan.";
    if (odgovori.size() < 2 || odgovori.size() > 4)
        return "Pitanje mora imati od 2 do 4 odgovora.";

    bool dozvoljeno = CsvFajl::dozvoljenTekst(oblast) && CsvFajl::dozvoljenTekst(tekst);
    for (const std::string &odgovor : odgovori)
    {
        if (prazan(odgovor))
            return "Odgovor ne smije biti prazan.";
        dozvoljeno = dozvoljeno && CsvFajl::dozvoljenTekst(odgovor);
    }
    if (!dozvoljeno)
        return "Tekst ne smije sadržati znak ; ni novi red.";

    if (tacanOdgovor < 1 || tacanOdgovor > static_cast<int>(odgovori.size()))
        return "Tačan odgovor mora biti jedan od ponuđenih.";
    if (bodovi < 1 || bodovi > 5)
        return "Broj bodova mora biti od 1 do 5.";
    return "";
}

std::vector<std::string> PitanjeServis::oblasti() const
{
    std::vector<std::string> sve;
    for (const Pitanje &pitanje : pitanja)
    {
        if (std::find(sve.begin(), sve.end(), pitanje.getOblast()) == sve.end())
            sve.push_back(pitanje.getOblast());
    }
    return sve;
}

std::vector<Pitanje> PitanjeServis::pitanjaOblasti(const std::string &oblast) const
{
    std::vector<Pitanje> izabrana;
    for (const Pitanje &pitanje : pitanja)
    {
        if (pitanje.getOblast() == oblast)
            izabrana.push_back(pitanje);
    }
    return izabrana;
}

bool PitanjeServis::postoji(int id) const
{
    return pozicija(id) != -1;
}

Pitanje PitanjeServis::nadji(int id) const
{
    int mjesto = pozicija(id);
    if (mjesto == -1)
        throw std::invalid_argument("Pitanje s tom oznakom ne postoji.");
    return pitanja[mjesto];
}

int PitanjeServis::dodaj(const std::string &oblast, const std::string &tekst,
                         const std::vector<std::string> &odgovori, int tacanOdgovor, int bodovi)
{
    std::string greska = provjeri(oblast, tekst, odgovori, tacanOdgovor, bodovi);
    if (!greska.empty())
        throw std::invalid_argument(greska);

    int id = novaOznaka();
    pitanja.push_back(Pitanje(id, oblast, tekst, odgovori, tacanOdgovor, bodovi, true));
    return id;
}

int PitanjeServis::izmijeni(int id, const std::string &oblast, const std::string &tekst,
                            const std::vector<std::string> &odgovori, int tacanOdgovor, int bodovi)
{
    int staro = pozicijaAktivnog(id);
    int noviId = dodaj(oblast, tekst, odgovori, tacanOdgovor, bodovi); // ako baci gresku, staro ostaje aktivno
    pitanja[staro].setAktivno(false);
    return noviId;
}

void PitanjeServis::deaktiviraj(int id)
{
    pitanja[pozicijaAktivnog(id)].setAktivno(false);
}
