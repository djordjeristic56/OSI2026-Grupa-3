#pragma once
#include "../zajednicko/meni.h"

class MeniInstruktoraPrvePomoci : public Meni
{
protected:
    void izvrsi(int izbor) override;

public:
    MeniInstruktoraPrvePomoci();
};
