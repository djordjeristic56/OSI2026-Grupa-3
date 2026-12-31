#pragma once
#include <string>
#include "datum.h"

// Vrijeme u toku dana, od 00:00 do 23:59. U fajlu i na ekranu je HH:MM
class Vrijeme
{
private:
    int sat;
    int minut;

public:
    Vrijeme();                    // 00:00, samo da promjenljiva ima vrijednost prije unosa
    Vrijeme(int sat, int minut);  // baca std::invalid_argument ako vrijeme ne postoji

    int getSat() const { return sat; }
    int getMinut() const { return minut; }

    static bool postoji(int sat, int minut);
    static bool izTeksta(const std::string &tekst, Vrijeme &vrijeme); // false ako tekst nije tacno HH:MM ili vrijeme ne postoji, tada se vrijeme ne mijenja
    std::string uTekst() const;

    bool operator==(const Vrijeme &drugo) const;
    bool operator<(const Vrijeme &drugo) const;
    bool operator!=(const Vrijeme &drugo) const { return !(*this == drugo); }
    bool operator>(const Vrijeme &drugo) const { return drugo < *this; }
    bool operator<=(const Vrijeme &drugo) const { return !(drugo < *this); }
    bool operator>=(const Vrijeme &drugo) const { return !(*this < drugo); }

    // Puni sati od prvog do drugog termina: 23 h i 59 min je 23. Negativno ako je drugi termin raniji
    static int satiIzmedju(const Datum &datum1, const Vrijeme &vrijeme1,
                           const Datum &datum2, const Vrijeme &vrijeme2);

    // Cas traje 60 minuta. Termini koji se samo dodiruju se ne preklapaju
    static bool preklapajuSe(const Datum &datum1, const Vrijeme &pocetak1, int brojCasova1,
                             const Datum &datum2, const Vrijeme &pocetak2, int brojCasova2);

    // Jedino mjesto odakle program uzima trenutni datum i vrijeme
    static void trenutno(Datum &datum, Vrijeme &vrijeme);

    // Samo za testove: poslije zadajTrenutno funkcija trenutno vraca zadato, a poslije vratiStvarno opet pravo vrijeme
    static void zadajTrenutno(const Datum &datum, const Vrijeme &vrijeme);
    static void vratiStvarno();
};
