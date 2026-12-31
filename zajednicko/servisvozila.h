#pragma once
#include <string>

// Jedan red u servisi.csv
class ServisVozila
{
private:
    int id;
    int voziloId;
    std::string datumPocetka;
    std::string datumZavrsetka; // prazno dok je vozilo na servisu
    std::string opis;

public:
    ServisVozila(int id, int voziloId, const std::string &datumPocetka,
                 const std::string &datumZavrsetka, const std::string &opis);

    int getId() const { return id; }
    int getVoziloId() const { return voziloId; }
    const std::string &getDatumPocetka() const { return datumPocetka; }
    const std::string &getDatumZavrsetka() const { return datumZavrsetka; }
    const std::string &getOpis() const { return opis; }

    void setDatumZavrsetka(const std::string &datumZavrsetka);
};
