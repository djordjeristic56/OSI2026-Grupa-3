#include "vrijeme.h"
#include <ctime>
#include <iomanip>
#include <sstream>
#include <stdexcept>

// Vrijeme zadato u testu
static bool zadato = false;
static Datum zadatiDatum;
static Vrijeme zadatoVrijeme;

// Minute od 01.01.0001. u 00:00. Za daleke godine broj ne staje u int, zato long long
static long long uMinute(const Datum &datum, const Vrijeme &vrijeme)
{
    long long dani = Datum(1, 1, 1).danaDo(datum);
    return dani * 24 * 60 + vrijeme.getSat() * 60 + vrijeme.getMinut();
}

Vrijeme::Vrijeme()
    : sat(0), minut(0)
{
}

Vrijeme::Vrijeme(int sat, int minut)
    : sat(sat), minut(minut)
{
    if (!postoji(sat, minut))
        throw std::invalid_argument("Vrijeme ne postoji.");
}

bool Vrijeme::postoji(int sat, int minut)
{
    return sat >= 0 && sat <= 23 && minut >= 0 && minut <= 59;
}

bool Vrijeme::izTeksta(const std::string &tekst, Vrijeme &vrijeme)
{
    if (tekst.length() != 5)
        return false;
    for (int i = 0; i < 5; i++)
    {
        if (i == 2)
        {
            if (tekst[i] != ':')
                return false;
        }
        else if (tekst[i] < '0' || tekst[i] > '9')
            return false;
    }

    int sat = std::stoi(tekst.substr(0, 2));
    int minut = std::stoi(tekst.substr(3, 2));
    if (!postoji(sat, minut))
        return false;

    vrijeme = Vrijeme(sat, minut);
    return true;
}

std::string Vrijeme::uTekst() const
{
    std::ostringstream tekst;
    tekst << std::setfill('0') << std::setw(2) << sat << ":" << std::setw(2) << minut;
    return tekst.str();
}

bool Vrijeme::operator==(const Vrijeme &drugo) const
{
    return sat == drugo.sat && minut == drugo.minut;
}

bool Vrijeme::operator<(const Vrijeme &drugo) const
{
    if (sat != drugo.sat)
        return sat < drugo.sat;
    return minut < drugo.minut;
}

int Vrijeme::satiIzmedju(const Datum &datum1, const Vrijeme &vrijeme1,
                         const Datum &datum2, const Vrijeme &vrijeme2)
{
    long long minute = uMinute(datum2, vrijeme2) - uMinute(datum1, vrijeme1);
    long long sati = minute / 60;
    if (minute % 60 < 0) // da i termin koji je prosao prije 30 minuta bude negativan (-1), a ne 0
        sati--;
    return static_cast<int>(sati);
}

bool Vrijeme::preklapajuSe(const Datum &datum1, const Vrijeme &pocetak1, int brojCasova1,
                           const Datum &datum2, const Vrijeme &pocetak2, int brojCasova2)
{
    long long od1 = uMinute(datum1, pocetak1);
    long long do1 = od1 + brojCasova1 * 60LL;
    long long od2 = uMinute(datum2, pocetak2);
    long long do2 = od2 + brojCasova2 * 60LL;
    return od1 < do2 && od2 < do1;
}

void Vrijeme::trenutno(Datum &datum, Vrijeme &vrijeme)
{
    if (zadato)
    {
        datum = zadatiDatum;
        vrijeme = zadatoVrijeme;
        return;
    }
    std::time_t sada = std::time(nullptr);
    std::tm *lokalno = std::localtime(&sada);
    datum = Datum(lokalno->tm_mday, lokalno->tm_mon + 1, lokalno->tm_year + 1900); // tm_mon krece od 0, a tm_year od 1900.
    vrijeme = Vrijeme(lokalno->tm_hour, lokalno->tm_min);
}

void Vrijeme::zadajTrenutno(const Datum &datum, const Vrijeme &vrijeme)
{
    zadato = true;
    zadatiDatum = datum;
    zadatoVrijeme = vrijeme;
}

void Vrijeme::vratiStvarno()
{
    zadato = false;
}
