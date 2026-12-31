#pragma once
#include <string>
#include <vector>

class Meni
{
private:
    std::string naslov;
    std::string tekstNule;
    std::vector<std::string> stavke;

protected:
    void dodajStavku(const std::string &tekst);
    virtual void izvrsi(int izbor) = 0; // Svaki meni sam odredi sta radi koja stavka, izbor krece od 1

public:
    Meni(const std::string &naslov, const std::string &tekstNule); // tekstNule je npr. "Odjava" u glavnom meniju, a "Nazad" u podmeniju
    virtual ~Meni() = default;
    void prikazi(); // Ispisuje stavke i cita izbor sve dok korisnik ne unese 0
};
