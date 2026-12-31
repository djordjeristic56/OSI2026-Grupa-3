#pragma once

// Jedan red u prisustvo.csv
class Prisustvo
{
private:
    int id;
    int terminId;
    int kandidatId;
    bool prisutan;

public:
    Prisustvo(int id, int terminId, int kandidatId, bool prisutan);

    int getId() const { return id; }
    int getTerminId() const { return terminId; }
    int getKandidatId() const { return kandidatId; }
    bool getPrisutan() const { return prisutan; }

    void setPrisutan(bool prisutan);
};
