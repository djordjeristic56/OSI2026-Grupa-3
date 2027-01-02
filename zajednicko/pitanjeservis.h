#pragma once
#include <string>
#include <vector>
#include "pitanje.h"

// Pravila za bazu pitanja (UC-04). Pitanja se nikad ne brisu, samo se deaktiviraju
class PitanjeServis
{
private:
    std::vector<Pitanje> pitanja;

    int novaOznaka() const;             // za jedan veca od najvece
    int pozicija(int id) const;         // mjesto u vektoru, ili -1 ako oznaka ne postoji
    int pozicijaAktivnog(int id) const; // kao pozicija, ali baca std::invalid_argument ako pitanje ne postoji ili nije aktivno

public:
    explicit PitanjeServis(const std::vector<Pitanje> &pitanja);

    const std::vector<Pitanje> &getPitanja() const { return pitanja; }

    // Vraca poruku o prvoj gresci, ili prazan tekst ako su podaci ispravni
    static std::string provjeri(const std::string &oblast, const std::string &tekst,
                                const std::vector<std::string> &odgovori, int tacanOdgovor, int bodovi);

    std::vector<std::string> oblasti() const; // svaka oblast jednom, redom kojim se pojavljuju
    std::vector<Pitanje> pitanjaOblasti(const std::string &oblast) const;
    bool postoji(int id) const;
    Pitanje nadji(int id) const; // baca std::invalid_argument ako oznaka ne postoji

    // Cuva novo aktivno pitanje i vraca njegovu oznaku. Baca std::invalid_argument ako podaci nisu ispravni
    int dodaj(const std::string &oblast, const std::string &tekst,
              const std::vector<std::string> &odgovori, int tacanOdgovor, int bodovi);

    // Staro pitanje deaktivira, a izmijenjeno cuva kao novo, da istorija testova ostane ista.
    // Vraca oznaku novog pitanja. Ako nesto nije ispravno, baca std::invalid_argument i nista ne mijenja
    int izmijeni(int id, const std::string &oblast, const std::string &tekst,
                 const std::vector<std::string> &odgovori, int tacanOdgovor, int bodovi);

    void deaktiviraj(int id); // baca std::invalid_argument ako pitanje ne postoji ili je vec deaktivirano
};
