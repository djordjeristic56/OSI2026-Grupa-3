// Rucna proba nasih slova u pravoj Windows konzoli.
#include "../../zajednicko/konzola.h"
#include <iostream>

int main()
{
    Konzola::pripremi();
    Konzola::ocisti();
    std::cout << "Ispis: č ć ž š đ Č Ć Ž Š Đ" << std::endl;

    std::string tekst;
    while (Konzola::unesiTekst("Unesite tekst (0 za kraj):", tekst))
    {
        std::cout << "Uneseno: " << tekst << " (slova: " << Konzola::duzina(tekst) << ")" << std::endl;
    }
    return 0;
}
