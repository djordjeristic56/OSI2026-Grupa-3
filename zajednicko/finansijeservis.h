#pragma once
#include <vector>
#include "datum.h"
#include "enumi.h"
#include "zaduzenje.h"

// Pravila za zaduzenja, rate i dug. Svi iznosi su u feninzima
class FinansijeServis
{
public:
    // Novo zaduzenje koje nije rata: obuka odjednom, dodatni cas ili taksa.
    // Dospijeva na dan upisa (FZ-08), a preostalo je jednako iznosu jer jos nista nije placeno
    static Zaduzenje novoZaduzenje(int id, int kandidatId, VrstaZaduzenja vrsta, int iznos,
                                   const Datum &datumUpisa);

    // Placanje obuke odjednom: cijeli iznos dospijeva na dan upisa
    static Zaduzenje planOdjednom(int id, int kandidatId, int iznos, const Datum &datumUpisa);

    // Dijeli iznos na rate. Ostatak pri dijeljenju ide na zadnju ratu
    static std::vector<int> podijeliNaRate(int iznos, int brojRata);

    // Placanje obuke na rate: prva dospijeva na dan upisa, a svaka sljedeca 30 dana poslije prethodne.
    // Id-jevi idu redom od prviId. Baca std::invalid_argument ako broj rata nije od 2 do maxBrojRata
    static std::vector<Zaduzenje> planNaRate(int prviId, int kandidatId, int iznos, int brojRata,
                                             int maxBrojRata, const Datum &datumUpisa);

    // Status se ne cuva u fajlu, nego se racuna iz preostalog iznosa
    static StatusZaduzenja status(const Zaduzenje &zaduzenje);

    // Zbir preostalih iznosa za jednog kandidata
    static int ukupanDug(const std::vector<Zaduzenje> &zaduzenja, int kandidatId);

    // Kao ukupanDug, ali samo za zaduzenja koja dospijevaju danas ili su vec dospjela
    static int dospjeliDug(const std::vector<Zaduzenje> &zaduzenja, int kandidatId, const Datum &danas);
};
