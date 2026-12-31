#include "terminnastave.h"

TerminNastave::TerminNastave(int id, int grupaId, const std::string &datum,
                             const std::string &vrijemePocetka, int brojCasova)
    : id(id), grupaId(grupaId), datum(datum), vrijemePocetka(vrijemePocetka), brojCasova(brojCasova)
{
}

void TerminNastave::setDatum(const std::string &datum)
{
    this->datum = datum;
}

void TerminNastave::setVrijemePocetka(const std::string &vrijemePocetka)
{
    this->vrijemePocetka = vrijemePocetka;
}

void TerminNastave::setBrojCasova(int brojCasova)
{
    this->brojCasova = brojCasova;
}

TerminTeorije::TerminTeorije(int id, int grupaId, const std::string &datum,
                             const std::string &vrijemePocetka, int brojCasova)
    : TerminNastave(id, grupaId, datum, vrijemePocetka, brojCasova)
{
}

TerminPrvePomoci::TerminPrvePomoci(int id, int grupaId, const std::string &datum,
                                   const std::string &vrijemePocetka, int brojCasova,
                                   int instruktorId)
    : TerminNastave(id, grupaId, datum, vrijemePocetka, brojCasova), instruktorId(instruktorId)
{
}

void TerminPrvePomoci::setInstruktorId(int instruktorId)
{
    this->instruktorId = instruktorId;
}
