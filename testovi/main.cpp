#include "testovi.h"

#include <exception>

static int proslo = 0;
static int palo = 0;

void provjeri(const std::string& naziv, bool uslov)
{
    if (uslov)
    {
        proslo++;
        std::cout << "  [OK]   " << naziv << std::endl;
    }
    else
    {
        palo++;
        std::cout << "  [PAO]  " << naziv << std::endl;
    }
}

// Izuzetak u jednoj grupi se broji kao pad, a ostale grupe se i dalje pokrecu.
static void pokreni(const std::string& grupa, void (*testovi)())
{
    std::cout << grupa << std::endl;
    try
    {
        testovi();
    }
    catch (const std::exception& greska)
    {
        provjeri(std::string("neocekivan izuzetak: ") + greska.what(), false);
    }
    catch (...)
    {
        provjeri("neocekivan izuzetak", false);
    }
    std::cout << std::endl;
}

int main()
{
    pokreni("CezarovaSifra", testoviCezarovaSifra);
    pokreni("Konfiguracija", testoviKonfiguracija);
    pokreni("Novac", testoviNovac);
    pokreni("FinansijeServis", testoviFinansijeServis);
    pokreni("Datum", testoviDatum);
    pokreni("Vrijeme", testoviVrijeme);
    pokreni("CsvFajl", testoviCsvFajl);
    pokreni("TxtFajl", testoviTxtFajl);
    pokreni("Zakljucavanje", testoviZakljucavanje);
    pokreni("Modeli", testoviModeli);

    std::cout << "Proslo: " << proslo << ", palo: " << palo << std::endl;
    return palo == 0 ? 0 : 1;
}
