#include "testovi.h"
#include "../zajednicko/cezarovasifra.h"

void testoviCezarovaSifra()
{
    // Obicna lozinka
    provjeriJednako("sifruj admin123", CezarovaSifra::sifruj("admin123"), "dgplq456");
    provjeriJednako("desifruj dgplq456", CezarovaSifra::desifruj("dgplq456"), "admin123");

    // Kraj opsega: poslije znaka 126 (~) ide znak 32 (razmak)
    provjeriJednako("sifruj | daje razmak", CezarovaSifra::sifruj("|"), " ");
    provjeriJednako("sifruj } daje !", CezarovaSifra::sifruj("}"), "!");
    provjeriJednako("sifruj ~ daje \"", CezarovaSifra::sifruj("~"), "\"");
    provjeriJednako("desifruj kraj opsega", CezarovaSifra::desifruj(" !\""), "|}~");

    // Prazan tekst
    provjeriJednako("sifruj prazan tekst", CezarovaSifra::sifruj(""), "");
    provjeriJednako("desifruj prazan tekst", CezarovaSifra::desifruj(""), "");

    // Sifrovanje pa desifrovanje vraca isti tekst, za sve znakove od 32 do 126
    std::string svi;
    for (int znak = 32; znak <= 126; znak++)
        svi += static_cast<char>(znak);

    std::string sifrovano = CezarovaSifra::sifruj(svi);
    provjeri("sifrovani tekst se razlikuje", sifrovano != svi);
    provjeriJednako("sifruj pa desifruj svih 95 znakova", CezarovaSifra::desifruj(sifrovano), svi);
}
