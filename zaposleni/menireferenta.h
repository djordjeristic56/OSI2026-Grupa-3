#pragma once
#include "../zajednicko/meni.h"

class MeniReferenta : public Meni
{
protected:
    void izvrsi(int izbor) override;

public:
    MeniReferenta();
};
