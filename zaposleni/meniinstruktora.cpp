#include "meniinstruktora.h"
#include "../zajednicko/formanijenapravljena.h"

MeniInstruktora::MeniInstruktora()
    : Meni("Glavni meni instruktora", "Odjava")
{
    dodajStavku("Obrada zahtjeva za čas vožnje");
    dodajStavku("Pregled rasporeda");
    dodajStavku("Unos bilješke o održanom času");
    dodajStavku("Označavanje kandidata spremnim za ispit");
    dodajStavku("Određivanje dodatnih časova");
    dodajStavku("Promjena lozinke");
}

void MeniInstruktora::izvrsi(int izbor)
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
    }
}
