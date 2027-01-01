#include "kandidat.h"

Kandidat::Kandidat(int id, const std::string &ime, const std::string &prezime,
                   const std::string &jmbg, const Datum &datumRodjenja,
                   const std::string &telefon, const std::string &adresa, Kategorija kategorija,
                   int instruktorId, const Datum &datumUpisa, StatusKandidata status,
                   int preostaliDodatniCasovi, const std::optional<Datum> &datumSpreman,
                   int spremanInstruktorId, const std::string &korisnickoIme, bool aktivan,
                   bool pocetnaLozinka, const std::string &lozinka)
    : Korisnik(id, ime, prezime, korisnickoIme, aktivan, pocetnaLozinka, lozinka), jmbg(jmbg),
      datumRodjenja(datumRodjenja), telefon(telefon), adresa(adresa), kategorija(kategorija),
      instruktorId(instruktorId), datumUpisa(datumUpisa), status(status),
      preostaliDodatniCasovi(preostaliDodatniCasovi), datumSpreman(datumSpreman),
      spremanInstruktorId(spremanInstruktorId)
{
}

void Kandidat::setJmbg(const std::string &jmbg)
{
    this->jmbg = jmbg;
}

void Kandidat::setDatumRodjenja(const Datum &datumRodjenja)
{
    this->datumRodjenja = datumRodjenja;
}

void Kandidat::setTelefon(const std::string &telefon)
{
    this->telefon = telefon;
}

void Kandidat::setAdresa(const std::string &adresa)
{
    this->adresa = adresa;
}

void Kandidat::setInstruktorId(int instruktorId)
{
    this->instruktorId = instruktorId;
}

void Kandidat::setStatus(StatusKandidata status)
{
    this->status = status;
}

void Kandidat::setPreostaliDodatniCasovi(int preostaliDodatniCasovi)
{
    this->preostaliDodatniCasovi = preostaliDodatniCasovi;
}

void Kandidat::setDatumSpreman(const std::optional<Datum> &datumSpreman)
{
    this->datumSpreman = datumSpreman;
}

void Kandidat::setSpremanInstruktorId(int spremanInstruktorId)
{
    this->spremanInstruktorId = spremanInstruktorId;
}
