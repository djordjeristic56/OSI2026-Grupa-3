#include "testovi.h"
#include "../zajednicko/konfiguracija.h"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>

// Kako fajl s pocetnim vrijednostima mora izgledati, prema dokumenti/format-fajlova.md
static const std::string POCETNI_SADRZAJ =
    "CIJENA_OBUKE_A=80000\n"
    "CIJENA_OBUKE_B=120000\n"
    "CIJENA_OBUKE_C=150000\n"
    "CIJENA_OBUKE_D=200000\n"
    "CIJENA_DODATNOG_CASA=3000\n"
    "MAX_BROJ_RATA=6\n"
    "MIN_CASOVA_TEORIJE=40\n"
    "MIN_CASOVA_PRVE_POMOCI=9\n"
    "MIN_CASOVA_VOZNJE=35\n"
    "BROJ_PITANJA_TESTA=20\n"
    "PRAG_PROLAZNOSTI=90\n"
    "DANI_DO_PONOVNE_PRIJAVE=15\n"
    "TAKSA_PONOVNI_IZLAZAK=5000\n"
    "POCETAK_RADA=08:00\n"
    "KRAJ_RADA=20:00\n";

// Upise tekst u fajl tacno kako je zadan
static void napraviFajl(const std::string &putanja, const std::string &sadrzaj)
{
    std::ofstream fajl(putanja, std::ios::binary);
    fajl << sadrzaj;
}

// Vrati cijeli sadrzaj fajla, tacno kako pise na disku
static std::string sadrzajFajla(const std::string &putanja)
{
    std::ifstream fajl(putanja, std::ios::binary);
    std::stringstream tekst;
    tekst << fajl.rdbuf();
    return tekst.str();
}

// Vrati tekst u kojem je jedan dio zamijenjen drugim
static std::string zamijeni(std::string tekst, const std::string &staro, const std::string &novo)
{
    return tekst.replace(tekst.find(staro), staro.length(), novo);
}

// Vrati tekst bez znaka \r, jer Windows pri upisu na kraj reda dodaje \r
static std::string bezR(const std::string &tekst)
{
    std::string novi;
    for (char znak : tekst)
    {
        if (znak != '\r')
            novi += znak;
    }
    return novi;
}

// Vrati poruku greske pri citanju, ili prazan tekst ako greske nema
static std::string greskaCitanja(const std::string &putanja)
{
    try
    {
        Konfiguracija::ucitaj(putanja);
    }
    catch (const std::runtime_error &greska)
    {
        return greska.what();
    }
    return "";
}

// Vrati poruku greske pri upisu, ili prazan tekst ako greske nema
static std::string greskaUpisa(const std::string &putanja)
{
    try
    {
        Konfiguracija().sacuvaj(putanja);
    }
    catch (const std::runtime_error &greska)
    {
        return greska.what();
    }
    return "";
}

static void testoviPocetnihVrijednosti(const std::string &folder)
{
    std::string putanja = folder + "/nova.txt";
    Konfiguracija konfiguracija = Konfiguracija::ucitaj(putanja);

    provjeriJednako("fajl ne postoji: napravi se sa svih 15 redova", bezR(sadrzajFajla(putanja)), POCETNI_SADRZAJ);
    provjeri("fajl ne postoji: .tmp ne ostaje", !std::filesystem::exists(putanja + ".tmp"));

    std::string vraceno;
    for (int i = 0; i < 15; i++)
    {
        Parametar parametar = static_cast<Parametar>(i);
        vraceno += Konfiguracija::naziv(parametar) + "=" + konfiguracija.getTekst(parametar) + "\n";
    }
    provjeriJednako("fajl ne postoji: vrijednosti su pocetne", vraceno, POCETNI_SADRZAJ);
    provjeriJednako("napravljeni fajl se moze ucitati", greskaCitanja(putanja), "");

    provjeriJednako("getBroj: najveci broj rata", konfiguracija.getBroj(Parametar::MAX_BROJ_RATA), 6);
    provjeriJednako("getBroj: taksa u feninzima", konfiguracija.getBroj(Parametar::TAKSA_PONOVNI_IZLAZAK), 5000);
    provjeriJednako("getVrijeme: pocetak rada", konfiguracija.getVrijeme(Parametar::POCETAK_RADA).uTekst(), "08:00");
    provjeriJednako("getVrijeme: kraj rada", konfiguracija.getVrijeme(Parametar::KRAJ_RADA).uTekst(), "20:00");

    provjeriJednako("cijena obuke A", konfiguracija.cijenaObuke(Kategorija::A), 80000);
    provjeriJednako("cijena obuke B", konfiguracija.cijenaObuke(Kategorija::B), 120000);
    provjeriJednako("cijena obuke C", konfiguracija.cijenaObuke(Kategorija::C), 150000);
    provjeriJednako("cijena obuke D", konfiguracija.cijenaObuke(Kategorija::D), 200000);
}

static void testoviPogresneVrste()
{
    Konfiguracija konfiguracija;

    bool odbijeno = false;
    try
    {
        konfiguracija.getBroj(Parametar::POCETAK_RADA);
    }
    catch (const std::invalid_argument &)
    {
        odbijeno = true;
    }
    provjeri("getBroj: odbija vrijeme", odbijeno);

    odbijeno = false;
    try
    {
        konfiguracija.getVrijeme(Parametar::MAX_BROJ_RATA);
    }
    catch (const std::invalid_argument &)
    {
        odbijeno = true;
    }
    provjeri("getVrijeme: odbija broj", odbijeno);
}

static void testoviIspravnogFajla(const std::string &folder)
{
    std::string putanja = folder + "/ispravna.txt";

    std::string sadrzaj = zamijeni(POCETNI_SADRZAJ, "CIJENA_OBUKE_B=120000", "CIJENA_OBUKE_B=130000");
    sadrzaj = zamijeni(sadrzaj, "PRAG_PROLAZNOSTI=90", "PRAG_PROLAZNOSTI=85");
    napraviFajl(putanja, sadrzaj);
    Konfiguracija konfiguracija = Konfiguracija::ucitaj(putanja);
    provjeriJednako("izmijenjena cijena", konfiguracija.cijenaObuke(Kategorija::B), 130000);
    provjeriJednako("izmijenjen prag", konfiguracija.getBroj(Parametar::PRAG_PROLAZNOSTI), 85);
    provjeriJednako("ostalo je kao u fajlu", konfiguracija.getBroj(Parametar::MIN_CASOVA_VOZNJE), 35);

    // Zadnji red prebacen na pocetak
    sadrzaj = "KRAJ_RADA=19:00\n" + zamijeni(POCETNI_SADRZAJ, "KRAJ_RADA=20:00\n", "");
    napraviFajl(putanja, sadrzaj);
    konfiguracija = Konfiguracija::ucitaj(putanja);
    provjeriJednako("drugaciji redoslijed: kraj rada", konfiguracija.getTekst(Parametar::KRAJ_RADA), "19:00");
    provjeriJednako("drugaciji redoslijed: cijena A", konfiguracija.cijenaObuke(Kategorija::A), 80000);

    sadrzaj = "";
    for (char znak : zamijeni(POCETNI_SADRZAJ, "MAX_BROJ_RATA=6", "MAX_BROJ_RATA=4"))
    {
        if (znak == '\n')
            sadrzaj += '\r';
        sadrzaj += znak;
    }
    napraviFajl(putanja, sadrzaj);
    konfiguracija = Konfiguracija::ucitaj(putanja);
    provjeriJednako("\\r\\n na kraju redova: broj", konfiguracija.getTekst(Parametar::MAX_BROJ_RATA), "4");
    provjeriJednako("\\r\\n na kraju redova: vrijeme", konfiguracija.getTekst(Parametar::KRAJ_RADA), "20:00");

    sadrzaj = zamijeni(POCETNI_SADRZAJ, "POCETAK_RADA=08:00", "POCETAK_RADA=21:00");
    napraviFajl(putanja, zamijeni(sadrzaj, "KRAJ_RADA=20:00", "KRAJ_RADA=23:00"));
    konfiguracija = Konfiguracija::ucitaj(putanja);
    provjeriJednako("radno vrijeme od 21:00", konfiguracija.getTekst(Parametar::POCETAK_RADA), "21:00");
    provjeriJednako("radno vrijeme do 23:00", konfiguracija.getTekst(Parametar::KRAJ_RADA), "23:00");
}

static void provjeriOstecen(const std::string &putanja, const std::string &opis, const std::string &sadrzaj)
{
    napraviFajl(putanja, sadrzaj);
    provjeriJednako("ostecen: " + opis, greskaCitanja(putanja), "Oštećen fajl: " + putanja);
    provjeri("ostecen: " + opis + ", fajl ostaje isti", sadrzajFajla(putanja) == sadrzaj);
}

static void testoviOstecenogFajla(const std::string &folder)
{
    std::string putanja = folder + "/ostecena.txt";

    provjeriOstecen(putanja, "prazan fajl", "");
    provjeriOstecen(putanja, "parametar nedostaje", zamijeni(POCETNI_SADRZAJ, "MAX_BROJ_RATA=6\n", ""));
    provjeriOstecen(putanja, "parametar se ponavlja", POCETNI_SADRZAJ + "MAX_BROJ_RATA=6\n");
    provjeriOstecen(putanja, "nepoznat parametar", POCETNI_SADRZAJ + "CIJENA_OBUKE_E=1000\n");
    provjeriOstecen(putanja, "red bez =", zamijeni(POCETNI_SADRZAJ, "MAX_BROJ_RATA=6", "MAX_BROJ_RATA 6"));
    provjeriOstecen(putanja, "prazan red", zamijeni(POCETNI_SADRZAJ, "MAX_BROJ_RATA=6\n", "MAX_BROJ_RATA=6\n\n"));
    provjeriOstecen(putanja, "razmak oko =", zamijeni(POCETNI_SADRZAJ, "MAX_BROJ_RATA=6", "MAX_BROJ_RATA= 6"));
    provjeriOstecen(putanja, "cijena -1", zamijeni(POCETNI_SADRZAJ, "CIJENA_OBUKE_A=80000", "CIJENA_OBUKE_A=-1"));
    provjeriOstecen(putanja, "cijena abc", zamijeni(POCETNI_SADRZAJ, "CIJENA_OBUKE_A=80000", "CIJENA_OBUKE_A=abc"));
    provjeriOstecen(putanja, "prag 0", zamijeni(POCETNI_SADRZAJ, "PRAG_PROLAZNOSTI=90", "PRAG_PROLAZNOSTI=0"));
    provjeriOstecen(putanja, "prag 101", zamijeni(POCETNI_SADRZAJ, "PRAG_PROLAZNOSTI=90", "PRAG_PROLAZNOSTI=101"));
    provjeriOstecen(putanja, "pocetak poslije kraja", zamijeni(POCETNI_SADRZAJ, "POCETAK_RADA=08:00", "POCETAK_RADA=21:00"));
}

static void provjeriPrihvata(Parametar parametar, const std::string &vrijednost)
{
    Konfiguracija konfiguracija;
    bool postavljeno = konfiguracija.postavi(parametar, vrijednost);
    provjeri("postavi: " + Konfiguracija::naziv(parametar) + " prihvata [" + vrijednost + "]",
             postavljeno && konfiguracija.getTekst(parametar) == vrijednost);
}

// Poslije odbijene vrijednosti mora ostati stara
static void provjeriOdbija(Parametar parametar, const std::string &vrijednost)
{
    Konfiguracija konfiguracija;
    std::string stara = konfiguracija.getTekst(parametar);
    bool postavljeno = konfiguracija.postavi(parametar, vrijednost);
    provjeri("postavi: " + Konfiguracija::naziv(parametar) + " odbija [" + vrijednost + "]",
             !postavljeno && konfiguracija.getTekst(parametar) == stara);
}

static void testoviPostavljanja()
{
    provjeriOdbija(Parametar::PRAG_PROLAZNOSTI, "0");
    provjeriPrihvata(Parametar::PRAG_PROLAZNOSTI, "1");
    provjeriPrihvata(Parametar::PRAG_PROLAZNOSTI, "100");
    provjeriOdbija(Parametar::PRAG_PROLAZNOSTI, "101");

    provjeriOdbija(Parametar::MAX_BROJ_RATA, "1");
    provjeriPrihvata(Parametar::MAX_BROJ_RATA, "2");
    provjeriOdbija(Parametar::BROJ_PITANJA_TESTA, "0");
    provjeriPrihvata(Parametar::BROJ_PITANJA_TESTA, "1");

    provjeriPrihvata(Parametar::CIJENA_OBUKE_A, "0");
    provjeriPrihvata(Parametar::CIJENA_DODATNOG_CASA, "0");
    provjeriPrihvata(Parametar::TAKSA_PONOVNI_IZLAZAK, "0");
    provjeriPrihvata(Parametar::MIN_CASOVA_TEORIJE, "0");
    provjeriPrihvata(Parametar::MIN_CASOVA_PRVE_POMOCI, "0");
    provjeriPrihvata(Parametar::MIN_CASOVA_VOZNJE, "0");
    provjeriPrihvata(Parametar::DANI_DO_PONOVNE_PRIJAVE, "0");

    provjeriPrihvata(Parametar::CIJENA_OBUKE_A, "999999999");
    provjeriOdbija(Parametar::CIJENA_OBUKE_A, "1000000000");
    provjeriOdbija(Parametar::CIJENA_OBUKE_A, "");
    provjeriOdbija(Parametar::CIJENA_OBUKE_A, "-1");
    provjeriOdbija(Parametar::CIJENA_OBUKE_A, "+1");
    provjeriOdbija(Parametar::CIJENA_OBUKE_A, " 1");
    provjeriOdbija(Parametar::CIJENA_OBUKE_A, "007");
    provjeriOdbija(Parametar::CIJENA_OBUKE_A, "00");

    provjeriPrihvata(Parametar::POCETAK_RADA, "19:59");
    provjeriOdbija(Parametar::POCETAK_RADA, "20:00"); // jednako kraju
    provjeriOdbija(Parametar::KRAJ_RADA, "07:00");
    provjeriOdbija(Parametar::KRAJ_RADA, "24:00");
    provjeriOdbija(Parametar::POCETAK_RADA, "9:00");
}

static void testoviCuvanja(const std::string &folder)
{
    std::string putanja = folder + "/cuvanje.txt";
    Konfiguracija konfiguracija = Konfiguracija::ucitaj(putanja);

    konfiguracija.postavi(Parametar::CIJENA_OBUKE_B, "125000");
    provjeriJednako("postavi ne mijenja fajl", Konfiguracija::ucitaj(putanja).cijenaObuke(Kategorija::B), 120000);

    konfiguracija.sacuvaj(putanja);
    provjeriJednako("sacuvaj pa ucitaj daje novu vrijednost", Konfiguracija::ucitaj(putanja).cijenaObuke(Kategorija::B), 125000);
    provjeriJednako("sacuvaj mijenja samo taj red", bezR(sadrzajFajla(putanja)),
                    zamijeni(POCETNI_SADRZAJ, "CIJENA_OBUKE_B=120000", "CIJENA_OBUKE_B=125000"));
    provjeri("sacuvaj: .tmp ne ostaje", !std::filesystem::exists(putanja + ".tmp"));

    std::string losa = folder + "/nema/konfiguracija.txt";
    provjeriJednako("sacuvaj: folder ne postoji", greskaUpisa(losa), "Greška pri upisu fajla: " + losa);

    // Folder koji nije prazan ne moze se ni procitati ni zamijeniti fajlom
    std::string zauzeto = folder + "/zauzeto.txt";
    std::filesystem::create_directories(zauzeto + "/podfolder");
    provjeriJednako("sacuvaj: zamjena ne uspije", greskaUpisa(zauzeto), "Greška pri upisu fajla: " + zauzeto);
    provjeri("sacuvaj: .tmp ne ostaje kad zamjena ne uspije", !std::filesystem::exists(zauzeto + ".tmp"));
    provjeriJednako("ucitaj: ne moze se otvoriti", greskaCitanja(zauzeto), "Greška pri čitanju fajla: " + zauzeto);
}

void testoviKonfiguracija()
{
    // Fajlovi za testove idu u privremeni folder, da se ne dira folder podaci
    std::filesystem::path privremeni = std::filesystem::temp_directory_path() / "osi_testovi_konfiguracija";
    std::filesystem::remove_all(privremeni);
    std::filesystem::create_directories(privremeni);
    std::string folder = privremeni.string();

    testoviPocetnihVrijednosti(folder);
    testoviPogresneVrste();
    testoviIspravnogFajla(folder);
    testoviOstecenogFajla(folder);
    testoviPostavljanja();
    testoviCuvanja(folder);

    std::filesystem::remove_all(privremeni);
}
