#include "pitanje.h"

Pitanje::Pitanje(int id, const std::string &oblast, const std::string &tekst,
                 const std::vector<std::string> &odgovori, int tacanOdgovor, int bodovi,
                 bool aktivno)
    : id(id), oblast(oblast), tekst(tekst), odgovori(odgovori), tacanOdgovor(tacanOdgovor),
      bodovi(bodovi), aktivno(aktivno)
{
}

void Pitanje::setAktivno(bool aktivno)
{
    this->aktivno = aktivno;
}
