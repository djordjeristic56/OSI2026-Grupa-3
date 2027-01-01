#pragma once
#include <optional>
#include <string>
#include "korisnik.h"
#include "datum.h"
#include "enumi.h"

// Jedan red u kandidati.csv: kandidat i njegov nalog
class Kandidat : public Korisnik
{
private:
    std::string jmbg;                  // 13 cifara
    Datum datumRodjenja;
    std::string telefon;
    std::string adresa;
    Kategorija kategorija;
    int instruktorId;
    Datum datumUpisa;
    StatusKandidata status;
    int preostaliDodatniCasovi;        // casovi iz UC-17 koje jos mora odvesti
    std::optional<Datum> datumSpreman; // nema vrijednost ako nije oznacen kao spreman
    int spremanInstruktorId;           // ko ga je oznacio, 0 ako nije oznacen

public:
    Kandidat(int id, const std::string &ime, const std::string &prezime, const std::string &jmbg,
             const Datum &datumRodjenja, const std::string &telefon,
             const std::string &adresa, Kategorija kategorija, int instruktorId,
             const Datum &datumUpisa, StatusKandidata status, int preostaliDodatniCasovi,
             const std::optional<Datum> &datumSpreman, int spremanInstruktorId,
             const std::string &korisnickoIme, bool aktivan, bool pocetnaLozinka,
             const std::string &lozinka);

    const std::string &getJmbg() const { return jmbg; }
    const Datum &getDatumRodjenja() const { return datumRodjenja; }
    const std::string &getTelefon() const { return telefon; }
    const std::string &getAdresa() const { return adresa; }
    Kategorija getKategorija() const { return kategorija; }
    int getInstruktorId() const { return instruktorId; }
    const Datum &getDatumUpisa() const { return datumUpisa; }
    StatusKandidata getStatus() const { return status; }
    int getPreostaliDodatniCasovi() const { return preostaliDodatniCasovi; }
    const std::optional<Datum> &getDatumSpreman() const { return datumSpreman; }
    int getSpremanInstruktorId() const { return spremanInstruktorId; }

    Uloga getUloga() const override { return Uloga::Kandidat; }

    void setJmbg(const std::string &jmbg);
    void setDatumRodjenja(const Datum &datumRodjenja);
    void setTelefon(const std::string &telefon);
    void setAdresa(const std::string &adresa);
    void setInstruktorId(int instruktorId);
    void setStatus(StatusKandidata status);
    void setPreostaliDodatniCasovi(int preostaliDodatniCasovi);
    void setDatumSpreman(const std::optional<Datum> &datumSpreman);
    void setSpremanInstruktorId(int spremanInstruktorId);
};
