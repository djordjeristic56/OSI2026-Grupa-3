#include "csvfajl.h"
#include <filesystem>
#include <fstream>
#include <stdexcept>

std::vector<std::string> CsvFajl::podijeli(const std::string &red, std::size_t najvise)
{
    std::vector<std::string> polja;
    std::size_t pocetak = 0;
    std::size_t kraj = red.find(';', pocetak);

    while (kraj != std::string::npos && (najvise == 0 || polja.size() + 1 < najvise))
    {
        polja.push_back(red.substr(pocetak, kraj - pocetak));
        pocetak = kraj + 1;
        kraj = red.find(';', pocetak);
    }

    polja.push_back(red.substr(pocetak));
    return polja;
}

std::vector<std::vector<std::string>> CsvFajl::procitaj(const std::string &putanja, const std::string &zaglavlje)
{
    std::vector<std::vector<std::string>> svi;

    std::ifstream fajl(putanja);
    if (!fajl)
    {
        throw std::runtime_error("Greška pri čitanju fajla: " + putanja);
    }

    std::vector<std::string> kolone = podijeli(zaglavlje);
    std::size_t najvise = 0;
    if (kolone.back() == "lozinka") // lozinka smije imati ; u sebi
    {
        najvise = kolone.size();
    }

    std::string red;
    while (std::getline(fajl, red))
    {
        if (!red.empty() && red.back() == '\r')
        {
            red.pop_back();
        }
        svi.push_back(podijeli(red, najvise));
    }

    if (svi.empty() || svi[0] != kolone)
    {
        throw std::runtime_error("Oštećen fajl: " + putanja);
    }

    for (const std::vector<std::string> &polja : svi)
    {
        if (polja.size() != kolone.size())
        {
            throw std::runtime_error("Oštećen fajl: " + putanja);
        }
    }

    svi.erase(svi.begin()); // zaglavlje nije zapis

    return svi;
}

std::string CsvFajl::spoji(const std::vector<std::string> &polja)
{
    std::string red;
    for (std::size_t i = 0; i < polja.size(); i++)
    {
        if (i > 0)
        {
            red += ';';
        }
        red += polja[i];
    }
    return red;
}

void CsvFajl::upisi(const std::string &putanja, const std::string &zaglavlje, const std::vector<std::vector<std::string>> &zapisi)
{
    std::vector<std::string> kolone = podijeli(zaglavlje);
    for (const std::vector<std::string> &polja : zapisi)
    {
        if (!ispravanZapis(polja, kolone))
        {
            throw std::runtime_error("Greška pri upisu fajla: " + putanja);
        }
    }

    std::string privremeni = putanja + ".tmp";
    std::ofstream fajl(privremeni);
    if (!fajl)
    {
        throw std::runtime_error("Greška pri upisu fajla: " + putanja);
    }

    fajl << zaglavlje << '\n';
    for (std::size_t i = 0; i < zapisi.size(); i++)
    {
        fajl << spoji(zapisi[i]) << '\n';
    }

    std::error_code greskaBrisanja; // brisanje ne smije baciti svoju gresku umjesto nase
    fajl.close();
    if (!fajl)
    {
        std::filesystem::remove(privremeni, greskaBrisanja);
        throw std::runtime_error("Greška pri upisu fajla: " + putanja);
    }

    std::error_code greska;
    std::filesystem::rename(privremeni, putanja, greska);
    if (greska)
    {
        std::filesystem::remove(privremeni, greskaBrisanja);
        throw std::runtime_error("Greška pri upisu fajla: " + putanja);
    }
}

void CsvFajl::napraviAkoNePostoji(const std::string &putanja, const std::string &zaglavlje)
{
    if (!std::filesystem::exists(putanja))
    {
        upisi(putanja, zaglavlje, {});
    }
}

bool CsvFajl::dozvoljenTekst(const std::string &tekst)
{
    return (tekst.find_first_of(";\n\r") == std::string::npos);
}

bool CsvFajl::ispravanZapis(const std::vector<std::string> &polja, const std::vector<std::string> &kolone)
{
    if (polja.size() != kolone.size())
    {
        return false;
    }
    for (std::size_t i = 0; i < polja.size(); i++)
    {
        if (kolone[i] == "lozinka")
        {
            if (polja[i].find_first_of("\n\r") != std::string::npos)
            {
                return false;
            }
        }
        else
        {
            if (!dozvoljenTekst(polja[i]))
            {
                return false;
            }
        }
    }
    return true;
}