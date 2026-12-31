#include "korisnik.h"

Korisnik::Korisnik(int id, const std::string &ime, const std::string &prezime,
                   const std::string &korisnickoIme, bool aktivan, bool pocetnaLozinka,
                   const std::string &lozinka)
    : id(id), ime(ime), prezime(prezime), korisnickoIme(korisnickoIme), aktivan(aktivan),
      pocetnaLozinka(pocetnaLozinka), lozinka(lozinka)
{
}

void Korisnik::setIme(const std::string &ime)
{
    this->ime = ime;
}

void Korisnik::setPrezime(const std::string &prezime)
{
    this->prezime = prezime;
}

void Korisnik::setKorisnickoIme(const std::string &korisnickoIme)
{
    this->korisnickoIme = korisnickoIme;
}

void Korisnik::setAktivan(bool aktivan)
{
    this->aktivan = aktivan;
}

void Korisnik::setPocetnaLozinka(bool pocetnaLozinka)
{
    this->pocetnaLozinka = pocetnaLozinka;
}

void Korisnik::setLozinka(const std::string &lozinka)
{
    this->lozinka = lozinka;
}
