#pragma once
#include "../zajednicko/meni.h"

class MeniKandidata : public Meni
{
protected:
    void izvrsi(int izbor) override;

public:
    MeniKandidata();
};
