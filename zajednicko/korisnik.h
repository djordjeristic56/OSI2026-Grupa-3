#pragma once
#include <string>
#include "enumi.h"

// Zajednicko za zaposlene i kandidate. Apstraktna, jer ulogu odredjuje izvedena klasa
class Korisnik
{
private:
    int id;
    std::string ime;
    std::string prezime;
    std::string korisnickoIme;
    bool aktivan;              // false ako je nalog deaktiviran
    bool pocetnaLozinka;       // true dok korisnik ne promijeni pocetnu lozinku
    std::string lozinka;       // sifrovana

protected:
    Korisnik(int id, const std::string &ime, const std::string &prezime,
             const std::string &korisnickoIme, bool aktivan, bool pocetnaLozinka,
             const std::string &lozinka);

public:
    virtual ~Korisnik() = default;

    int getId() const { return id; }
    const std::string &getIme() const { return ime; }
    const std::string &getPrezime() const { return prezime; }
    const std::string &getKorisnickoIme() const { return korisnickoIme; }
    bool getAktivan() const { return aktivan; }
    bool getPocetnaLozinka() const { return pocetnaLozinka; }
    const std::string &getLozinka() const { return lozinka; }

    virtual Uloga getUloga() const = 0;

    void setIme(const std::string &ime);
    void setPrezime(const std::string &prezime);
    void setKorisnickoIme(const std::string &korisnickoIme);
    void setAktivan(bool aktivan);
    void setPocetnaLozinka(bool pocetnaLozinka);
    void setLozinka(const std::string &lozinka);
};
