#include "prisustvo.h"

Prisustvo::Prisustvo(int id, int terminId, int kandidatId, bool prisutan)
    : id(id), terminId(terminId), kandidatId(kandidatId), prisutan(prisutan)
{
}

void Prisustvo::setPrisutan(bool prisutan)
{
    this->prisutan = prisutan;
}
