#pragma once
#include "../zajednicko/meni.h"

class MeniAdministratora : public Meni
{
protected:
    void izvrsi(int izbor) override;

public:
    MeniAdministratora();
};