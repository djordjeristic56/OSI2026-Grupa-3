#pragma once
#include <string>
#include <vector>
#include "../zajednicko/iforma.h"
#include "../zajednicko/pitanjeservis.h"

// UC-04 Upravljanje bazom pitanja
class FormaBazaPitanja : public IForma
{
private:
    PitanjeServis &servis;

    // Podaci koje administrator unosi za novo ili izmijenjeno pitanje
    struct Unos
    {
        std::string oblast;
        std::string tekst;
        std::vector<std::string> odgovori;
        int tacanOdgovor = 0;
        int bodovi = 0;
    };

    // Sve metode ispod vracaju false ako je korisnik unio 0, odnosno odustao
    bool novoPitanje();
    bool pregledPitanja();
    bool izmjenaPitanja();
    bool deaktivacijaPitanja();

    bool izaberiOblast(bool mozeNova, std::string &oblast);
    bool izaberiAktivnoPitanje(int &id); // ponavlja unos dok oznaka ne postoji ili pitanje nije aktivno
    bool unesiPodatke(Unos &unos);       // tekst, odgovori, tacan odgovor i bodovi
    static bool potvrdi(const std::string &poruka);
    static void ispisiPitanje(const Pitanje &pitanje);

public:
    explicit FormaBazaPitanja(PitanjeServis &servis);
    void prikazi() override;
};
