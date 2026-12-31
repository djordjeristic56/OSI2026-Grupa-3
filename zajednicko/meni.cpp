#include "meni.h"
#include "konzola.h"
#include <iostream>

Meni::Meni(const std::string &naslov, const std::string &tekstNule)
    : naslov(naslov), tekstNule(tekstNule)
{
}

void Meni::dodajStavku(const std::string &tekst)
{
    stavke.push_back(tekst);
}

void Meni::prikazi()
{
    while (true)
    {
        std::cout << naslov << std::endl;
        for (std::size_t i = 0; i < stavke.size(); i++)
        {
            std::cout << i + 1 << ". " << stavke[i] << std::endl;
        }
        std::cout << "0. " << tekstNule << std::endl;
        int izbor = 0;
        if (!Konzola::unesiBroj("Izaberi opciju:", 1, static_cast<int>(stavke.size()), izbor))
            return;
        izvrsi(izbor);
    }
}
