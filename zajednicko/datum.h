#pragma once
#include <string>

// Datum koji sigurno postoji u kalendaru. U fajlu i na ekranu je DD.MM.GGGG.
class Datum
{
private:
    int dan;
    int mjesec;
    int godina;

    static bool jePrestupna(int godina);
    static int danaUMjesecu(int mjesec, int godina);
    int redniBroj() const; // koji je ovo dan po redu, ako je 01.01.0001. prvi

public:
    Datum();                                 // 01.01.2000, samo da promjenljiva ima vrijednost prije unosa
    Datum(int dan, int mjesec, int godina);  // baca std::invalid_argument ako datum ne postoji

    int getDan() const { return dan; }
    int getMjesec() const { return mjesec; }
    int getGodina() const { return godina; }

    static bool postoji(int dan, int mjesec, int godina);
    static bool izTeksta(const std::string &tekst, Datum &datum); // false ako tekst nije tacno DD.MM.GGGG. ili datum ne postoji, tada se datum ne mijenja
    std::string uTekst() const;

    Datum dodajDane(int broj) const;       // broj moze biti i negativan
    int danaDo(const Datum &drugi) const;  // negativno ako je drugi datum raniji
    int danUSedmici() const;               // 1 je ponedjeljak, 7 je nedjelja

    bool operator==(const Datum &drugi) const;
    bool operator<(const Datum &drugi) const;
    bool operator!=(const Datum &drugi) const { return !(*this == drugi); }
    bool operator>(const Datum &drugi) const { return drugi < *this; }
    bool operator<=(const Datum &drugi) const { return !(drugi < *this); }
    bool operator>=(const Datum &drugi) const { return !(*this < drugi); }
};
