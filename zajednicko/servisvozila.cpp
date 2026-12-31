#include "servisvozila.h"

ServisVozila::ServisVozila(int id, int voziloId, const std::string &datumPocetka,
                           const std::string &datumZavrsetka, const std::string &opis)
    : id(id), voziloId(voziloId), datumPocetka(datumPocetka), datumZavrsetka(datumZavrsetka),
      opis(opis)
{
}

void ServisVozila::setDatumZavrsetka(const std::string &datumZavrsetka)
{
    this->datumZavrsetka = datumZavrsetka;
}
