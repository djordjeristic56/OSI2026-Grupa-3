#pragma once
#include <optional>
#include <string>
#include "datum.h"

// Jedan red u servisi.csv
class ServisVozila
{
private:
    int id;
    int voziloId;
    Datum datumPocetka;
    std::optional<Datum> datumZavrsetka; // nema vrijednost dok je vozilo na servisu
    std::string opis;

public:
    ServisVozila(int id, int voziloId, const Datum &datumPocetka,
                 const std::optional<Datum> &datumZavrsetka, const std::string &opis);

    int getId() const { return id; }
    int getVoziloId() const { return voziloId; }
    const Datum &getDatumPocetka() const { return datumPocetka; }
    const std::optional<Datum> &getDatumZavrsetka() const { return datumZavrsetka; }
    const std::string &getOpis() const { return opis; }

    void setDatumZavrsetka(const std::optional<Datum> &datumZavrsetka);
};
