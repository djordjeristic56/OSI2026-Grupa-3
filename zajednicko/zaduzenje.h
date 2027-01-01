#pragma once
#include "datum.h"
#include "enumi.h"

// Jedan red u zaduzenja.csv. Svaka rata je posebno zaduzenje
class Zaduzenje
{
private:
    int id;
    int kandidatId;
    VrstaZaduzenja vrsta;
    int iznos;            // u feninzima
    int preostalo;        // neplaceni dio u feninzima
    Datum datumUpisa;
    Datum datumDospijeca;

public:
    Zaduzenje(int id, int kandidatId, VrstaZaduzenja vrsta, int iznos, int preostalo,
              const Datum &datumUpisa, const Datum &datumDospijeca);

    int getId() const { return id; }
    int getKandidatId() const { return kandidatId; }
    VrstaZaduzenja getVrsta() const { return vrsta; }
    int getIznos() const { return iznos; }
    int getPreostalo() const { return preostalo; }
    const Datum &getDatumUpisa() const { return datumUpisa; }
    const Datum &getDatumDospijeca() const { return datumDospijeca; }

    void setPreostalo(int preostalo);
};
