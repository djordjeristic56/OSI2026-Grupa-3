#include "meniadministratora.h"
#include "formabazapitanja.h"
#include "../zajednicko/formanijenapravljena.h"

MeniAdministratora::MeniAdministratora(PitanjeServis &pitanjeServis)
    : Meni("Glavni meni administratora", "Odjava"), pitanjeServis(pitanjeServis)
{
    dodajStavku("Upravljanje nalozima zaposlenih");
    dodajStavku("Upravljanje vozilima");
    dodajStavku("Upravljanje bazom pitanja");
    dodajStavku("Pregled izvještaja i statistike");
    dodajStavku("Podešavanje parametara sistema");
    dodajStavku("Promjena lozinke");
}

void MeniAdministratora::izvrsi(int izbor)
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
        FormaBazaPitanja(pitanjeServis).prikazi();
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
