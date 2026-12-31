#pragma once
#include <string>

// Jedan red u termini_nastave.csv. Apstraktna, pravi se TerminTeorije ili TerminPrvePomoci
class TerminNastave
{
private:
    int id;
    int grupaId;
    std::string datum;
    std::string vrijemePocetka;
    int brojCasova;             // jedan cas traje 60 minuta

protected:
    TerminNastave(int id, int grupaId, const std::string &datum, const std::string &vrijemePocetka,
                  int brojCasova);

public:
    virtual ~TerminNastave() = default;

    int getId() const { return id; }
    int getGrupaId() const { return grupaId; }
    const std::string &getDatum() const { return datum; }
    const std::string &getVrijemePocetka() const { return vrijemePocetka; }
    int getBrojCasova() const { return brojCasova; }

    virtual std::string getVrsta() const = 0; // kolona vrsta: Teorija ili PrvaPomoc

    void setDatum(const std::string &datum);
    void setVrijemePocetka(const std::string &vrijemePocetka);
    void setBrojCasova(int brojCasova);
};

class TerminTeorije : public TerminNastave
{
public:
    TerminTeorije(int id, int grupaId, const std::string &datum, const std::string &vrijemePocetka,
                  int brojCasova);

    std::string getVrsta() const override { return "Teorija"; }
};

class TerminPrvePomoci : public TerminNastave
{
private:
    int instruktorId; // instruktor prve pomoci

public:
    TerminPrvePomoci(int id, int grupaId, const std::string &datum,
                     const std::string &vrijemePocetka, int brojCasova, int instruktorId);

    int getInstruktorId() const { return instruktorId; }

    std::string getVrsta() const override { return "PrvaPomoc"; }

    void setInstruktorId(int instruktorId);
};
