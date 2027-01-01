#pragma once
#include <string>
#include <vector>

class CsvFajl
{
private:
    static bool ispravanZapis(const std::vector<std::string> &polja, const std::vector<std::string> &kolone); // false ako se zapis ne bi mogao ponovo procitati

public:
    static std::vector<std::string> podijeli(const std::string &red, std::size_t najvise = 0);                                        // dijeli red na polja po ; (0 je bez ogranicenja)
    static std::vector<std::vector<std::string>> procitaj(const std::string &putanja, const std::string &zaglavlje);                  // svi zapisi, bez zaglavlja
    static std::string spoji(const std::vector<std::string> &polja);                                                                  // spaja polja u jedan red
    static void upisi(const std::string &putanja, const std::string &zaglavlje, const std::vector<std::vector<std::string>> &zapisi); // mijenja cijeli fajl
    static void napraviAkoNePostoji(const std::string &putanja, const std::string &zaglavlje);                                        // prazan fajl sa zaglavljem
    static bool dozvoljenTekst(const std::string &tekst);                                                                             // false ako ima ; ili novi red
};
