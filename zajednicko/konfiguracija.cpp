#include "konfiguracija.h"
#include <filesystem>
#include <fstream>
#include <stdexcept>

// Istim redom kao u enumu Parametar
static const std::vector<std::string> NAZIVI = {
    "CIJENA_OBUKE_A",
    "CIJENA_OBUKE_B",
    "CIJENA_OBUKE_C",
    "CIJENA_OBUKE_D",
    "CIJENA_DODATNOG_CASA",
    "MAX_BROJ_RATA",
    "MIN_CASOVA_TEORIJE",
    "MIN_CASOVA_PRVE_POMOCI",
    "MIN_CASOVA_VOZNJE",
    "BROJ_PITANJA_TESTA",
    "PRAG_PROLAZNOSTI",
    "DANI_DO_PONOVNE_PRIJAVE",
    "TAKSA_PONOVNI_IZLAZAK",
    "POCETAK_RADA",
    "KRAJ_RADA"};

// Mjesto parametra u listi naziva i u listi vrijednosti
static int mjesto(Parametar parametar)
{
    return static_cast<int>(parametar);
}

static bool jeVrijeme(Parametar parametar)
{
    return parametar == Parametar::POCETAK_RADA || parametar == Parametar::KRAJ_RADA;
}

// Samo cifre, najvise 9 da broj stane u int, i bez nule na pocetku
static bool ispravanBroj(const std::string &tekst)
{
    if (tekst.empty() || tekst.length() > 9)
        return false;
    for (char znak : tekst)
    {
        if (znak < '0' || znak > '9')
            return false;
    }
    return tekst == "0" || tekst[0] != '0';
}

// Provjerava jednu vrijednost. Da li je pocetak rada prije kraja provjerava se posebno
static bool ispravnaVrijednost(Parametar parametar, const std::string &vrijednost)
{
    if (jeVrijeme(parametar))
    {
        Vrijeme vrijeme;
        return Vrijeme::izTeksta(vrijednost, vrijeme);
    }

    if (!ispravanBroj(vrijednost))
        return false;

    int broj = std::stoi(vrijednost);
    if (parametar == Parametar::MAX_BROJ_RATA)
        return broj >= 2;
    if (parametar == Parametar::BROJ_PITANJA_TESTA)
        return broj >= 1;
    if (parametar == Parametar::PRAG_PROLAZNOSTI)
        return broj >= 1 && broj <= 100;
    return true; // ostali mogu biti od 0, a negativan broj je vec odbijen
}

Konfiguracija::Konfiguracija()
    : vrijednosti{
          "80000",  // CIJENA_OBUKE_A
          "120000", // CIJENA_OBUKE_B
          "150000", // CIJENA_OBUKE_C
          "200000", // CIJENA_OBUKE_D
          "3000",   // CIJENA_DODATNOG_CASA
          "6",      // MAX_BROJ_RATA
          "40",     // MIN_CASOVA_TEORIJE
          "9",      // MIN_CASOVA_PRVE_POMOCI
          "35",     // MIN_CASOVA_VOZNJE
          "20",     // BROJ_PITANJA_TESTA
          "90",     // PRAG_PROLAZNOSTI
          "15",     // DANI_DO_PONOVNE_PRIJAVE
          "5000",   // TAKSA_PONOVNI_IZLAZAK
          "08:00",  // POCETAK_RADA
          "20:00"}  // KRAJ_RADA
{
}

bool Konfiguracija::pocetakPrijeKraja() const
{
    return getVrijeme(Parametar::POCETAK_RADA) < getVrijeme(Parametar::KRAJ_RADA);
}

Konfiguracija Konfiguracija::ucitaj(const std::string &putanja)
{
    Konfiguracija konfiguracija;

    std::error_code greska;
    bool postoji = std::filesystem::exists(putanja, greska);
    if (greska) // ne zna se da li fajl postoji, pa se ne smije praviti novi
        throw std::runtime_error("Greška pri čitanju fajla: " + putanja);
    if (!postoji)
    {
        konfiguracija.sacuvaj(putanja);
        return konfiguracija;
    }

    std::ifstream fajl(putanja);
    if (!fajl)
        throw std::runtime_error("Greška pri čitanju fajla: " + putanja);

    std::vector<bool> procitan(NAZIVI.size(), false);
    std::string red;
    while (std::getline(fajl, red))
    {
        if (!red.empty() && red.back() == '\r')
            red.pop_back();

        std::size_t znak = red.find('=');
        if (znak == std::string::npos) // ovdje spada i prazan red
            throw std::runtime_error("Oštećen fajl: " + putanja);
        std::string nazivParametra = red.substr(0, znak);
        std::string vrijednost = red.substr(znak + 1);

        std::size_t i = 0;
        while (i < NAZIVI.size() && NAZIVI[i] != nazivParametra)
            i++;

        // nepoznat, ponovljen ili neispravna vrijednost
        if (i == NAZIVI.size() || procitan[i] || !ispravnaVrijednost(static_cast<Parametar>(i), vrijednost))
            throw std::runtime_error("Oštećen fajl: " + putanja);

        konfiguracija.vrijednosti[i] = vrijednost;
        procitan[i] = true;
    }
    if (fajl.bad()) // citanje je prekinuto, a nije dosao kraj fajla
        throw std::runtime_error("Greška pri čitanju fajla: " + putanja);

    for (bool jeProcitan : procitan)
    {
        if (!jeProcitan)
            throw std::runtime_error("Oštećen fajl: " + putanja);
    }

    // Tek sada, jer su do kraja citanja u objektu i neke pocetne vrijednosti
    if (!konfiguracija.pocetakPrijeKraja())
        throw std::runtime_error("Oštećen fajl: " + putanja);

    return konfiguracija;
}

void Konfiguracija::sacuvaj(const std::string &putanja) const
{
    std::string privremeni = putanja + ".tmp";
    std::ofstream fajl(privremeni);
    if (!fajl)
        throw std::runtime_error("Greška pri upisu fajla: " + putanja);

    for (std::size_t i = 0; i < NAZIVI.size(); i++)
        fajl << NAZIVI[i] << '=' << vrijednosti[i] << '\n';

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

int Konfiguracija::getBroj(Parametar parametar) const
{
    if (jeVrijeme(parametar))
        throw std::invalid_argument("Parametar nije broj.");
    return std::stoi(vrijednosti[mjesto(parametar)]);
}

Vrijeme Konfiguracija::getVrijeme(Parametar parametar) const
{
    if (!jeVrijeme(parametar))
        throw std::invalid_argument("Parametar nije vrijeme.");

    Vrijeme vrijeme;
    Vrijeme::izTeksta(vrijednosti[mjesto(parametar)], vrijeme); // uvijek uspije, jer se cuvaju samo ispravne vrijednosti
    return vrijeme;
}

std::string Konfiguracija::getTekst(Parametar parametar) const
{
    return vrijednosti[mjesto(parametar)];
}

int Konfiguracija::cijenaObuke(Kategorija kategorija) const
{
    if (kategorija == Kategorija::A)
        return getBroj(Parametar::CIJENA_OBUKE_A);
    if (kategorija == Kategorija::B)
        return getBroj(Parametar::CIJENA_OBUKE_B);
    if (kategorija == Kategorija::C)
        return getBroj(Parametar::CIJENA_OBUKE_C);
    return getBroj(Parametar::CIJENA_OBUKE_D);
}

std::string Konfiguracija::naziv(Parametar parametar)
{
    return NAZIVI[mjesto(parametar)];
}

bool Konfiguracija::postavi(Parametar parametar, const std::string &vrijednost)
{
    if (!ispravnaVrijednost(parametar, vrijednost))
        return false;

    std::string stara = vrijednosti[mjesto(parametar)];
    vrijednosti[mjesto(parametar)] = vrijednost;
    if (!pocetakPrijeKraja())
    {
        vrijednosti[mjesto(parametar)] = stara;
        return false;
    }
    return true;
}
