#include "testovi.h"
#include "../zajednicko/datum.h"
#include <stdexcept>

void testoviDatum()
{
    // Da li datum postoji
    provjeri("29.02.2028. postoji", Datum::postoji(29, 2, 2028));
    provjeri("29.02.2027. ne postoji", !Datum::postoji(29, 2, 2027));
    provjeri("29.02.2000. postoji (djeljiva sa 400)", Datum::postoji(29, 2, 2000));
    provjeri("29.02.2100. ne postoji (djeljiva sa 100)", !Datum::postoji(29, 2, 2100));
    provjeri("30.02.2028. ne postoji", !Datum::postoji(30, 2, 2028));
    provjeri("30.04.2027. postoji", Datum::postoji(30, 4, 2027));
    provjeri("31.04.2027. ne postoji", !Datum::postoji(31, 4, 2027));
    provjeri("31.12.2026. postoji", Datum::postoji(31, 12, 2026));
    provjeri("dan 0 ne postoji", !Datum::postoji(0, 1, 2027));
    provjeri("dan 32 ne postoji", !Datum::postoji(32, 1, 2027));
    provjeri("mjesec 0 ne postoji", !Datum::postoji(1, 0, 2027));
    provjeri("mjesec 13 ne postoji", !Datum::postoji(1, 13, 2027));
    provjeri("godina 0 ne postoji", !Datum::postoji(1, 1, 0));

    bool izuzetak = false;
    try
    {
        Datum neispravan(29, 2, 2027);
    }
    catch (const std::invalid_argument &)
    {
        izuzetak = true;
    }
    provjeri("konstruktor odbija 29.02.2027.", izuzetak);

    // Unos i ispis
    Datum datum;
    provjeri("unos 05.01.2027.", Datum::izTeksta("05.01.2027.", datum));
    provjeri("procitani dan, mjesec i godina", datum.getDan() == 5 && datum.getMjesec() == 1 && datum.getGodina() == 2027);
    provjeriJednako("ispis ima nule i tacku na kraju", datum.uTekst(), "05.01.2027.");
    provjeri("unos 29.02.2028.", Datum::izTeksta("29.02.2028.", datum));

    provjeri("unos 29.02.2027. se odbija", !Datum::izTeksta("29.02.2027.", datum));
    provjeriJednako("poslije lose unesenog datuma ostaje stari", datum.uTekst(), "29.02.2028.");
    provjeri("bez tacke na kraju se odbija", !Datum::izTeksta("05.01.2027", datum));
    provjeri("bez nula se odbija", !Datum::izTeksta("5.1.2027.", datum));
    provjeri("crtice umjesto tacaka se odbijaju", !Datum::izTeksta("05-01-2027-", datum));
    provjeri("slova se odbijaju", !Datum::izTeksta("0a.01.2027.", datum));
    provjeri("minus se odbija", !Datum::izTeksta("-5.01.2027.", datum));
    provjeri("razmak na kraju se odbija", !Datum::izTeksta("05.01.2027. ", datum));
    provjeri("prazan tekst se odbija", !Datum::izTeksta("", datum));

    // Poredjenje
    provjeri("31.12.2026. je prije 02.01.2027.", Datum(31, 12, 2026) < Datum(2, 1, 2027));
    provjeri("31.01.2027. je prije 01.02.2027.", Datum(31, 1, 2027) < Datum(1, 2, 2027));
    provjeri("02.01.2027. je poslije 01.01.2027.", Datum(2, 1, 2027) > Datum(1, 1, 2027));
    provjeri("isti datumi", Datum(1, 1, 2027) == Datum(1, 1, 2027));
    provjeri("razliciti datumi", Datum(1, 1, 2027) != Datum(1, 1, 2028));
    provjeri("isti datum nije manji", !(Datum(1, 1, 2027) < Datum(1, 1, 2027)));
    provjeri("isti datum je <= i >=", Datum(1, 1, 2027) <= Datum(1, 1, 2027) && Datum(1, 1, 2027) >= Datum(1, 1, 2027));

    // Dodavanje dana
    provjeriJednako("prelaz mjeseca", Datum(31, 1, 2027).dodajDane(1).uTekst(), "01.02.2027.");
    provjeriJednako("prelaz godine", Datum(31, 12, 2026).dodajDane(1).uTekst(), "01.01.2027.");
    provjeriJednako("28.02. plus 1 u prestupnoj godini", Datum(28, 2, 2028).dodajDane(1).uTekst(), "29.02.2028.");
    provjeriJednako("28.02. plus 1 u obicnoj godini", Datum(28, 2, 2027).dodajDane(1).uTekst(), "01.03.2027.");
    provjeriJednako("rata za 30 dana", Datum(11, 1, 2027).dodajDane(30).uTekst(), "10.02.2027.");
    provjeriJednako("dodavanje 0 dana", Datum(11, 1, 2027).dodajDane(0).uTekst(), "11.01.2027.");
    provjeriJednako("dodavanje 365 dana", Datum(1, 1, 2027).dodajDane(365).uTekst(), "01.01.2028.");
    provjeriJednako("vracanje preko godine", Datum(1, 1, 2027).dodajDane(-1).uTekst(), "31.12.2026.");
    provjeriJednako("vracanje na 29.02.", Datum(1, 3, 2028).dodajDane(-1).uTekst(), "29.02.2028.");

    // Razlika u danima
    provjeriJednako("razlika preko godine", Datum(31, 12, 2026).danaDo(Datum(1, 1, 2027)), 1);
    provjeriJednako("razlika 30 dana", Datum(11, 1, 2027).danaDo(Datum(10, 2, 2027)), 30);
    provjeriJednako("razlika preko 29.02.", Datum(28, 2, 2028).danaDo(Datum(1, 3, 2028)), 2);
    provjeriJednako("prestupna godina ima 366 dana", Datum(1, 1, 2028).danaDo(Datum(1, 1, 2029)), 366);
    provjeriJednako("razlika istog datuma", Datum(1, 1, 2027).danaDo(Datum(1, 1, 2027)), 0);
    provjeriJednako("razlika unazad je negativna", Datum(1, 1, 2027).danaDo(Datum(31, 12, 2026)), -1);

    // Dan u sedmici
    provjeriJednako("31.12.2026. je cetvrtak", Datum(31, 12, 2026).danUSedmici(), 4);
    provjeriJednako("02.01.2027. je subota", Datum(2, 1, 2027).danUSedmici(), 6);
    provjeriJednako("03.01.2027. je nedjelja", Datum(3, 1, 2027).danUSedmici(), 7);
    provjeriJednako("04.01.2027. je ponedjeljak", Datum(4, 1, 2027).danUSedmici(), 1);
    provjeriJednako("29.02.2028. je utorak", Datum(29, 2, 2028).danUSedmici(), 2);
}
