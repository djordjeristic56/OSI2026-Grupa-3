#include "menireferenta.h"
#include "../zajednicko/formanijenapravljena.h"

MeniReferenta::MeniReferenta()
    : Meni("Glavni meni referenta", "Odjava")
{
    dodajStavku("Upis kandidata");
    dodajStavku("Evidencija uplate");
    dodajStavku("Kreiranje rasporeda teorijske nastave");
    dodajStavku("Evidencija prisustva na teorijskoj nastavi");
    dodajStavku("Prijava kandidata na ispit");
    dodajStavku("Unos rezultata ispita");
    dodajStavku("Kreiranje rasporeda časova prve pomoći");
    dodajStavku("Pregled izvještaja i statistike");
    dodajStavku("Promjena lozinke");
}

void MeniReferenta::izvrsi(int izbor)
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
    case 4:
        FormaNijeNapravljena().prikazi();
        break;
    case 5:
        FormaNijeNapravljena().prikazi();
        break;
    case 6:
        FormaNijeNapravljena().prikazi();
        break;
    case 7:
        FormaNijeNapravljena().prikazi();
        break;
    case 8:
        FormaNijeNapravljena().prikazi();
        break;
    case 9:
        FormaNijeNapravljena().prikazi();
        break;
    }
}
