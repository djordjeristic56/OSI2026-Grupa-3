#include "servisvozila.h"

ServisVozila::ServisVozila(int id, int voziloId, const Datum &datumPocetka,
                           const std::optional<Datum> &datumZavrsetka, const std::string &opis)
    : id(id), voziloId(voziloId), datumPocetka(datumPocetka), datumZavrsetka(datumZavrsetka),
      opis(opis)
{
}

void ServisVozila::setDatumZavrsetka(const std::optional<Datum> &datumZavrsetka)
{
    this->datumZavrsetka = datumZavrsetka;
}
