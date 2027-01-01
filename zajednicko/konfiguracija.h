#pragma once
#include <string>
#include <vector>
#include "enumi.h"
#include "vrijeme.h"

// Nazivi i redoslijed su isti kao u fajlu konfiguracija.txt
enum class Parametar
{
    CIJENA_OBUKE_A,
    CIJENA_OBUKE_B,
    CIJENA_OBUKE_C,
    CIJENA_OBUKE_D,
    CIJENA_DODATNOG_CASA,
    MAX_BROJ_RATA,
    MIN_CASOVA_TEORIJE,
    MIN_CASOVA_PRVE_POMOCI,
    MIN_CASOVA_VOZNJE,
    BROJ_PITANJA_TESTA,
    PRAG_PROLAZNOSTI,
    DANI_DO_PONOVNE_PRIJAVE,
    TAKSA_PONOVNI_IZLAZAK,
    POCETAK_RADA,
    KRAJ_RADA
};

// Parametri sistema. Cijene i taksa su u feninzima, a prag je u procentima
class Konfiguracija
{
private:
    std::vector<std::string> vrijednosti; // zapisane kao u fajlu, istim redom kao u enumu Parametar

    bool pocetakPrijeKraja() const;

public:
    Konfiguracija(); // pocetne vrijednosti

    // Ako fajl ne postoji, pravi ga s pocetnim vrijednostima. Ako je ostecen, baca std::runtime_error i ne mijenja ga
    static Konfiguracija ucitaj(const std::string &putanja = "podaci/konfiguracija.txt");
    void sacuvaj(const std::string &putanja = "podaci/konfiguracija.txt") const;

    int getBroj(Parametar parametar) const;         // baca std::invalid_argument za POCETAK_RADA i KRAJ_RADA
    Vrijeme getVrijeme(Parametar parametar) const;  // samo za POCETAK_RADA i KRAJ_RADA, inace baca std::invalid_argument
    std::string getTekst(Parametar parametar) const; // vrijednost kako pise u fajlu
    int cijenaObuke(Kategorija kategorija) const;

    static std::string naziv(Parametar parametar);

    // Prima zapis kao u fajlu. Ako nije ispravan, vraca false i nista ne mijenja. U fajl upisuje tek sacuvaj
    bool postavi(Parametar parametar, const std::string &vrijednost);
};
