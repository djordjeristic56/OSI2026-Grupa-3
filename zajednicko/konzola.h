#pragma once
#include <string>

class Datum; // Klasu pravi Stefan (#36), ovdje je samo najavljena
class Novac; // Klasu pravi Dragana (#37), ovdje je samo najavljena

class Konzola
{
public:
    static void pripremi();                                                                 // Ukljuci UTF-8 zbog nasih slova, poziva se jednom na pocetku programa
    static void ocisti();                                                                   // Obrise ekran
    static std::string ucitajRed(const std::string &poruka);                                // Ispise poruku i razmak, pa vrati cijeli red koji korisnik unese.
    static bool unesiBroj(const std::string &poruka, int najmanje, int najvise, int &broj); // Ispise poruku i razmak, korisnik unosi broj sve dok ne unese ispravno ili 0
    static bool unesiTekst(const std::string &poruka, std::string &tekst);                  // Ispise poruku i razmak, korisnik unosi tekst sve dok ne unese ispravan (nije prazan i nema ;) ili 0
    static bool unesiDatum(const std::string &poruka, Datum &datum);                        // Ispise poruku i razmak, korisnik unosi datum sve dok ne unese ispravan ili 0. Tijelo se pise kad klasa Datum bude gotova
    static bool unesiIznos(const std::string &poruka, Novac &iznos);                        // Ispise poruku i razmak, korisnik unosi iznos u KM sve dok ne unese ispravan ili 0. Tijelo se pise kad klasa Novac bude gotova
    static int duzina(const std::string &tekst);                                            // Vrati broj slova, jer nase slovo u UTF-8 zauzima dva bajta pa ga length() broji dva puta
};
