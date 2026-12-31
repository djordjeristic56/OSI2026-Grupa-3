#include "txtfajl.h"
#include <fstream>
#include <stdexcept>

void TxtFajl::sacuvaj(const std::string &naziv, const std::string &tekst)
{
    std::string putanja = "dokumenti/" + naziv;
    std::ofstream fajl(putanja);

    fajl << tekst;
    fajl.close();
    if (!fajl)
    {
        throw std::runtime_error("Greška pri upisu fajla: " + putanja);
    }
}
