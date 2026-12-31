#pragma once
#include <string>
#include <vector>
#include "enumi.h"

// Jedan red u grupe.csv
class Grupa
{
private:
    int id;
    std::string naziv;
    Kategorija kategorija;
    std::vector<int> kandidati; // oznake kandidata

public:
    Grupa(int id, const std::string &naziv, Kategorija kategorija, const std::vector<int> &kandidati);

    int getId() const { return id; }
    const std::string &getNaziv() const { return naziv; }
    Kategorija getKategorija() const { return kategorija; }
    const std::vector<int> &getKandidati() const { return kandidati; }

    void setNaziv(const std::string &naziv);
    void setKandidati(const std::vector<int> &kandidati);
};
