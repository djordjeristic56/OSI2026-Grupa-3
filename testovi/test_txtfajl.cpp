#include "testovi.h"
#include "../zajednicko/txtfajl.h"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>

// Pokrece se iz glavnog foldera, jer TxtFajl upisuje u folder dokumenti
void testoviTxtFajl()
{
    std::string naziv = "test_txtfajl_privremeni.txt";
    std::string putanja = "dokumenti/" + naziv;
    std::string tekst = "Kandidat: Đorđe Šćekić\nIznos: 250,00 KM\n";

    TxtFajl::sacuvaj(naziv, tekst);
    std::stringstream procitano;
    {
        std::ifstream fajl(putanja);
        procitano << fajl.rdbuf();
    }
    std::filesystem::remove(putanja);
    provjeriJednako("sacuvaj: tekst s nasim slovima", procitano.str(), tekst);

    std::string poruka;
    try
    {
        TxtFajl::sacuvaj("nema_foldera/potvrda.txt", tekst);
    }
    catch (const std::runtime_error &greska)
    {
        poruka = greska.what();
    }
    provjeriJednako("sacuvaj: greska s nazivom fajla", poruka, "Greška pri upisu fajla: dokumenti/nema_foldera/potvrda.txt");
}
