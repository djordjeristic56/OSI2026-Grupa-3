#include "testovi.h"
#include "../zajednicko/zakljucavanje.h"

#include <chrono>
#include <filesystem>
#include <stdexcept>

// Vrati poruku greske pri zakljucavanju, ili prazan tekst ako greske nema
static std::string greskaZakljucavanja(const std::string &folder, std::chrono::seconds zaostaoPoslije = std::chrono::seconds(60))
{
    try
    {
        Zakljucavanje brava(folder, zaostaoPoslije);
    }
    catch (const std::runtime_error &greska)
    {
        return greska.what();
    }
    return "";
}

static void testSlobodno(const std::string &folder)
{
    std::string zakljucano = folder + "/zakljucano";
    {
        Zakljucavanje brava(folder);
        provjeri("slobodno: folder zakljucano postoji dok traje zakljucavanje", std::filesystem::exists(zakljucano));
    }
    provjeri("slobodno: poslije otkljucavanja folder ne postoji", !std::filesystem::exists(zakljucano));
    provjeriJednako("slobodno: moze se zakljucati ponovo", greskaZakljucavanja(folder), "");
}

// Folder zakljucano pravi test, kao da ga je napravio drugi program
static void testZauzeto(const std::string &folder)
{
    std::string zakljucano = folder + "/zakljucano";
    std::filesystem::create_directory(zakljucano);

    std::chrono::steady_clock::time_point pocetak = std::chrono::steady_clock::now();
    std::string greska = greskaZakljucavanja(folder);
    std::chrono::steady_clock::duration trajanje = std::chrono::steady_clock::now() - pocetak;

    provjeri("zauzeto: baca gresku", !greska.empty());
    provjeri("zauzeto: ceka oko 5 sekundi", trajanje >= std::chrono::milliseconds(4500) && trajanje < std::chrono::seconds(7));
    provjeri("zauzeto: tudje zakljucavanje ostaje", std::filesystem::exists(zakljucano));

    std::filesystem::remove(zakljucano);
}

// Folder ovdje zaostane vec poslije 1 sekunde, da test ne traje 60 sekundi
static void testZaostalo(const std::string &folder)
{
    std::string zakljucano = folder + "/zakljucano";
    std::filesystem::create_directory(zakljucano);

    provjeriJednako("zaostalo: brise se i zakljucavanje uspije", greskaZakljucavanja(folder, std::chrono::seconds(1)), "");
    provjeri("zaostalo: poslije otkljucavanja folder ne postoji", !std::filesystem::exists(zakljucano));

    std::filesystem::remove(zakljucano);
}

void testoviZakljucavanje()
{
    // Fajlovi za testove idu u privremeni folder, da se ne dira folder podaci
    std::filesystem::path privremeni = std::filesystem::temp_directory_path() / "osi_testovi_zakljucavanje";
    std::filesystem::remove_all(privremeni);
    std::filesystem::create_directories(privremeni);
    std::string folder = privremeni.string();

    testSlobodno(folder);
    testZauzeto(folder);
    testZaostalo(folder);

    std::filesystem::remove_all(privremeni);
}
