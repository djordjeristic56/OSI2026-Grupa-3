#pragma once
#include <string>

class CezarovaSifra {
public:
    static std::string sifruj(const std::string& tekst);
    static std::string desifruj(const std::string& tekst);
};