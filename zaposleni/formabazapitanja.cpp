#include "formabazapitanja.h"
#include "../zajednicko/konzola.h"
#include <iostream>

FormaBazaPitanja::FormaBazaPitanja(PitanjeServis &servis) : servis(servis)
{
}

// Poslije uspjesne radnje ponovo nudi izbor, a 0 na bilo kojem koraku vraca u glavni meni
void FormaBazaPitanja::prikazi()
{
    bool nastavi = true;
    while (nastavi)
    {
        std::cout << std::endl;
        std::cout << "Upravljanje bazom pitanja" << std::endl;
        std::cout << "1. Novo pitanje" << std::endl;
        std::cout << "2. Pregled pitanja" << std::endl;
        std::cout << "3. Izmjena pitanja" << std::endl;
        std::cout << "4. Deaktivacija pitanja" << std::endl;
        std::cout << "0. Nazad" << std::endl;

        int izbor = 0;
        if (!Konzola::unesiBroj("Izaberi opciju:", 1, 4, izbor))
            return;

        switch (izbor)
        {
        case 1:
            nastavi = novoPitanje();
            break;
        case 2:
            nastavi = pregledPitanja();
            break;
        case 3:
            nastavi = izmjenaPitanja();
            break;
        case 4:
            nastavi = deaktivacijaPitanja();
            break;
        }
    }
}

bool FormaBazaPitanja::novoPitanje()
{
    Unos unos;
    if (!izaberiOblast(true, unos.oblast) || !unesiPodatke(unos))
        return false;

    int id = servis.dodaj(unos.oblast, unos.tekst, unos.odgovori, unos.tacanOdgovor, unos.bodovi);
    std::cout << "Pitanje je sačuvano. Oznaka: " << id << "." << std::endl;
    return true;
}

bool FormaBazaPitanja::pregledPitanja()
{
    if (servis.oblasti().empty())
    {
        std::cout << "U bazi još nema pitanja." << std::endl;
        return true;
    }

    std::string oblast;
    if (!izaberiOblast(false, oblast))
        return false;

    std::cout << std::endl;
    std::cout << oblast << std::endl;
    for (const Pitanje &pitanje : servis.pitanjaOblasti(oblast))
    {
        std::cout << pitanje.getId() << " | " << status(pitanje) << " | " << pitanje.getTekst() << std::endl;
    }
    return true;
}

bool FormaBazaPitanja::izmjenaPitanja()
{
    int id = 0;
    if (!izaberiPitanje(id))
        return false;

    std::cout << "Unesite nove podatke." << std::endl;
    Unos unos;
    if (!izaberiOblast(true, unos.oblast) || !unesiPodatke(unos))
        return false;

    int noviId = servis.izmijeni(id, unos.oblast, unos.tekst, unos.odgovori, unos.tacanOdgovor, unos.bodovi);
    std::cout << "Izmjena je sačuvana kao pitanje " << noviId << ", koje je aktivno. Pitanje " << id
              << " je deaktivirano." << std::endl;
    return true;
}

bool FormaBazaPitanja::deaktivacijaPitanja()
{
    int id = 0;
    if (!izaberiPitanje(id))
        return false;
    if (!servis.nadji(id).getAktivno())
    {
        std::cout << "Pitanje je već deaktivirano." << std::endl;
        return true;
    }
    if (!potvrdi("Da li sigurno želite deaktivirati ovo pitanje? (D/N):"))
        return false;

    servis.deaktiviraj(id);
    std::cout << "Pitanje " << id << " je deaktivirano." << std::endl;
    return true;
}

bool FormaBazaPitanja::izaberiOblast(bool mozeNova, std::string &oblast)
{
    std::vector<std::string> oblasti = servis.oblasti();
    int brojOblasti = static_cast<int>(oblasti.size());

    std::cout << std::endl;
    std::cout << "Oblasti (0 za odustajanje)" << std::endl;
    for (int i = 0; i < brojOblasti; i++)
        std::cout << i + 1 << ". " << oblasti[i] << std::endl;
    if (mozeNova)
        std::cout << brojOblasti + 1 << ". Nova oblast" << std::endl;

    int najvise = mozeNova ? brojOblasti + 1 : brojOblasti;
    int izbor = 0;
    if (!Konzola::unesiBroj("Izaberi oblast:", 1, najvise, izbor))
        return false;
    if (izbor == brojOblasti + 1)
        return Konzola::unesiTekst("Naziv nove oblasti:", oblast);

    oblast = oblasti[izbor - 1];
    return true;
}

bool FormaBazaPitanja::izaberiPitanje(int &id)
{
    while (true)
    {
        int unesena = 0;
        if (!Konzola::unesiBroj("Oznaka pitanja (0 za odustajanje):", 1, 999999999, unesena))
            return false;
        if (!servis.postoji(unesena))
        {
            std::cout << "Pitanje s tom oznakom ne postoji." << std::endl;
            continue;
        }

        ispisiPitanje(servis.nadji(unesena));
        id = unesena;
        return true;
    }
}

bool FormaBazaPitanja::unesiPodatke(Unos &unos)
{
    while (true)
    {
        if (!Konzola::unesiTekst("Tekst pitanja:", unos.tekst))
            return false;

        int brojOdgovora = 0;
        if (!Konzola::unesiBroj("Broj ponuđenih odgovora (2 do 4):", 2, 4, brojOdgovora))
            return false;

        unos.odgovori.clear();
        for (int i = 1; i <= brojOdgovora; i++)
        {
            std::string odgovor;
            if (!Konzola::unesiTekst("Odgovor " + std::to_string(i) + ":", odgovor))
                return false;
            unos.odgovori.push_back(odgovor);
        }

        if (!Konzola::unesiBroj("Redni broj tačnog odgovora:", 1, brojOdgovora, unos.tacanOdgovor))
            return false;
        if (!Konzola::unesiBroj("Broj bodova (1 do 5):", 1, 5, unos.bodovi))
            return false;

        std::string greska = PitanjeServis::provjeri(unos.oblast, unos.tekst, unos.odgovori,
                                                     unos.tacanOdgovor, unos.bodovi);
        if (greska.empty())
            return true;
        std::cout << greska << std::endl;
    }
}

bool FormaBazaPitanja::potvrdi(const std::string &poruka)
{
    while (true)
    {
        std::string odgovor = Konzola::ucitajRed(poruka);
        if (odgovor == "D" || odgovor == "d")
            return true;
        if (odgovor == "N" || odgovor == "n" || odgovor == "0")
            return false;
        std::cout << "Unesite D ili N." << std::endl;
    }
}

std::string FormaBazaPitanja::status(const Pitanje &pitanje)
{
    return pitanje.getAktivno() ? "aktivno" : "deaktivirano";
}

void FormaBazaPitanja::ispisiPitanje(const Pitanje &pitanje)
{
    std::cout << std::endl;
    std::cout << "Pitanje " << pitanje.getId() << ", " << pitanje.getOblast()
              << ", bodovi: " << pitanje.getBodovi() << ", " << status(pitanje) << std::endl;
    std::cout << pitanje.getTekst() << std::endl;

    const std::vector<std::string> &odgovori = pitanje.getOdgovori();
    for (int i = 0; i < static_cast<int>(odgovori.size()); i++)
    {
        std::cout << "  " << i + 1 << ". " << odgovori[i];
        if (i + 1 == pitanje.getTacanOdgovor())
            std::cout << " (tačan)";
        std::cout << std::endl;
    }
}
