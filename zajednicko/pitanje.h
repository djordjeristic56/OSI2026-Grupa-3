#pragma once
#include <string>
#include <vector>

// Jedan red u pitanja.csv. Izmjena pravi novo pitanje, pa se mijenja samo aktivno
class Pitanje
{
private:
    int id;
    std::string oblast;
    std::string tekst;
    std::vector<std::string> odgovori; // od 2 do 4, u fajlu su to odgovor1 do odgovor4
    int tacanOdgovor;                  // redni broj odgovora, od 1
    int bodovi;                        // od 1 do 5
    bool aktivno;

public:
    Pitanje(int id, const std::string &oblast, const std::string &tekst,
            const std::vector<std::string> &odgovori, int tacanOdgovor, int bodovi, bool aktivno);

    int getId() const { return id; }
    const std::string &getOblast() const { return oblast; }
    const std::string &getTekst() const { return tekst; }
    const std::vector<std::string> &getOdgovori() const { return odgovori; }
    int getTacanOdgovor() const { return tacanOdgovor; }
    int getBodovi() const { return bodovi; }
    bool getAktivno() const { return aktivno; }

    void setAktivno(bool aktivno);
};
