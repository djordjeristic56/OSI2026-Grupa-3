#pragma once
#include <string>
#include "datum.h"
#include "vrijeme.h"

// Jedan red u termini_nastave.csv. Apstraktna, pravi se TerminTeorije ili TerminPrvePomoci
class TerminNastave
{
private:
    int id;
    int grupaId;
    Datum datum;
    Vrijeme vrijemePocetka;
    int brojCasova;         // jedan cas traje 60 minuta

protected:
    TerminNastave(int id, int grupaId, const Datum &datum, const Vrijeme &vrijemePocetka,
                  int brojCasova);

public:
    virtual ~TerminNastave() = default;

    int getId() const { return id; }
    int getGrupaId() const { return grupaId; }
    const Datum &getDatum() const { return datum; }
    const Vrijeme &getVrijemePocetka() const { return vrijemePocetka; }
    int getBrojCasova() const { return brojCasova; }

    virtual std::string getVrsta() const = 0; // kolona vrsta: Teorija ili PrvaPomoc

    void setDatum(const Datum &datum);
    void setVrijemePocetka(const Vrijeme &vrijemePocetka);
    void setBrojCasova(int brojCasova);
};

class TerminTeorije : public TerminNastave
{
public:
    TerminTeorije(int id, int grupaId, const Datum &datum, const Vrijeme &vrijemePocetka,
                  int brojCasova);

    std::string getVrsta() const override { return "Teorija"; }
};

class TerminPrvePomoci : public TerminNastave
{
private:
    int instruktorId; // instruktor prve pomoci

public:
    TerminPrvePomoci(int id, int grupaId, const Datum &datum,
                     const Vrijeme &vrijemePocetka, int brojCasova, int instruktorId);

    int getInstruktorId() const { return instruktorId; }

    std::string getVrsta() const override { return "PrvaPomoc"; }

    void setInstruktorId(int instruktorId);
};
