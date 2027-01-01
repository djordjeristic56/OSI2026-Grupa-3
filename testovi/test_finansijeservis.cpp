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
    return Zaduzenje(1, kandidatId, VrstaZaduzenja::Obuka, iznos, preostalo, Datum(11, 1, 2027), Datum(11, 1, 2027));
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

static bool odbijaPlan(int brojRata, int maxBrojRata)
{
    try
    {
        FinansijeServis::planNaRate(1, 1, 80000, brojRata, maxBrojRata, Datum(11, 1, 2027));
    }
    catch (const std::invalid_argument &)
    {
        return true;
    }
    return false;
}

// Datumi dospijeca svih rata, odvojeni razmakom
static std::string dospijeca(const std::vector<Zaduzenje> &plan)
{
    std::string tekst;
    for (const Zaduzenje &rata : plan)
    {
        if (!tekst.empty())
            tekst += " ";
        tekst += rata.getDatumDospijeca().uTekst();
    }
    return tekst;
}

static Zaduzenje dospijeva(int kandidatId, int iznos, int preostalo, const Datum &dospijece)
{
    return Zaduzenje(1, kandidatId, VrstaZaduzenja::Obuka, iznos, preostalo, Datum(11, 1, 2027), dospijece);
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
    Zaduzenje cas = FinansijeServis::novoZaduzenje(7, 2, VrstaZaduzenja::DodatniCas, 3000, Datum(11, 1, 2027));
    provjeriJednako("dodatni cas, id", cas.getId(), 7);
    provjeriJednako("dodatni cas, kandidat", cas.getKandidatId(), 2);
    provjeri("dodatni cas, vrsta", cas.getVrsta() == VrstaZaduzenja::DodatniCas);
    provjeriJednako("dodatni cas, iznos", cas.getIznos(), 3000);
    provjeriJednako("dodatni cas, preostalo", cas.getPreostalo(), 3000);
    provjeriJednako("dodatni cas, datum upisa", cas.getDatumUpisa().uTekst(), "11.01.2027.");
    provjeriJednako("dodatni cas, dospijece", cas.getDatumDospijeca().uTekst(), "11.01.2027.");
    provjeri("novo zaduzenje je neplaceno", FinansijeServis::status(cas) == StatusZaduzenja::Neplaceno);

    Zaduzenje taksa = FinansijeServis::novoZaduzenje(8, 2, VrstaZaduzenja::TaksaPonovniIzlazak, 5000, Datum(11, 1, 2027));
    provjeri("taksa, vrsta", taksa.getVrsta() == VrstaZaduzenja::TaksaPonovniIzlazak);
    provjeriJednako("taksa, iznos", taksa.getIznos(), 5000);
    provjeriJednako("taksa, dospijece", taksa.getDatumDospijeca().uTekst(), "11.01.2027.");

    bool odbijeno = false;
    try
    {
        FinansijeServis::novoZaduzenje(9, 2, VrstaZaduzenja::DodatniCas, -1, Datum(11, 1, 2027));
    }
    catch (const std::invalid_argument &)
    {
        odbijeno = true;
    }
    provjeri("zaduzenje s negativnim iznosom se odbija", odbijeno);

    // Plan odjednom: cijeli iznos na dan upisa
    Zaduzenje obuka = FinansijeServis::planOdjednom(1, 2, 120000, Datum(11, 1, 2027));
    provjeri("plan odjednom, vrsta", obuka.getVrsta() == VrstaZaduzenja::Obuka);
    provjeriJednako("plan odjednom, iznos", obuka.getIznos(), 120000);
    provjeriJednako("plan odjednom, preostalo", obuka.getPreostalo(), 120000);
    provjeriJednako("plan odjednom, datum upisa", obuka.getDatumUpisa().uTekst(), "11.01.2027.");
    provjeriJednako("plan odjednom, dospijece", obuka.getDatumDospijeca().uTekst(), "11.01.2027.");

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

    // Plan na rate: 800 KM na 6 rata
    std::vector<Zaduzenje> plan = FinansijeServis::planNaRate(5, 2, 80000, 6, 6, Datum(11, 1, 2027));
    provjeriJednako("plan na 6 rata, broj rata", plan.size(), 6u);
    provjeriJednako("plan na 6 rata, dospijeca", dospijeca(plan),
                    "11.01.2027. 10.02.2027. 12.03.2027. 11.04.2027. 11.05.2027. 10.06.2027.");
    provjeriJednako("plan na 6 rata, prva", plan.front().getIznos(), 13333);
    provjeriJednako("plan na 6 rata, zadnja", plan.back().getIznos(), 13335);

    int zbirRata = 0;
    bool idRedom = true;
    bool istiKandidat = true;
    bool sveObuka = true;
    bool istiUpis = true;
    bool nistaPlaceno = true;
    for (int i = 0; i < static_cast<int>(plan.size()); i++)
    {
        zbirRata += plan[i].getIznos();
        idRedom = idRedom && plan[i].getId() == 5 + i;
        istiKandidat = istiKandidat && plan[i].getKandidatId() == 2;
        sveObuka = sveObuka && plan[i].getVrsta() == VrstaZaduzenja::Obuka;
        istiUpis = istiUpis && plan[i].getDatumUpisa() == Datum(11, 1, 2027);
        nistaPlaceno = nistaPlaceno && plan[i].getPreostalo() == plan[i].getIznos();
    }
    provjeriJednako("plan na 6 rata, zbir", zbirRata, 80000);
    provjeri("plan na 6 rata, id-jevi idu redom", idRedom);
    provjeri("plan na 6 rata, kandidat", istiKandidat);
    provjeri("plan na 6 rata, vrsta", sveObuka);
    provjeri("plan na 6 rata, datum upisa", istiUpis);
    provjeri("plan na 6 rata, preostalo je jednako iznosu", nistaPlaceno);

    // Prelaz godine i kraj mjeseca
    provjeriJednako("plan na 4 rate od 15.12.2027.",
                    dospijeca(FinansijeServis::planNaRate(1, 1, 80000, 4, 6, Datum(15, 12, 2027))),
                    "15.12.2027. 14.01.2028. 13.02.2028. 14.03.2028.");
    provjeriJednako("plan na 2 rate od 31.01.2027.",
                    dospijeca(FinansijeServis::planNaRate(1, 1, 80000, 2, 6, Datum(31, 1, 2027))),
                    "31.01.2027. 02.03.2027.");

    // Broj rata je od 2 do najveceg dozvoljenog
    provjeri("najvise 6 rata, 1 se odbija", odbijaPlan(1, 6));
    provjeri("najvise 6 rata, 2 prolaze", !odbijaPlan(2, 6));
    provjeri("najvise 6 rata, 6 prolazi", !odbijaPlan(6, 6));
    provjeri("najvise 6 rata, 7 se odbija", odbijaPlan(7, 6));

    // Dospjeli dug
    Datum danas(10, 2, 2027);
    Datum juce = danas.dodajDane(-1);
    Datum sutra = danas.dodajDane(1);
    provjeriJednako("dospjeli dug, dospijece juce", FinansijeServis::dospjeliDug({dospijeva(1, 20000, 20000, juce)}, 1, danas), 20000);
    provjeriJednako("dospjeli dug, dospijece danas", FinansijeServis::dospjeliDug({dospijeva(1, 20000, 20000, danas)}, 1, danas), 20000);
    provjeriJednako("dospjeli dug, dospijece sutra", FinansijeServis::dospjeliDug({dospijeva(1, 20000, 20000, sutra)}, 1, danas), 0);
    provjeriJednako("dospjeli dug, djelimicno placeno", FinansijeServis::dospjeliDug({dospijeva(1, 20000, 15000, juce)}, 1, danas), 15000);
    provjeriJednako("dospjeli dug, placeno", FinansijeServis::dospjeliDug({dospijeva(1, 20000, 0, juce)}, 1, danas), 0);
    provjeriJednako("dospjeli dug, tudje zaduzenje", FinansijeServis::dospjeliDug({dospijeva(2, 20000, 20000, juce)}, 1, danas), 0);

    zaduzenja = {dospijeva(1, 20000, 0, juce), dospijeva(1, 20000, 15000, juce), dospijeva(1, 20000, 20000, danas),
                 dospijeva(1, 20000, 20000, sutra), dospijeva(2, 3000, 3000, juce)};
    provjeriJednako("dospjeli dug, sve zajedno", FinansijeServis::dospjeliDug(zaduzenja, 1, danas), 35000);
}
