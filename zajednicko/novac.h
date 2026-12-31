#pragma once
#include <string>

// Iznos novca. Cuva se kao cijeli broj feninga, a u KM se pretvara samo pri unosu i ispisu
class Novac
{
private:
    int feninzi;

public:
    explicit Novac(int feninzi = 0);

    int getFeninzi() const { return feninzi; }

    std::string ispis() const; // npr. 120000 feninga je "1.200,00 KM"

    // Pretvara uneseni tekst u iznos, npr. "250" ili "250,50". Vraca false ako tekst nije ispravan
    static bool izTeksta(const std::string &tekst, Novac &iznos);
};
