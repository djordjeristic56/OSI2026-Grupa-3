#pragma once

// Jedan red u raspodjela_uplata.csv: dio uplate za jedno zaduzenje
class RaspodjelaUplate
{
private:
    int id;
    int uplataId;
    int zaduzenjeId;
    int iznos;       // u feninzima

public:
    RaspodjelaUplate(int id, int uplataId, int zaduzenjeId, int iznos);

    int getId() const { return id; }
    int getUplataId() const { return uplataId; }
    int getZaduzenjeId() const { return zaduzenjeId; }
    int getIznos() const { return iznos; }
};
