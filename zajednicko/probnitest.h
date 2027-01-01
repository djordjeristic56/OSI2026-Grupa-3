#pragma once
#include <vector>
#include "datum.h"
#include "vrijeme.h"

// Jedan red u testovi.csv. Uradjen test se ne mijenja
class ProbniTest
{
private:
    int id;
    int kandidatId;
    Datum datum;
    Vrijeme vrijeme;
    int osvojeniBodovi;
    int maksimalniBodovi;
    bool polozen;                      // po pragu koji je vazio na dan testa
    std::vector<int> pogresnaPitanja;  // oznake pitanja
    std::vector<int> pogresniOdgovori; // odgovori kandidata, istim redoslijedom kao pogresnaPitanja

public:
    ProbniTest(int id, int kandidatId, const Datum &datum, const Vrijeme &vrijeme,
               int osvojeniBodovi, int maksimalniBodovi, bool polozen,
               const std::vector<int> &pogresnaPitanja, const std::vector<int> &pogresniOdgovori);

    int getId() const { return id; }
    int getKandidatId() const { return kandidatId; }
    const Datum &getDatum() const { return datum; }
    const Vrijeme &getVrijeme() const { return vrijeme; }
    int getOsvojeniBodovi() const { return osvojeniBodovi; }
    int getMaksimalniBodovi() const { return maksimalniBodovi; }
    bool getPolozen() const { return polozen; }
    const std::vector<int> &getPogresnaPitanja() const { return pogresnaPitanja; }
    const std::vector<int> &getPogresniOdgovori() const { return pogresniOdgovori; }
};
