#include "testovi.h"
#include "../zajednicko/finansijeservis.h"
#include <stdexcept>

static int zbir(const std::vector<int> &rate)
{
    int ukupno = 0;
    for (int rata : rate)
        ukupno += rata;
    return ukupno;
}

static Zaduzenje napravi(int kandidatId, int iznos, int preostalo)
{
    return Zaduzenje(1, kandidatId, VrstaZaduzenja::Obuka, iznos, preostalo, "11.01.2027.", "11.01.2027.");
}

static bool odbijaPodjelu(int iznos, int brojRata)
{
    try
    {
        FinansijeServis::podijeliNaRate(iznos, brojRata);
    }
    catch (const std::invalid_argument &)
    {
        return true;
    }
    return false;
}

void testoviFinansijeServis()
{
    // 800 KM na 6 rata: pet puta 133,33 i zadnja 133,35
    std::vector<int> rate = FinansijeServis::podijeliNaRate(80000, 6);
    provjeriJednako("800 KM na 6 rata, broj rata", rate.size(), 6u);
    provjeriJednako("800 KM na 6 rata, prva", rate.front(), 13333);
    provjeriJednako("800 KM na 6 rata, peta", rate[4], 13333);
    provjeriJednako("800 KM na 6 rata, zadnja", rate.back(), 13335);
    provjeriJednako("800 KM na 6 rata, zbir", zbir(rate), 80000);

    // Bez ostatka su sve rate iste
    rate = FinansijeServis::podijeliNaRate(120000, 6);
    provjeriJednako("1200 KM na 6 rata, prva", rate.front(), 20000);
    provjeriJednako("1200 KM na 6 rata, zadnja", rate.back(), 20000);

    // Placanje odjednom
    rate = FinansijeServis::podijeliNaRate(80000, 1);
    provjeriJednako("odjednom, broj rata", rate.size(), 1u);
    provjeriJednako("odjednom, iznos", rate.front(), 80000);

    // Iznos manji od broja rata: nista se ne gubi
    rate = FinansijeServis::podijeliNaRate(5, 6);
    provjeriJednako("5 feninga na 6 rata, zadnja", rate.back(), 5);
    provjeriJednako("5 feninga na 6 rata, zbir", zbir(rate), 5);

    provjeri("nula rata se odbija", odbijaPodjelu(80000, 0));
    provjeri("negativan broj rata se odbija", odbijaPodjelu(80000, -1));
    provjeri("negativan iznos se odbija", odbijaPodjelu(-1, 6));

    // Upis zaduzenja
    Zaduzenje cas = FinansijeServis::novoZaduzenje(7, 2, VrstaZaduzenja::DodatniCas, 3000, "11.01.2027.");
    provjeriJednako("dodatni cas, id", cas.getId(), 7);
    provjeriJednako("dodatni cas, kandidat", cas.getKandidatId(), 2);
    provjeri("dodatni cas, vrsta", cas.getVrsta() == VrstaZaduzenja::DodatniCas);
    provjeriJednako("dodatni cas, iznos", cas.getIznos(), 3000);
    provjeriJednako("dodatni cas, preostalo", cas.getPreostalo(), 3000);
    provjeriJednako("dodatni cas, datum upisa", cas.getDatumUpisa(), "11.01.2027.");
    provjeriJednako("dodatni cas, dospijece", cas.getDatumDospijeca(), "11.01.2027.");
    provjeri("novo zaduzenje je neplaceno", FinansijeServis::status(cas) == StatusZaduzenja::Neplaceno);

    Zaduzenje taksa = FinansijeServis::novoZaduzenje(8, 2, VrstaZaduzenja::TaksaPonovniIzlazak, 5000, "11.01.2027.");
    provjeri("taksa, vrsta", taksa.getVrsta() == VrstaZaduzenja::TaksaPonovniIzlazak);
    provjeriJednako("taksa, iznos", taksa.getIznos(), 5000);
    provjeriJednako("taksa, dospijece", taksa.getDatumDospijeca(), "11.01.2027.");

    bool odbijeno = false;
    try
    {
        FinansijeServis::novoZaduzenje(9, 2, VrstaZaduzenja::DodatniCas, -1, "11.01.2027.");
    }
    catch (const std::invalid_argument &)
    {
        odbijeno = true;
    }
    provjeri("zaduzenje s negativnim iznosom se odbija", odbijeno);

    // Plan odjednom: cijeli iznos na dan upisa
    Zaduzenje obuka = FinansijeServis::planOdjednom(1, 2, 120000, "11.01.2027.");
    provjeri("plan odjednom, vrsta", obuka.getVrsta() == VrstaZaduzenja::Obuka);
    provjeriJednako("plan odjednom, iznos", obuka.getIznos(), 120000);
    provjeriJednako("plan odjednom, preostalo", obuka.getPreostalo(), 120000);
    provjeriJednako("plan odjednom, datum upisa", obuka.getDatumUpisa(), "11.01.2027.");
    provjeriJednako("plan odjednom, dospijece", obuka.getDatumDospijeca(), "11.01.2027.");

    // Status zaduzenja
    provjeri("neplaceno", FinansijeServis::status(napravi(1, 20000, 20000)) == StatusZaduzenja::Neplaceno);
    provjeri("djelimicno placeno", FinansijeServis::status(napravi(1, 20000, 15000)) == StatusZaduzenja::DjelimicnoPlaceno);
    provjeri("placeno", FinansijeServis::status(napravi(1, 20000, 0)) == StatusZaduzenja::Placeno);

    provjeri("placen samo 1 fening", FinansijeServis::status(napravi(1, 20000, 19999)) == StatusZaduzenja::DjelimicnoPlaceno);
    provjeri("ostao samo 1 fening", FinansijeServis::status(napravi(1, 20000, 1)) == StatusZaduzenja::DjelimicnoPlaceno);

    // Ukupan dug racuna samo zaduzenja tog kandidata
    std::vector<Zaduzenje> zaduzenja = {napravi(1, 20000, 0), napravi(1, 20000, 15000), napravi(2, 3000, 3000), napravi(1, 20000, 20000)};
    provjeriJednako("dug kandidata 1", FinansijeServis::ukupanDug(zaduzenja, 1), 35000);
    provjeriJednako("dug kandidata 2", FinansijeServis::ukupanDug(zaduzenja, 2), 3000);
    provjeriJednako("dug kandidata bez zaduzenja", FinansijeServis::ukupanDug(zaduzenja, 3), 0);
    provjeriJednako("dug bez ijednog zaduzenja", FinansijeServis::ukupanDug({}, 1), 0);
}
