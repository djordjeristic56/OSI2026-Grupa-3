#include "grupa.h"

Grupa::Grupa(int id, const std::string &naziv, Kategorija kategorija,
             const std::vector<int> &kandidati)
    : id(id), naziv(naziv), kategorija(kategorija), kandidati(kandidati)
{
}

void Grupa::setNaziv(const std::string &naziv)
{
    this->naziv = naziv;
}

void Grupa::setKandidati(const std::vector<int> &kandidati)
{
    this->kandidati = kandidati;
}
