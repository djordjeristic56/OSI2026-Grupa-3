#include "menikandidata.h"
#include "../zajednicko/formanijenapravljena.h"

MeniKandidata::MeniKandidata()
    : Meni("Glavni meni kandidata", "Odjava")
{
    dodajStavku("Pregled rasporeda");
    dodajStavku("Slanje zahtjeva za čas vožnje");
    dodajStavku("Otkazivanje časa vožnje");
    dodajStavku("Rad probnog testa");
    dodajStavku("Pregled istorije probnih testova");
    dodajStavku("Pregled odvoženih časova i uplata");
    dodajStavku("Promjena lozinke");
}

void MeniKandidata::izvrsi(int izbor)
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
    }
}
