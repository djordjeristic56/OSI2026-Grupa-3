#pragma once
#include "datum.h"

// Jedan red u uplate.csv
class Uplata
{
private:
    int id;         // ujedno i broj potvrde
    int kandidatId;
    Datum datum;
    int iznos;      // u feninzima

public:
    Uplata(int id, int kandidatId, const Datum &datum, int iznos);

    int getId() const { return id; }
    int getKandidatId() const { return kandidatId; }
    const Datum &getDatum() const { return datum; }
    int getIznos() const { return iznos; }
};
