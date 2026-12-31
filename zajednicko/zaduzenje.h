#pragma once
#include <string>
#include "enumi.h"

// Jedan red u zaduzenja.csv. Svaka rata je posebno zaduzenje
class Zaduzenje
{
private:
    int id;
    int kandidatId;
    VrstaZaduzenja vrsta;
    int iznos;                  // u feninzima
    int preostalo;              // neplaceni dio u feninzima
    std::string datumUpisa;
    std::string datumDospijeca;

public:
    Zaduzenje(int id, int kandidatId, VrstaZaduzenja vrsta, int iznos, int preostalo,
              const std::string &datumUpisa, const std::string &datumDospijeca);

    int getId() const { return id; }
    int getKandidatId() const { return kandidatId; }
    VrstaZaduzenja getVrsta() const { return vrsta; }
    int getIznos() const { return iznos; }
    int getPreostalo() const { return preostalo; }
    const std::string &getDatumUpisa() const { return datumUpisa; }
    const std::string &getDatumDospijeca() const { return datumDospijeca; }

    void setPreostalo(int preostalo);
};
