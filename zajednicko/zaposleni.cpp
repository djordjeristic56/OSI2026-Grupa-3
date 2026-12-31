#include "zaposleni.h"

Zaposleni::Zaposleni(int id, const std::string &ime, const std::string &prezime,
                     const std::string &korisnickoIme, bool aktivan, bool pocetnaLozinka,
                     const std::string &lozinka)
    : Korisnik(id, ime, prezime, korisnickoIme, aktivan, pocetnaLozinka, lozinka)
{
}

Administrator::Administrator(int id, const std::string &ime, const std::string &prezime,
                             const std::string &korisnickoIme, bool aktivan, bool pocetnaLozinka,
                             const std::string &lozinka)
    : Zaposleni(id, ime, prezime, korisnickoIme, aktivan, pocetnaLozinka, lozinka)
{
}

Referent::Referent(int id, const std::string &ime, const std::string &prezime,
                   const std::string &korisnickoIme, bool aktivan, bool pocetnaLozinka,
                   const std::string &lozinka)
    : Zaposleni(id, ime, prezime, korisnickoIme, aktivan, pocetnaLozinka, lozinka)
{
}

Instruktor::Instruktor(int id, const std::string &ime, const std::string &prezime,
                       const std::string &korisnickoIme, const std::vector<Kategorija> &kategorije,
                       int voziloId, bool aktivan, bool pocetnaLozinka, const std::string &lozinka)
    : Zaposleni(id, ime, prezime, korisnickoIme, aktivan, pocetnaLozinka, lozinka),
      kategorije(kategorije), voziloId(voziloId)
{
}

void Instruktor::setKategorije(const std::vector<Kategorija> &kategorije)
{
    this->kategorije = kategorije;
}

void Instruktor::setVoziloId(int voziloId)
{
    this->voziloId = voziloId;
}

InstruktorPrvePomoci::InstruktorPrvePomoci(int id, const std::string &ime,
                                           const std::string &prezime,
                                           const std::string &korisnickoIme, bool aktivan,
                                           bool pocetnaLozinka, const std::string &lozinka)
    : Zaposleni(id, ime, prezime, korisnickoIme, aktivan, pocetnaLozinka, lozinka)
{
}
