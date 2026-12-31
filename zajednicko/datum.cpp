#include "datum.h"
#include <iomanip>
#include <sstream>
#include <stdexcept>

Datum::Datum()
    : dan(1), mjesec(1), godina(2000)
{
}

Datum::Datum(int dan, int mjesec, int godina)
    : dan(dan), mjesec(mjesec), godina(godina)
{
    if (!postoji(dan, mjesec, godina))
        throw std::invalid_argument("Datum ne postoji.");
}

bool Datum::jePrestupna(int godina)
{
    return (godina % 4 == 0 && godina % 100 != 0) || godina % 400 == 0;
}

int Datum::danaUMjesecu(int mjesec, int godina)
{
    if (mjesec == 2)
        return jePrestupna(godina) ? 29 : 28;
    if (mjesec == 4 || mjesec == 6 || mjesec == 9 || mjesec == 11)
        return 30;
    return 31;
}

bool Datum::postoji(int dan, int mjesec, int godina)
{
    if (godina < 1 || godina > 9999) // godina se pise sa cetiri cifre
        return false;
    if (mjesec < 1 || mjesec > 12)
        return false;
    return dan >= 1 && dan <= danaUMjesecu(mjesec, godina);
}

bool Datum::izTeksta(const std::string &tekst, Datum &datum)
{
    if (tekst.length() != 11)
        return false;
    for (int i = 0; i < 11; i++)
    {
        if (i == 2 || i == 5 || i == 10)
        {
            if (tekst[i] != '.')
                return false;
        }
        else if (tekst[i] < '0' || tekst[i] > '9')
            return false;
    }

    int dan = std::stoi(tekst.substr(0, 2));
    int mjesec = std::stoi(tekst.substr(3, 2));
    int godina = std::stoi(tekst.substr(6, 4));
    if (!postoji(dan, mjesec, godina))
        return false;

    datum = Datum(dan, mjesec, godina);
    return true;
}

std::string Datum::uTekst() const
{
    std::ostringstream tekst;
    tekst << std::setfill('0') << std::setw(2) << dan << "." << std::setw(2) << mjesec << "."
          << std::setw(4) << godina << ".";
    return tekst.str();
}

int Datum::redniBroj() const
{
    int proslih = godina - 1;                                               // cijele godine prije ove
    int broj = proslih * 365 + proslih / 4 - proslih / 100 + proslih / 400; // po jedan dan vise za svaku prestupnu
    for (int m = 1; m < mjesec; m++)
        broj += danaUMjesecu(m, godina);
    return broj + dan;
}

Datum Datum::dodajDane(int broj) const
{
    int noviDan = dan + broj;
    int noviMjesec = mjesec;
    int novaGodina = godina;

    while (noviDan > danaUMjesecu(noviMjesec, novaGodina)) // prelazak u sljedeci mjesec
    {
        noviDan -= danaUMjesecu(noviMjesec, novaGodina);
        noviMjesec++;
        if (noviMjesec > 12)
        {
            noviMjesec = 1;
            novaGodina++;
        }
    }
    while (noviDan < 1) // povratak u prethodni mjesec
    {
        noviMjesec--;
        if (noviMjesec < 1)
        {
            noviMjesec = 12;
            novaGodina--;
        }
        noviDan += danaUMjesecu(noviMjesec, novaGodina);
    }
    return Datum(noviDan, noviMjesec, novaGodina);
}

int Datum::danaDo(const Datum &drugi) const
{
    return drugi.redniBroj() - redniBroj();
}

int Datum::danUSedmici() const
{
    return (redniBroj() - 1) % 7 + 1; // 01.01.0001. je bio ponedjeljak
}

bool Datum::operator==(const Datum &drugi) const
{
    return dan == drugi.dan && mjesec == drugi.mjesec && godina == drugi.godina;
}

bool Datum::operator<(const Datum &drugi) const
{
    if (godina != drugi.godina)
        return godina < drugi.godina;
    if (mjesec != drugi.mjesec)
        return mjesec < drugi.mjesec;
    return dan < drugi.dan;
}
