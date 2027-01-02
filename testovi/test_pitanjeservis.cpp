#include "testovi.h"
#include "../zajednicko/pitanjeservis.h"
#include <stdexcept>

static const std::vector<std::string> DA_NE = {"Da", "Ne"};

// Dvije oblasti, oznake nisu redom, a pitanje 7 je deaktivirano
static PitanjeServis napravi()
{
    return PitanjeServis({Pitanje(2, "Prva pomoć", "Prvo?", DA_NE, 1, 1, true),
                          Pitanje(7, "Znakovi", "Drugo?", DA_NE, 2, 3, false),
                          Pitanje(5, "Prva pomoć", "Treće?", {"a", "b", "c"}, 3, 5, true)});
}

static std::string provjeriOdgovore(const std::vector<std::string> &odgovori, int tacan)
{
    return PitanjeServis::provjeri("Znakovi", "Tekst?", odgovori, tacan, 1);
}

static std::string provjeriBodove(int bodovi)
{
    return PitanjeServis::provjeri("Znakovi", "Tekst?", DA_NE, 1, bodovi);
}

static std::string provjeriTekst(const std::string &oblast, const std::string &tekst)
{
    return PitanjeServis::provjeri(oblast, tekst, DA_NE, 1, 1);
}

// Poruka greske pri izmjeni, ili prazan tekst ako je izmjena uspjela
static std::string greskaIzmjene(PitanjeServis &servis, int id, int bodovi)
{
    try
    {
        servis.izmijeni(id, "Znakovi", "Novo?", DA_NE, 1, bodovi);
    }
    catch (const std::invalid_argument &greska)
    {
        return greska.what();
    }
    return "";
}

static std::string greskaDeaktivacije(PitanjeServis &servis, int id)
{
    try
    {
        servis.deaktiviraj(id);
    }
    catch (const std::invalid_argument &greska)
    {
        return greska.what();
    }
    return "";
}

static void testoviProvjere()
{
    const std::string BROJ = "Pitanje mora imati od 2 do 4 odgovora.";
    provjeriJednako("1 odgovor se odbija", provjeriOdgovore({"a"}, 1), BROJ);
    provjeriJednako("2 odgovora su ispravna", provjeriOdgovore({"a", "b"}, 2), "");
    provjeriJednako("4 odgovora su ispravna", provjeriOdgovore({"a", "b", "c", "d"}, 4), "");
    provjeriJednako("5 odgovora se odbija", provjeriOdgovore({"a", "b", "c", "d", "e"}, 1), BROJ);
    provjeriJednako("prazan odgovor se odbija", provjeriOdgovore({"a", " "}, 1), "Odgovor ne smije biti prazan.");

    const std::string TACAN = "Tačan odgovor mora biti jedan od ponuđenih.";
    provjeriJednako("tacan odgovor 0 se odbija", provjeriOdgovore({"a", "b"}, 0), TACAN);
    provjeriJednako("tacan odgovor 3 od 2 se odbija", provjeriOdgovore({"a", "b"}, 3), TACAN);

    const std::string BODOVI = "Broj bodova mora biti od 1 do 5.";
    provjeriJednako("0 bodova se odbija", provjeriBodove(0), BODOVI);
    provjeriJednako("1 bod je ispravan", provjeriBodove(1), "");
    provjeriJednako("5 bodova je ispravno", provjeriBodove(5), "");
    provjeriJednako("6 bodova se odbija", provjeriBodove(6), BODOVI);

    const std::string ZNAK = "Tekst ne smije sadržati znak ; ni novi red.";
    provjeriJednako("prazan tekst se odbija", provjeriTekst("Znakovi", ""), "Tekst pitanja ne smije biti prazan.");
    provjeriJednako("tekst od razmaka se odbija", provjeriTekst("Znakovi", "  "), "Tekst pitanja ne smije biti prazan.");
    provjeriJednako("prazna oblast se odbija", provjeriTekst("", "Tekst?"), "Oblast ne smije biti prazna.");
    provjeriJednako("; u tekstu se odbija", provjeriTekst("Znakovi", "a;b"), ZNAK);
    provjeriJednako("; u odgovoru se odbija", provjeriOdgovore({"a;b", "c"}, 1), ZNAK);
}

static void testoviPregleda()
{
    PitanjeServis servis = napravi();
    std::vector<std::string> oblasti = servis.oblasti();
    provjeri("oblasti bez ponavljanja", oblasti == std::vector<std::string>({"Prva pomoć", "Znakovi"}));
    provjeriJednako("pitanja jedne oblasti", servis.pitanjaOblasti("Prva pomoć").size(), 2u);
    provjeriJednako("pregled daje i deaktivirana", servis.pitanjaOblasti("Znakovi").size(), 1u);
    provjeri("oznaka postoji", servis.postoji(7));
    provjeri("oznaka ne postoji", !servis.postoji(3));
    provjeriJednako("trazenje po oznaci", servis.nadji(5).getTekst(), "Treće?");
}

static void testoviDodavanja()
{
    PitanjeServis prazan({});
    provjeriJednako("prvo pitanje ima oznaku 1", prazan.dodaj("Znakovi", "Tekst?", DA_NE, 1, 1), 1);

    PitanjeServis servis = napravi();
    int id = servis.dodaj("Nova oblast", "Novo?", {"x", "y", "z"}, 2, 4);
    provjeriJednako("nova oznaka je najveca plus 1", id, 8);
    Pitanje novo = servis.nadji(id);
    provjeri("novo pitanje je aktivno", novo.getAktivno());
    provjeri("novo pitanje ima unesene podatke",
             novo.getOblast() == "Nova oblast" && novo.getTekst() == "Novo?" && novo.getOdgovori().size() == 3 &&
                 novo.getTacanOdgovor() == 2 && novo.getBodovi() == 4);
}

static void testoviIzmjene()
{
    PitanjeServis servis = napravi();
    int id = servis.izmijeni(2, "Znakovi", "Izmijenjeno?", DA_NE, 2, 4);
    provjeriJednako("izmjena: novo pitanje ima novu oznaku", id, 8);
    provjeri("izmjena: novo je aktivno", servis.nadji(id).getAktivno());
    provjeriJednako("izmjena: novi tekst", servis.nadji(id).getTekst(), "Izmijenjeno?");
    provjeri("izmjena: staro je deaktivirano", !servis.nadji(2).getAktivno());
    provjeri("izmjena: staro je ostalo isto",
             servis.nadji(2).getTekst() == "Prvo?" && servis.nadji(2).getTacanOdgovor() == 1 &&
                 servis.nadji(2).getBodovi() == 1);

    servis = napravi();
    provjeriJednako("neispravna izmjena se odbija", greskaIzmjene(servis, 2, 6), "Broj bodova mora biti od 1 do 5.");
    provjeri("neispravna izmjena: staro ostaje aktivno", servis.nadji(2).getAktivno());
    provjeriJednako("izmjena nepostojeceg se odbija", greskaIzmjene(servis, 3, 1), "Pitanje s tom oznakom ne postoji.");
    provjeriJednako("odbijene izmjene nista ne dodaju", servis.getPitanja().size(), 3u);

    id = servis.izmijeni(7, "Znakovi", "Opet?", DA_NE, 1, 2);
    provjeriJednako("izmjena deaktiviranog: nova oznaka", id, 8);
    provjeri("izmjena deaktiviranog: novo je aktivno", servis.nadji(id).getAktivno());
    provjeri("izmjena deaktiviranog: staro ostaje deaktivirano", !servis.nadji(7).getAktivno());
}

static void testoviDeaktivacije()
{
    PitanjeServis servis = napravi();
    provjeriJednako("deaktivacija uspijeva", greskaDeaktivacije(servis, 5), "");
    provjeri("deaktivirano pitanje nije aktivno", !servis.nadji(5).getAktivno());
    provjeri("ostala pitanja su ista", servis.nadji(2).getAktivno());
    provjeriJednako("deaktivacija ne brise pitanje", servis.getPitanja().size(), 3u);
    provjeriJednako("druga deaktivacija se odbija", greskaDeaktivacije(servis, 5), "Pitanje je već deaktivirano.");
    provjeriJednako("deaktivacija nepostojeceg se odbija", greskaDeaktivacije(servis, 3), "Pitanje s tom oznakom ne postoji.");
}

void testoviPitanjeServis()
{
    testoviProvjere();
    testoviPregleda();
    testoviDodavanja();
    testoviIzmjene();
    testoviDeaktivacije();
}
