#include "probnitest.h"

ProbniTest::ProbniTest(int id, int kandidatId, const Datum &datum,
                       const Vrijeme &vrijeme, int osvojeniBodovi, int maksimalniBodovi,
                       bool polozen, const std::vector<int> &pogresnaPitanja,
                       const std::vector<int> &pogresniOdgovori)
    : id(id), kandidatId(kandidatId), datum(datum), vrijeme(vrijeme),
      osvojeniBodovi(osvojeniBodovi), maksimalniBodovi(maksimalniBodovi), polozen(polozen),
      pogresnaPitanja(pogresnaPitanja), pogresniOdgovori(pogresniOdgovori)
{
}
