#include "vozilo.h"

Vozilo::Vozilo(int id, const std::string &marka, const std::string &model,
               const std::string &registracija, Kategorija kategorija,
               const std::string &istekRegistracije)
    : id(id), marka(marka), model(model), registracija(registracija), kategorija(kategorija),
      istekRegistracije(istekRegistracije)
{
}

void Vozilo::setMarka(const std::string &marka)
{
    this->marka = marka;
}

void Vozilo::setModel(const std::string &model)
{
    this->model = model;
}

void Vozilo::setRegistracija(const std::string &registracija)
{
    this->registracija = registracija;
}

void Vozilo::setKategorija(Kategorija kategorija)
{
    this->kategorija = kategorija;
}

void Vozilo::setIstekRegistracije(const std::string &istekRegistracije)
{
    this->istekRegistracije = istekRegistracije;
}
