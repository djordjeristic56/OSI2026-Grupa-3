#pragma once
#include <memory>
#include <string>
#include <vector>
#include "casvoznje.h"
#include "datum.h"
#include "enumi.h"
#include "grupa.h"
#include "konfiguracija.h"
#include "servisvozila.h"
#include "terminnastave.h"
#include "vozilo.h"
#include "vrijeme.h"

// Pravila za casove voznje
class VoznjaServis
{
private:
    std::vector<CasVoznje> casovi;

public:
    explicit VoznjaServis(const std::vector<CasVoznje> &casovi);

    const std::vector<CasVoznje> &getCasovi() const { return casovi; }

    // Da li cas moze biti u to vrijeme: pun sat, od ponedjeljka do subote, u radnom vremenu i u buducnosti.
    // Vraca poruku o prvoj gresci, ili prazan tekst ako je termin ispravan
    static std::string provjeriTermin(const Datum &datum, const Vrijeme &pocetak,
                                      const Konfiguracija &konfiguracija);

    // Slobodan je ako u to vrijeme nema potvrdjen cas ni zahtjev na cekanju.
    // Gledaju se samo casovi voznje, a ne i teorija, prva pomoc i servis vozila
    bool kandidatSlobodan(int kandidatId, const Datum &datum, const Vrijeme &pocetak) const;
    bool instruktorSlobodan(int instruktorId, const Datum &datum, const Vrijeme &pocetak) const;
    bool voziloSlobodno(int voziloId, const Datum &datum, const Vrijeme &pocetak) const;

    // Da li grupa u kojoj je kandidat tada ima teoriju ili prvu pomoc
    static bool imaNastavu(int kandidatId, const Datum &datum, const Vrijeme &pocetak,
                           const std::vector<Grupa> &grupe,
                           const std::vector<std::shared_ptr<TerminNastave>> &termini);

    // Da li se vozilo smije koristiti tog dana: odgovara kategoriji, registracija vazi i nije na servisu
    static bool voziloIspravno(const Vozilo &vozilo, Kategorija kategorija, const Datum &datum,
                               const std::vector<ServisVozila> &servisi);
};