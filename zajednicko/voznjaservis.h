#pragma once
#include <string>
#include "datum.h"
#include "konfiguracija.h"
#include "vrijeme.h"

// Pravila za casove voznje
class VoznjaServis
{
public:
    // Da li cas moze biti u to vrijeme: pun sat, od ponedjeljka do subote, u radnom vremenu i u buducnosti.
    // Vraca poruku o prvoj gresci, ili prazan tekst ako je termin ispravan
    static std::string provjeriTermin(const Datum &datum, const Vrijeme &pocetak,
                                      const Konfiguracija &konfiguracija);
};