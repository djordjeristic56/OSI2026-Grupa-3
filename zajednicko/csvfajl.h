#pragma once
#include <string>
#include <vector>

class CsvFajl
{
public:
    static std::vector<std::string> podijeli(const std::string &red, std::size_t najvise = 0); // dijeli red na polja po ; (0 je bez ogranicenja)
    static std::vector<std::vector<std::string>> procitaj(const std::string &putanja, const std::string &zaglavlje); // svi zapisi, bez zaglavlja
};
