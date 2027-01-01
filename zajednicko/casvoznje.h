#pragma once
#include <string>
#include "datum.h"
#include "vrijeme.h"
#include "enumi.h"

// Jedan red u casovi_voznje.csv. Zahtjev i cas su ista klasa, razlikuju se po statusu
class CasVoznje
{
private:
    int id;
    int kandidatId;
    int instruktorId;
    int voziloId;
    Datum datum;
    Vrijeme vrijemePocetka;
    StatusCasa status;
    std::string razlog;     // moze biti prazno
    std::string biljeska;   // prazno ako cas nije odrzan

public:
    CasVoznje(int id, int kandidatId, int instruktorId, int voziloId, const Datum &datum,
              const Vrijeme &vrijemePocetka, StatusCasa status, const std::string &razlog,
              const std::string &biljeska);

    int getId() const { return id; }
    int getKandidatId() const { return kandidatId; }
    int getInstruktorId() const { return instruktorId; }
    int getVoziloId() const { return voziloId; }
    const Datum &getDatum() const { return datum; }
    const Vrijeme &getVrijemePocetka() const { return vrijemePocetka; }
    StatusCasa getStatus() const { return status; }
    const std::string &getRazlog() const { return razlog; }
    const std::string &getBiljeska() const { return biljeska; }

    void setVoziloId(int voziloId);
    void setStatus(StatusCasa status);
    void setRazlog(const std::string &razlog);
    void setBiljeska(const std::string &biljeska);
};
