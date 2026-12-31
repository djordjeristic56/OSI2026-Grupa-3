#include "novac.h"
#include <cstdlib>

Novac::Novac(int feninzi) : feninzi(feninzi)
{
}

std::string Novac::ispis() const
{
    // Kod negativnog iznosa operatori / i % daju negativne brojeve. Zato se minus ovdje skida, a ispred iznosa se pise jednom
    std::string marke = std::to_string(std::abs(feninzi / 100));
    std::string ostatak = std::to_string(std::abs(feninzi % 100));
    if (ostatak.length() == 1)
        ostatak = "0" + ostatak; // 5 feninga se pise kao 05

    // Tacka ide ispred svake tri cifre, brojano od kraja
    for (int mjesto = static_cast<int>(marke.length()) - 3; mjesto > 0; mjesto -= 3)
        marke.insert(mjesto, ".");

    std::string predznak = feninzi < 0 ? "-" : "";
    return predznak + marke + "," + ostatak + " KM";
}

// Tekst mora imati bar jednu cifru i nista osim cifara
static bool samoCifre(const std::string &tekst)
{
    for (char znak : tekst)
    {
        if (znak < '0' || znak > '9')
            return false;
    }
    return !tekst.empty();
}

bool Novac::izTeksta(const std::string &tekst, Novac &iznos)
{
    std::string marke = tekst;
    std::string ostatak = "00";

    std::size_t zarez = tekst.find(',');
    if (zarez != std::string::npos)
    {
        marke = tekst.substr(0, zarez);
        ostatak = tekst.substr(zarez + 1);
    }

    if (!samoCifre(marke) || !samoCifre(ostatak) || ostatak.length() != 2)
        return false;
    if (marke.length() > 7) // veci broj feninga ne bi stao u int
        return false;

    iznos = Novac(std::stoi(marke) * 100 + std::stoi(ostatak));
    return true;
}
