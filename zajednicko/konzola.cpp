#include "konzola.h"
#include "datum.h"
#include "novac.h"
#include <iostream>
#include <stdexcept>

#ifdef _WIN32
#include <windows.h>
#include <cstdlib>

// Cita red iz Windows konzole kao UTF-16 i pretvara ga u UTF-8, jer cin tu gubi nasa slova.
static std::string ucitajIzKonzole(HANDLE ulaz)
{
    std::wstring red;
    while (red.empty() || red.back() != L'\n')
    {
        wchar_t dio[4096]; // Windows skrati red koji je duzi od ovoga
        DWORD procitano = 0;
        if (!ReadConsoleW(ulaz, dio, 4096, &procitano, nullptr) || procitano == 0)
            throw std::runtime_error("Unos je prekinut.");
        red.append(dio, procitano);
    }
    while (!red.empty() && (red.back() == L'\n' || red.back() == L'\r'))
        red.pop_back();
    if (red.empty())
        return "";

    int sirina = static_cast<int>(red.size());
    int bajtova = WideCharToMultiByte(CP_UTF8, 0, red.data(), sirina, nullptr, 0, nullptr, nullptr);
    std::string tekst(bajtova, '\0');
    WideCharToMultiByte(CP_UTF8, 0, red.data(), sirina, &tekst[0], bajtova, nullptr, nullptr);
    return tekst;
}
#endif

void Konzola::pripremi()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
}

void Konzola::ocisti()
{
#ifdef _WIN32
    std::cout.flush();
    std::system("cls");
#else
    std::cout << "\033[2J\033[H" << std::flush;
#endif
}

int Konzola::duzina(const std::string &tekst)
{
    int broj = 0;
    for (unsigned char bajt : tekst)
    {
        if ((bajt & 0xC0) != 0x80)
            broj++;
    }
    return broj;
}

std::string Konzola::ucitajRed(const std::string &poruka)
{
    std::cout << poruka << " " << std::flush;

#ifdef _WIN32
    HANDLE ulaz = GetStdHandle(STD_INPUT_HANDLE);
    DWORD rezim = 0;
    if (GetConsoleMode(ulaz, &rezim))
        return ucitajIzKonzole(ulaz);
#endif

    std::string povratni;
    if (!std::getline(std::cin, povratni))
        throw std::runtime_error("Unos je prekinut.");
    return povratni;
}

bool brProvjera(const std::string &br)
{
    for (char s : br)
    {
        if (s > '9' || s < '0')
            return false;
    }
    return true;
}

bool Konzola::unesiBroj(const std::string &poruka, int najmanje, int najvise, int &broj)
{
    while (true)
    {
        std::string uneseni = Konzola::ucitajRed(poruka);
        if (uneseni.empty())
        {
            std::cout << "Niste ništa unijeli!" << std::endl;
            continue;
        }
        if (uneseni.length() > 9)
        {
            std::cout << "Broj je previše dug!" << std::endl;
            continue;
        }
        if (!brProvjera(uneseni))
        {
            std::cout << "Nisu unesene samo cifre!" << std::endl;
            continue;
        }
        int uneseniBroj = std::stoi(uneseni);
        if (uneseniBroj == 0 && najmanje > 0)
        {
            return false;
        }
        if (uneseniBroj > najvise || uneseniBroj < najmanje)
        {
            std::cout << "Unesite broj od " << najmanje << " do " << najvise << "." << std::endl;
            continue;
        }
        broj = uneseniBroj;
        return true;
    }
}

bool Konzola::unesiTekst(const std::string &poruka, std::string &tekst)
{
    while (true)
    {
        std::string uneseni = Konzola::ucitajRed(poruka);
        if (uneseni.find_first_not_of(' ') == std::string::npos)
        {
            std::cout << "Niste ništa unijeli!" << std::endl;
            continue;
        }
        if (uneseni == "0")
        {
            return false;
        }
        if (uneseni.find(';') != std::string::npos)
        {
            std::cout << "Tekst ne smije sadržati znak ;" << std::endl;
            continue;
        }
        tekst = uneseni;
        return true;
    }
}

bool Konzola::unesiDatum(const std::string &poruka, Datum &datum)
{
    while (true)
    {
        std::string uneseni = Konzola::ucitajRed(poruka);
        if (uneseni.empty())
        {
            std::cout << "Niste ništa unijeli!" << std::endl;
            continue;
        }
        if (uneseni == "0")
        {
            return false;
        }
        if (!Datum::izTeksta(uneseni, datum))
        {
            std::cout << "Datum nije ispravan! Unesite ga u obliku DD.MM.GGGG., npr. 05.01.2027." << std::endl;
            continue;
        }
        return true;
    }
}

bool Konzola::unesiIznos(const std::string &poruka, Novac &iznos)
{
    while (true)
    {
        std::string uneseni = Konzola::ucitajRed(poruka);
        if (uneseni.empty())
        {
            std::cout << "Niste ništa unijeli!" << std::endl;
            continue;
        }
        if (uneseni == "0")
        {
            return false;
        }
        if (!Novac::izTeksta(uneseni, iznos))
        {
            std::cout << "Iznos nije ispravan! Unesite ga u KM, npr. 250 ili 250,50." << std::endl;
            continue;
        }
        return true;
    }
}