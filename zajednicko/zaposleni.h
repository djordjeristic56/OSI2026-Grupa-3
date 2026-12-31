#pragma once
#include <string>
#include <vector>
#include "korisnik.h"

// Jedan red u nalozi.csv. Apstraktna, pravi se jedna od cetiri klase ispod
class Zaposleni : public Korisnik
{
protected:
    Zaposleni(int id, const std::string &ime, const std::string &prezime,
              const std::string &korisnickoIme, bool aktivan, bool pocetnaLozinka,
              const std::string &lozinka);
};

class Administrator : public Zaposleni
{
public:
    Administrator(int id, const std::string &ime, const std::string &prezime,
                  const std::string &korisnickoIme, bool aktivan, bool pocetnaLozinka,
                  const std::string &lozinka);

    Uloga getUloga() const override { return Uloga::Administrator; }
};

class Referent : public Zaposleni
{
public:
    Referent(int id, const std::string &ime, const std::string &prezime,
             const std::string &korisnickoIme, bool aktivan, bool pocetnaLozinka,
             const std::string &lozinka);

    Uloga getUloga() const override { return Uloga::Referent; }
};

class Instruktor : public Zaposleni
{
private:
    std::vector<Kategorija> kategorije; // jedna ili vise
    int voziloId;                       // zaduzeno vozilo

public:
    Instruktor(int id, const std::string &ime, const std::string &prezime,
               const std::string &korisnickoIme, const std::vector<Kategorija> &kategorije,
               int voziloId, bool aktivan, bool pocetnaLozinka, const std::string &lozinka);

    const std::vector<Kategorija> &getKategorije() const { return kategorije; }
    int getVoziloId() const { return voziloId; }

    Uloga getUloga() const override { return Uloga::Instruktor; }

    void setKategorije(const std::vector<Kategorija> &kategorije);
    void setVoziloId(int voziloId);
};

class InstruktorPrvePomoci : public Zaposleni
{
public:
    InstruktorPrvePomoci(int id, const std::string &ime, const std::string &prezime,
                         const std::string &korisnickoIme, bool aktivan, bool pocetnaLozinka,
                         const std::string &lozinka);

    Uloga getUloga() const override { return Uloga::InstruktorPrvePomoci; }
};
