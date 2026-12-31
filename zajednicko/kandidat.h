#pragma once
#include <string>
#include "korisnik.h"
#include "enumi.h"

// Jedan red u kandidati.csv: kandidat i njegov nalog
class Kandidat : public Korisnik
{
private:
    std::string jmbg;           // 13 cifara
    std::string datumRodjenja;
    std::string telefon;
    std::string adresa;
    Kategorija kategorija;
    int instruktorId;
    std::string datumUpisa;
    StatusKandidata status;
    int preostaliDodatniCasovi; // casovi iz UC-17 koje jos mora odvesti
    std::string datumSpreman;   // prazno ako nije oznacen kao spreman
    int spremanInstruktorId;    // ko ga je oznacio, 0 ako nije oznacen

public:
    Kandidat(int id, const std::string &ime, const std::string &prezime, const std::string &jmbg,
             const std::string &datumRodjenja, const std::string &telefon,
             const std::string &adresa, Kategorija kategorija, int instruktorId,
             const std::string &datumUpisa, StatusKandidata status, int preostaliDodatniCasovi,
             const std::string &datumSpreman, int spremanInstruktorId,
             const std::string &korisnickoIme, bool aktivan, bool pocetnaLozinka,
             const std::string &lozinka);

    const std::string &getJmbg() const { return jmbg; }
    const std::string &getDatumRodjenja() const { return datumRodjenja; }
    const std::string &getTelefon() const { return telefon; }
    const std::string &getAdresa() const { return adresa; }
    Kategorija getKategorija() const { return kategorija; }
    int getInstruktorId() const { return instruktorId; }
    const std::string &getDatumUpisa() const { return datumUpisa; }
    StatusKandidata getStatus() const { return status; }
    int getPreostaliDodatniCasovi() const { return preostaliDodatniCasovi; }
    const std::string &getDatumSpreman() const { return datumSpreman; }
    int getSpremanInstruktorId() const { return spremanInstruktorId; }

    Uloga getUloga() const override { return Uloga::Kandidat; }

    void setJmbg(const std::string &jmbg);
    void setDatumRodjenja(const std::string &datumRodjenja);
    void setTelefon(const std::string &telefon);
    void setAdresa(const std::string &adresa);
    void setInstruktorId(int instruktorId);
    void setStatus(StatusKandidata status);
    void setPreostaliDodatniCasovi(int preostaliDodatniCasovi);
    void setDatumSpreman(const std::string &datumSpreman);
    void setSpremanInstruktorId(int spremanInstruktorId);
};
