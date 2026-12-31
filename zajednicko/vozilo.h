#pragma once
#include <string>
#include "enumi.h"

// Jedan red u vozila.csv. Da li je na servisu vidi se iz servisi.csv
class Vozilo
{
private:
    int id;
    std::string marka;
    std::string model;
    std::string registracija;      // registarska oznaka
    Kategorija kategorija;
    std::string istekRegistracije;

public:
    Vozilo(int id, const std::string &marka, const std::string &model,
           const std::string &registracija, Kategorija kategorija,
           const std::string &istekRegistracije);

    int getId() const { return id; }
    const std::string &getMarka() const { return marka; }
    const std::string &getModel() const { return model; }
    const std::string &getRegistracija() const { return registracija; }
    Kategorija getKategorija() const { return kategorija; }
    const std::string &getIstekRegistracije() const { return istekRegistracije; }

    void setMarka(const std::string &marka);
    void setModel(const std::string &model);
    void setRegistracija(const std::string &registracija);
    void setKategorija(Kategorija kategorija);
    void setIstekRegistracije(const std::string &istekRegistracije);
};
