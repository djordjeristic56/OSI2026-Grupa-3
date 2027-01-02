#pragma once
#include "../zajednicko/meni.h"
#include "../zajednicko/pitanjeservis.h"

class MeniAdministratora : public Meni
{
private:
    PitanjeServis &pitanjeServis;

protected:
    void izvrsi(int izbor) override;

public:
    explicit MeniAdministratora(PitanjeServis &pitanjeServis);
};