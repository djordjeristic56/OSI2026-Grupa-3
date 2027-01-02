#pragma once
#include <iostream>
#include <string>

// Kako se dodaje novi test:
//
// 1. Napravi fajl testovi/test_datum.cpp i u njemu funkciju s provjerama:
//
//        #include "testovi.h"
//        #include "../zajednicko/datum.h"
//
//        void testoviDatum()
//        {
//            provjeri("29.02.2028. postoji", Datum::postoji(29, 2, 2028));
//            provjeriJednako("razlika u danima", razlika, 30);
//        }
//
// 2. Ispod, na kraju ovog fajla, dodaj:  void testoviDatum();
// 3. U testovi/main.cpp dodaj:           pokreni("Datum", testoviDatum);

// Test prolazi ako je uslov tacan.
void provjeri(const std::string& naziv, bool uslov);

// Test prolazi ako su vrijednosti iste. Ako nisu, ispisuju se obje.
template <typename T, typename U>
void provjeriJednako(const std::string& naziv, const T& dobijeno, const U& ocekivano)
{
    bool isto = dobijeno == ocekivano;
    provjeri(naziv, isto);
    if (!isto)
    {
        std::cout << "         ocekivano: [" << ocekivano << "]" << std::endl;
        std::cout << "         dobijeno:  [" << dobijeno << "]" << std::endl;
    }
}

// Funkcije s testovima, po jedna za svaku klasu.
void testoviCezarovaSifra();
void testoviKonfiguracija();
void testoviNovac();
void testoviFinansijeServis();
void testoviDatum();
void testoviVrijeme();
void testoviCsvFajl();
void testoviTxtFajl();
void testoviZakljucavanje();
void testoviModeli();
