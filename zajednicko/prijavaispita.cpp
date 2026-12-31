#include "prijavaispita.h"

PrijavaIspita::PrijavaIspita(int id, int kandidatId, int instruktorId, VrstaIspita vrsta,
                             const std::string &datum, int brojIzlaska, std::optional<bool> polozen)
    : id(id), kandidatId(kandidatId), instruktorId(instruktorId), vrsta(vrsta), datum(datum),
      brojIzlaska(brojIzlaska), polozen(polozen)
{
}

void PrijavaIspita::setPolozen(std::optional<bool> polozen)
{
    this->polozen = polozen;
}
