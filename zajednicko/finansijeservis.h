#pragma once
#include <string>
#include <vector>
#include "enumi.h"
#include "zaduzenje.h"

// Pravila za zaduzenja, rate i dug. Svi iznosi su u feninzima
class FinansijeServis
{
public:
    // Novo zaduzenje koje nije rata: obuka odjednom, dodatni cas ili taksa.
    // Dospijeva na dan upisa (FZ-08), a preostalo je jednako iznosu jer jos nista nije placeno
    static Zaduzenje novoZaduzenje(int id, int kandidatId, VrstaZaduzenja vrsta, int iznos,
                                   const std::string &datumUpisa);

    // Placanje obuke odjednom: cijeli iznos dospijeva na dan upisa
    static Zaduzenje planOdjednom(int id, int kandidatId, int iznos, const std::string &datumUpisa);

    // Dijeli iznos na rate. Ostatak pri dijeljenju ide na zadnju ratu
    static std::vector<int> podijeliNaRate(int iznos, int brojRata);

    // Status se ne cuva u fajlu, nego se racuna iz preostalog iznosa
    static StatusZaduzenja status(const Zaduzenje &zaduzenje);

    // Zbir preostalih iznosa za jednog kandidata
    static int ukupanDug(const std::vector<Zaduzenje> &zaduzenja, int kandidatId);
};
