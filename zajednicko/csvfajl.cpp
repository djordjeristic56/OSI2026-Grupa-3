#include "csvfajl.h"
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
