#include "testovi.h"
#include "../zajednicko/voznjaservis.h"
#include <stdexcept>

static bool ispravan(const Datum &datum, const Vrijeme &pocetak, const Konfiguracija &konfiguracija)
{
    return VoznjaServis::provjeriTermin(datum, pocetak, konfiguracija).empty();
}

static void testoviTermin()
{
    Konfiguracija konfiguracija; // radno vrijeme od 08:00 do 20:00
    Datum ponedjeljak(11, 1, 2027);
    Datum subota(16, 1, 2027);
    Datum nedjelja(17, 1, 2027);
    Vrijeme::zadajTrenutno(ponedjeljak, Vrijeme(10, 0));

    provjeri("ispravan termin", ispravan(Datum(12, 1, 2027), Vrijeme(12, 0), konfiguracija));
    provjeri("subota je dozvoljena", ispravan(subota, Vrijeme(12, 0), konfiguracija));
    provjeriJednako("nedjelja nije dozvoljena",
                    VoznjaServis::provjeriTermin(nedjelja, Vrijeme(12, 0), konfiguracija),
                    "Časovi vožnje se ne održavaju nedjeljom.");
    provjeriJednako("cas pocinje na pun sat",
                    VoznjaServis::provjeriTermin(subota, Vrijeme(12, 30), konfiguracija),
                    "Čas mora početi na pun sat.");

    provjeri("prvi cas u danu", ispravan(subota, Vrijeme(8, 0), konfiguracija));
    provjeri("posljednji cas u danu", ispravan(subota, Vrijeme(19, 0), konfiguracija));
    provjeriJednako("prije radnog vremena",
                    VoznjaServis::provjeriTermin(subota, Vrijeme(7, 0), konfiguracija),
                    "Čas mora biti u radnom vremenu, od 08:00 do 20:00.");
    provjeri("cas se zavrsava poslije radnog vremena", !ispravan(subota, Vrijeme(20, 0), konfiguracija));

    provjeri("danas, kasnije", ispravan(ponedjeljak, Vrijeme(11, 0), konfiguracija));
    provjeriJednako("danas, upravo sada",
                    VoznjaServis::provjeriTermin(ponedjeljak, Vrijeme(10, 0), konfiguracija),
                    "Termin mora biti u budućnosti.");
    provjeri("danas, ranije", !ispravan(ponedjeljak, Vrijeme(9, 0), konfiguracija));
    provjeri("prethodni dan", !ispravan(Datum(9, 1, 2027), Vrijeme(12, 0), konfiguracija));

    Vrijeme::vratiStvarno();
}

// Cas 12.01.2027. u 10:00: kandidat 1, instruktor 2, vozilo 3
static VoznjaServis saCasom(StatusCasa status)
{
    CasVoznje cas(1, 1, 2, 3, Datum(12, 1, 2027), Vrijeme(10, 0), status, "", "");
    return VoznjaServis({cas});
}

static void testoviZauzetost()
{
    Datum datum(12, 1, 2027);
    Vrijeme deset(10, 0);

    VoznjaServis potvrdjen = saCasom(StatusCasa::Potvrdjen);
    provjeri("kandidat vec ima cas", !potvrdjen.kandidatSlobodan(1, datum, deset));
    provjeri("instruktor vec ima cas", !potvrdjen.instruktorSlobodan(2, datum, deset));
    provjeri("vozilo je zauzeto", !potvrdjen.voziloSlobodno(3, datum, deset));

    provjeri("drugi kandidat je slobodan", potvrdjen.kandidatSlobodan(2, datum, deset));
    provjeri("drugi instruktor je slobodan", potvrdjen.instruktorSlobodan(1, datum, deset));
    provjeri("drugo vozilo je slobodno", potvrdjen.voziloSlobodno(1, datum, deset));

    provjeri("sat ranije je slobodno", potvrdjen.instruktorSlobodan(2, datum, Vrijeme(9, 0)));
    provjeri("sat kasnije je slobodno", potvrdjen.instruktorSlobodan(2, datum, Vrijeme(11, 0)));
    provjeri("drugi dan je slobodno", potvrdjen.instruktorSlobodan(2, Datum(13, 1, 2027), deset));

    provjeri("zahtjev na cekanju zauzima termin",
             !saCasom(StatusCasa::NaCekanju).instruktorSlobodan(2, datum, deset));
    provjeri("odbijen ne zauzima termin", saCasom(StatusCasa::Odbijen).instruktorSlobodan(2, datum, deset));
    provjeri("povucen ne zauzima termin", saCasom(StatusCasa::Povucen).instruktorSlobodan(2, datum, deset));
    provjeri("istekao ne zauzima termin", saCasom(StatusCasa::Istekao).instruktorSlobodan(2, datum, deset));
    provjeri("otkazan ne zauzima termin", saCasom(StatusCasa::Otkazan).instruktorSlobodan(2, datum, deset));

    provjeri("bez casova su svi slobodni", VoznjaServis({}).kandidatSlobodan(1, datum, deset));
}

static void testoviNastava()
{
    Datum datum(12, 1, 2027);
    std::vector<Grupa> grupe = {Grupa(1, "Jutarnja", Kategorija::B, {1, 2}),
                                Grupa(2, "Vecernja", Kategorija::B, {3})};
    std::vector<std::shared_ptr<TerminNastave>> termini;
    termini.push_back(std::make_shared<TerminTeorije>(1, 1, datum, Vrijeme(10, 0), 2)); // od 10 do 12
    termini.push_back(std::make_shared<TerminPrvePomoci>(2, 2, datum, Vrijeme(15, 0), 1, 4));

    provjeri("teorija, prvi sat", VoznjaServis::imaNastavu(1, datum, Vrijeme(10, 0), grupe, termini));
    provjeri("teorija, drugi sat", VoznjaServis::imaNastavu(2, datum, Vrijeme(11, 0), grupe, termini));
    provjeri("prva pomoc", VoznjaServis::imaNastavu(3, datum, Vrijeme(15, 0), grupe, termini));
    provjeri("prije teorije", !VoznjaServis::imaNastavu(1, datum, Vrijeme(9, 0), grupe, termini));
    provjeri("poslije teorije", !VoznjaServis::imaNastavu(1, datum, Vrijeme(12, 0), grupe, termini));
    provjeri("nastava druge grupe", !VoznjaServis::imaNastavu(3, datum, Vrijeme(10, 0), grupe, termini));
    provjeri("kandidat bez grupe", !VoznjaServis::imaNastavu(9, datum, Vrijeme(10, 0), grupe, termini));
}

static void testoviVozilo()
{
    Datum datum(12, 1, 2027);
    Vozilo vozilo(1, "Skoda", "Fabia", "A00-A-000", Kategorija::B, datum); // registracija istice 12.01.

    provjeri("ispravno vozilo, zadnji dan registracije",
             VoznjaServis::voziloIspravno(vozilo, Kategorija::B, datum, {}));
    provjeri("registracija je istekla",
             !VoznjaServis::voziloIspravno(vozilo, Kategorija::B, Datum(13, 1, 2027), {}));
    provjeri("pogresna kategorija", !VoznjaServis::voziloIspravno(vozilo, Kategorija::C, datum, {}));

    ServisVozila traje(1, 1, Datum(10, 1, 2027), std::nullopt, "Kocnice");
    ServisVozila zavrsen(2, 1, Datum(4, 1, 2027), Datum(5, 1, 2027), "Ulje");
    ServisVozila drugoVozilo(3, 2, Datum(10, 1, 2027), std::nullopt, "Gume");
    provjeri("vozilo je na servisu", !VoznjaServis::voziloIspravno(vozilo, Kategorija::B, datum, {zavrsen, traje}));
    provjeri("servis je zavrsen", VoznjaServis::voziloIspravno(vozilo, Kategorija::B, datum, {zavrsen}));
    provjeri("drugo vozilo je na servisu",
             VoznjaServis::voziloIspravno(vozilo, Kategorija::B, datum, {drugoVozilo}));
}

static Kandidat kandidatSa(int preostaliDodatni)
{
    return Kandidat(1, "Ana", "Anic", "0101008000000", Datum(1, 1, 2008), "065000000", "Banja Luka",
                    Kategorija::B, 2, Datum(1, 12, 2026), StatusKandidata::NaObuci, preostaliDodatni,
                    std::nullopt, 0, "ana.anic", true, false, "lozinka");
}

static void dodajCas(std::vector<CasVoznje> &casovi, int kandidatId, const Datum &datum, StatusCasa status)
{
    int id = static_cast<int>(casovi.size()) + 1;
    casovi.push_back(CasVoznje(id, kandidatId, 2, 3, datum, Vrijeme(10, 0), status, "", ""));
}

static void testoviNaplata()
{
    Vrijeme::zadajTrenutno(Datum(11, 1, 2027), Vrijeme(10, 0));
    Konfiguracija konfiguracija;
    provjeri("minimum je postavljen na 3", konfiguracija.postavi(Parametar::MIN_CASOVA_VOZNJE, "3"));

    std::vector<CasVoznje> casovi;
    dodajCas(casovi, 1, Datum(5, 1, 2027), StatusCasa::Odrzan);
    dodajCas(casovi, 1, Datum(12, 1, 2027), StatusCasa::Potvrdjen);
    provjeri("treci od tri casa se ne naplacuje",
             !VoznjaServis(casovi).naplacujeSe(kandidatSa(0), konfiguracija));

    dodajCas(casovi, 1, Datum(6, 1, 2027), StatusCasa::NijeOdrzan);
    dodajCas(casovi, 1, Datum(7, 1, 2027), StatusCasa::Otkazan);
    dodajCas(casovi, 1, Datum(8, 1, 2027), StatusCasa::NaCekanju);
    dodajCas(casovi, 5, Datum(13, 1, 2027), StatusCasa::Potvrdjen);
    provjeri("neodrzan, otkazan, istekao i tudji cas se ne racunaju",
             !VoznjaServis(casovi).naplacujeSe(kandidatSa(0), konfiguracija));

    dodajCas(casovi, 1, Datum(14, 1, 2027), StatusCasa::NaCekanju);
    provjeri("cetvrti cas se naplacuje", VoznjaServis(casovi).naplacujeSe(kandidatSa(0), konfiguracija));
    provjeri("preostali dodatni cas se ne naplacuje",
             !VoznjaServis(casovi).naplacujeSe(kandidatSa(1), konfiguracija));

    dodajCas(casovi, 1, Datum(15, 1, 2027), StatusCasa::Potvrdjen);
    provjeri("dodatni cas je vec zakazan", VoznjaServis(casovi).naplacujeSe(kandidatSa(1), konfiguracija));

    Vrijeme::vratiStvarno();
}

static bool odbijaZahtjev(VoznjaServis &servis, int kandidatId, int instruktorId, int voziloId)
{
    try
    {
        servis.dodajZahtjev(kandidatId, instruktorId, voziloId, Datum(12, 1, 2027), Vrijeme(10, 0));
    }
    catch (const std::invalid_argument &)
    {
        return true;
    }
    return false;
}

static void testoviZahtjev()
{
    VoznjaServis servis({});
    provjeriJednako("prvi zahtjev", servis.dodajZahtjev(1, 2, 3, Datum(12, 1, 2027), Vrijeme(10, 0)), 1);
    provjeriJednako("drugi zahtjev", servis.dodajZahtjev(1, 2, 3, Datum(12, 1, 2027), Vrijeme(11, 0)), 2);
    provjeri("zahtjev je na cekanju", servis.getCasovi()[0].getStatus() == StatusCasa::NaCekanju);

    provjeri("zauzet kandidat", odbijaZahtjev(servis, 1, 8, 8));
    provjeri("zauzet instruktor", odbijaZahtjev(servis, 8, 2, 8));
    provjeri("zauzeto vozilo", odbijaZahtjev(servis, 8, 8, 3));
    provjeriJednako("odbijeni zahtjevi nisu dodati", servis.getCasovi().size(), std::size_t(2));
}

void testoviVoznjaServis()
{
    testoviTermin();
    testoviZauzetost();
    testoviNastava();
    testoviVozilo();
    testoviNaplata();
    testoviZahtjev();
}