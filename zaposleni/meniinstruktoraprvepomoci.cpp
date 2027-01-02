#include "meniinstruktoraprvepomoci.h"
#include "../zajednicko/formanijenapravljena.h"

MeniInstruktoraPrvePomoci::MeniInstruktoraPrvePomoci()
    : Meni("Glavni meni instruktora prve pomoći", "Odjava")
{
    dodajStavku("Pregled rasporeda");
    dodajStavku("Evidencija prisustva na časovima prve pomoći");
    dodajStavku("Promjena lozinke");
}

void MeniInstruktoraPrvePomoci::izvrsi(int izbor)
{
    switch (izbor)
    {
    case 1:
        FormaNijeNapravljena().prikazi();
        break;
    case 2:
        FormaNijeNapravljena().prikazi();
        break;
    case 3:
        FormaNijeNapravljena().prikazi();
        break;
    }
}
