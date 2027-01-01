#include "testovi.h"
#include "../zajednicko/csvfajl.h"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>

static const std::string ZAGLAVLJE = "id;marka;model";
static const std::string ZAGLAVLJE_LOZINKA = "id;korisnickoIme;lozinka";

// Upise tekst u fajl tacno kako je zadan
static void napraviFajl(const std::string &putanja, const std::string &sadrzaj)
{
    std::ofstream fajl(putanja, std::ios::binary);
    fajl << sadrzaj;
}

// Vrati cijeli sadrzaj fajla
static std::string sadrzajFajla(const std::string &putanja)
{
    std::ifstream fajl(putanja);
    std::stringstream tekst;
    tekst << fajl.rdbuf();
    return tekst.str();
}

// Vrati poruku greske pri citanju, ili prazan tekst ako greske nema
static std::string greskaCitanja(const std::string &putanja, const std::string &zaglavlje)
{
    try
    {
        CsvFajl::procitaj(putanja, zaglavlje);
    }
    catch (const std::runtime_error &greska)
    {
        return greska.what();
    }
    return "";
}

// Vrati poruku greske pri upisu, ili prazan tekst ako greske nema
static std::string greskaUpisa(const std::string &putanja, const std::string &zaglavlje, const std::vector<std::vector<std::string>> &zapisi)
{
    try
    {
        CsvFajl::upisi(putanja, zaglavlje, zapisi);
    }
    catch (const std::runtime_error &greska)
    {
        return greska.what();
    }
    return "";
}

static void testoviRedova()
{
    std::vector<std::string> polja = CsvFajl::podijeli("1;Audi;A4");
    provjeri("podijeli: tri polja", polja == std::vector<std::string>{"1", "Audi", "A4"});

    polja = CsvFajl::podijeli("1;;A4");
    provjeri("podijeli: prazno polje u sredini", polja == std::vector<std::string>{"1", "", "A4"});

    polja = CsvFajl::podijeli("1;Audi;");
    provjeri("podijeli: prazno polje na kraju", polja == std::vector<std::string>{"1", "Audi", ""});

    polja = CsvFajl::podijeli("5;ana;x;y", 3);
    provjeri("podijeli: lozinka sa ;", polja == std::vector<std::string>{"5", "ana", "x;y"});

    provjeriJednako("spoji: tri polja", CsvFajl::spoji({"1", "Audi", "A4"}), "1;Audi;A4");
    provjeriJednako("spoji: prazno polje na kraju", CsvFajl::spoji({"1", "Audi", ""}), "1;Audi;");

    provjeri("dozvoljenTekst: zarez i nasa slova", CsvFajl::dozvoljenTekst("Šćekić, Đorđe"));
    provjeri("dozvoljenTekst: ; nije dozvoljen", !CsvFajl::dozvoljenTekst("ulje; filter"));
    provjeri("dozvoljenTekst: novi red nije dozvoljen", !CsvFajl::dozvoljenTekst("ulje\nfilter"));
}

static void testoviUpisaICitanja(const std::string &folder)
{
    std::string putanja = folder + "/vozila.csv";
    std::vector<std::vector<std::string>> vozila = {{"1", "Škoda", "Fabia"}, {"2", "Audi", ""}};

    CsvFajl::upisi(putanja, ZAGLAVLJE, vozila);
    provjeriJednako("upisi: sadrzaj fajla", sadrzajFajla(putanja), "id;marka;model\n1;Škoda;Fabia\n2;Audi;\n");
    provjeri("upis pa citanje daje iste zapise", CsvFajl::procitaj(putanja, ZAGLAVLJE) == vozila);
    provjeri("upisi: privremeni fajl ne ostaje", !std::filesystem::exists(putanja + ".tmp"));

    vozila = {{"3", "Opel", "Corsa"}};
    CsvFajl::upisi(putanja, ZAGLAVLJE, vozila);
    provjeri("upisi: zamijeni postojeci fajl", CsvFajl::procitaj(putanja, ZAGLAVLJE) == vozila);

    std::string nalozi = folder + "/nalozi.csv";
    std::vector<std::vector<std::string>> lozinke = {{"1", "ana", "x;y"}, {"2", "iva", ";;"}};
    CsvFajl::upisi(nalozi, ZAGLAVLJE_LOZINKA, lozinke);
    provjeri("lozinka sa ; ostaje ista", CsvFajl::procitaj(nalozi, ZAGLAVLJE_LOZINKA) == lozinke);

    std::string windows = folder + "/windows.csv";
    napraviFajl(windows, "id;marka;model\r\n1;Audi;A4\r\n");
    provjeri("procitaj: uklanja \\r s kraja reda",
             CsvFajl::procitaj(windows, ZAGLAVLJE) == std::vector<std::vector<std::string>>{{"1", "Audi", "A4"}});

    // Upis u folder koji ne postoji ne uspije, a poruka sadrzi naziv fajla
    std::string losa = folder + "/nema/vozila.csv";
    provjeriJednako("upisi: greska s nazivom fajla", greskaUpisa(losa, ZAGLAVLJE, vozila), "Greška pri upisu fajla: " + losa);
}

static void testoviNepostojecegFajla(const std::string &folder)
{
    std::string putanja = folder + "/novi.csv";
    provjeriJednako("procitaj: fajl ne postoji", greskaCitanja(putanja, ZAGLAVLJE), "Greška pri čitanju fajla: " + putanja);

    CsvFajl::napraviAkoNePostoji(putanja, ZAGLAVLJE);
    provjeri("napraviAkoNePostoji: novi fajl nema zapisa", CsvFajl::procitaj(putanja, ZAGLAVLJE).empty());

    std::vector<std::vector<std::string>> vozila = {{"1", "Audi", "A4"}};
    CsvFajl::upisi(putanja, ZAGLAVLJE, vozila);
    CsvFajl::napraviAkoNePostoji(putanja, ZAGLAVLJE);
    provjeri("napraviAkoNePostoji: ne mijenja postojeci fajl", CsvFajl::procitaj(putanja, ZAGLAVLJE) == vozila);
}

static void testoviOstecenogFajla(const std::string &folder)
{
    std::string putanja = folder + "/ostecen.csv";
    std::string poruka = "Oštećen fajl: " + putanja;

    napraviFajl(putanja, "");
    provjeriJednako("ostecen: potpuno prazan", greskaCitanja(putanja, ZAGLAVLJE), poruka);

    napraviFajl(putanja, "id;model;marka\n1;A4;Audi\n");
    provjeriJednako("ostecen: pogresno zaglavlje", greskaCitanja(putanja, ZAGLAVLJE), poruka);

    napraviFajl(putanja, "id;marka;model\n1;Audi\n");
    provjeriJednako("ostecen: premalo polja", greskaCitanja(putanja, ZAGLAVLJE), poruka);

    napraviFajl(putanja, "id;marka;model\n1;Audi;A4;B\n");
    provjeriJednako("ostecen: previse polja", greskaCitanja(putanja, ZAGLAVLJE), poruka);
}

// Neispravan zapis se odbija prije upisa, pa stari fajl ostaje isti
static void testoviNeispravnihZapisa(const std::string &folder)
{
    std::string putanja = folder + "/provjera.csv";
    std::string poruka = "Greška pri upisu fajla: " + putanja;
    CsvFajl::upisi(putanja, ZAGLAVLJE, {{"1", "Audi", "A4"}});
    std::string stari = sadrzajFajla(putanja);

    provjeriJednako("upisi: odbija ; u polju", greskaUpisa(putanja, ZAGLAVLJE, {{"1", "Audi;", "A4"}}), poruka);
    provjeriJednako("upisi: odbija novi red u polju", greskaUpisa(putanja, ZAGLAVLJE, {{"1", "Audi\n", "A4"}}), poruka);
    provjeriJednako("upisi: odbija premalo polja", greskaUpisa(putanja, ZAGLAVLJE, {{"1", "Audi"}}), poruka);
    provjeriJednako("upisi: odbija previse polja", greskaUpisa(putanja, ZAGLAVLJE, {{"1", "Audi", "A4", "B"}}), poruka);
    provjeriJednako("upisi: odbija i kad je neispravan samo zadnji zapis",
                    greskaUpisa(putanja, ZAGLAVLJE, {{"1", "Opel", "Corsa"}, {"2", "Audi"}}), poruka);
    provjeriJednako("upisi: poslije odbijanja stari fajl je isti", sadrzajFajla(putanja), stari);

    std::string nalozi = folder + "/nalozi_provjera.csv";
    provjeriJednako("upisi: odbija novi red u lozinci",
                    greskaUpisa(nalozi, ZAGLAVLJE_LOZINKA, {{"1", "ana", "x\ny"}}), "Greška pri upisu fajla: " + nalozi);
}

// Folder koji nije prazan ne moze se zamijeniti fajlom, pa zamjena sigurno ne uspije
static void testoviNeuspjeleZamjene(const std::string &folder)
{
    std::string putanja = folder + "/zauzeto.csv";
    std::filesystem::create_directories(putanja + "/podfolder");

    provjeriJednako("upisi: greska kad zamjena ne uspije",
                    greskaUpisa(putanja, ZAGLAVLJE, {{"1", "Audi", "A4"}}), "Greška pri upisu fajla: " + putanja);
    provjeri("upisi: .tmp ne ostaje kad zamjena ne uspije", !std::filesystem::exists(putanja + ".tmp"));
}

void testoviCsvFajl()
{
    testoviRedova();

    // Fajlovi za testove idu u privremeni folder, da se ne dira folder podaci
    std::filesystem::path privremeni = std::filesystem::temp_directory_path() / "osi_testovi_csvfajl";
    std::filesystem::remove_all(privremeni);
    std::filesystem::create_directories(privremeni);
    std::string folder = privremeni.string();

    testoviUpisaICitanja(folder);
    testoviNepostojecegFajla(folder);
    testoviOstecenogFajla(folder);
    testoviNeispravnihZapisa(folder);
    testoviNeuspjeleZamjene(folder);

    std::filesystem::remove_all(privremeni);
}
