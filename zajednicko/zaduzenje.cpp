#include "zaduzenje.h"

Zaduzenje::Zaduzenje(int id, int kandidatId, VrstaZaduzenja vrsta, int iznos, int preostalo,
                     const std::string &datumUpisa, const std::string &datumDospijeca)
    : id(id), kandidatId(kandidatId), vrsta(vrsta), iznos(iznos), preostalo(preostalo),
      datumUpisa(datumUpisa), datumDospijeca(datumDospijeca)
{
}

void Zaduzenje::setPreostalo(int preostalo)
{
    this->preostalo = preostalo;
}
