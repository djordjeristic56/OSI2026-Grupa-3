#pragma once
#include <string>

// Jedan red u uplate.csv
class Uplata
{
private:
    int id;            // ujedno i broj potvrde
    int kandidatId;
    std::string datum;
    int iznos;         // u feninzima

public:
    Uplata(int id, int kandidatId, const std::string &datum, int iznos);

    int getId() const { return id; }
    int getKandidatId() const { return kandidatId; }
    const std::string &getDatum() const { return datum; }
    int getIznos() const { return iznos; }
};
