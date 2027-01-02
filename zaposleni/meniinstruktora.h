#pragma once
#include "../zajednicko/meni.h"

class MeniInstruktora : public Meni
{
protected:
    void izvrsi(int izbor) override;

public:
    MeniInstruktora();
};
