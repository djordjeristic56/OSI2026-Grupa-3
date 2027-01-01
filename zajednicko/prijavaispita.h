#pragma once
#include <optional>
#include "datum.h"
#include "enumi.h"

// Jedan red u ispiti.csv
class PrijavaIspita
{
private:
    int id;
    int kandidatId;
    int instruktorId;            // instruktor kandidata u trenutku prijave
    VrstaIspita vrsta;
    Datum datum;
    int brojIzlaska;             // od 1
    std::optional<bool> polozen; // nema vrijednost dok rezultat nije unesen

public:
    PrijavaIspita(int id, int kandidatId, int instruktorId, VrstaIspita vrsta,
                  const Datum &datum, int brojIzlaska, std::optional<bool> polozen);

    int getId() const { return id; }
    int getKandidatId() const { return kandidatId; }
    int getInstruktorId() const { return instruktorId; }
    VrstaIspita getVrsta() const { return vrsta; }
    const Datum &getDatum() const { return datum; }
    int getBrojIzlaska() const { return brojIzlaska; }
    std::optional<bool> getPolozen() const { return polozen; }

    void setPolozen(std::optional<bool> polozen);
};
