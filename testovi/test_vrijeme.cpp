#include "testovi.h"
#include "../zajednicko/vrijeme.h"
#include <stdexcept>

void testoviVrijeme()
{
    // Da li vrijeme postoji
    provjeri("00:00 postoji", Vrijeme::postoji(0, 0));
    provjeri("23:59 postoji", Vrijeme::postoji(23, 59));
    provjeri("24:00 ne postoji", !Vrijeme::postoji(24, 0));
    provjeri("12:60 ne postoji", !Vrijeme::postoji(12, 60));
    provjeri("negativan sat ne postoji", !Vrijeme::postoji(-1, 0));

    bool izuzetak = false;
    try
    {
        Vrijeme neispravno(24, 0);
    }
    catch (const std::invalid_argument &)
    {
        izuzetak = true;
    }
    provjeri("konstruktor odbija 24:00", izuzetak);

    // Unos i ispis
    Vrijeme vrijeme;
    provjeri("unos 08:05", Vrijeme::izTeksta("08:05", vrijeme));
    provjeri("procitani sat i minut", vrijeme.getSat() == 8 && vrijeme.getMinut() == 5);
    provjeriJednako("ispis ima nule", vrijeme.uTekst(), "08:05");
    provjeri("unos 24:00 se odbija", !Vrijeme::izTeksta("24:00", vrijeme));
    provjeriJednako("poslije lose unesenog vremena ostaje staro", vrijeme.uTekst(), "08:05");
    provjeri("8:05 se odbija", !Vrijeme::izTeksta("8:05", vrijeme));
    provjeri("08.05 se odbija", !Vrijeme::izTeksta("08.05", vrijeme));
    provjeri("slova se odbijaju", !Vrijeme::izTeksta("ab:cd", vrijeme));
    provjeri("prazan tekst se odbija", !Vrijeme::izTeksta("", vrijeme));

    // Poredjenje
    provjeri("08:59 je prije 09:00", Vrijeme(8, 59) < Vrijeme(9, 0));
    provjeri("09:01 je poslije 09:00", Vrijeme(9, 1) > Vrijeme(9, 0));
    provjeri("ista vremena", Vrijeme(9, 0) == Vrijeme(9, 0));
    provjeri("razlicita vremena", Vrijeme(9, 0) != Vrijeme(9, 1));
    provjeri("isto vrijeme je <= i >=", Vrijeme(9, 0) <= Vrijeme(9, 0) && Vrijeme(9, 0) >= Vrijeme(9, 0));

    // Razlika u satima
    Datum subota(2, 1, 2027);
    Datum nedjelja(3, 1, 2027);
    Vrijeme deset(10, 0);
    provjeriJednako("tacno 24 sata", Vrijeme::satiIzmedju(subota, deset, nedjelja, deset), 24);
    provjeriJednako("minut manje od 24 sata je 23", Vrijeme::satiIzmedju(subota, Vrijeme(10, 1), nedjelja, deset), 23);
    provjeriJednako("minut vise od 24 sata je 24", Vrijeme::satiIzmedju(subota, Vrijeme(9, 59), nedjelja, deset), 24);
    provjeriJednako("sati preko nove godine", Vrijeme::satiIzmedju(Datum(31, 12, 2026), Vrijeme(23, 0), Datum(1, 1, 2027), Vrijeme(1, 0)), 2);
    provjeriJednako("isti trenutak", Vrijeme::satiIzmedju(subota, deset, subota, deset), 0);
    provjeriJednako("prije 30 minuta je negativno", Vrijeme::satiIzmedju(subota, Vrijeme(10, 30), subota, deset), -1);
    provjeriJednako("prije 24 sata", Vrijeme::satiIzmedju(nedjelja, deset, subota, deset), -24);

    // Preklapanje termina
    Vrijeme jedanaest(11, 0);
    provjeri("isti termin se preklapa", Vrijeme::preklapajuSe(subota, deset, 1, subota, deset, 1));
    provjeri("djelimicno preklapanje", Vrijeme::preklapajuSe(subota, deset, 2, subota, jedanaest, 2));
    provjeri("djelimicno preklapanje, obrnut redoslijed", Vrijeme::preklapajuSe(subota, jedanaest, 2, subota, deset, 2));
    provjeri("jedan termin unutar drugog", Vrijeme::preklapajuSe(subota, deset, 3, subota, jedanaest, 1));
    provjeri("preklapanje od jednog minuta", Vrijeme::preklapajuSe(subota, deset, 1, subota, Vrijeme(10, 59), 1));
    provjeri("termini se samo dodiruju", !Vrijeme::preklapajuSe(subota, deset, 1, subota, jedanaest, 1));
    provjeri("termini se samo dodiruju, obrnut redoslijed", !Vrijeme::preklapajuSe(subota, jedanaest, 1, subota, deset, 1));
    provjeri("isto vrijeme drugog dana", !Vrijeme::preklapajuSe(subota, deset, 1, nedjelja, deset, 1));
    provjeri("termin preko ponoci", Vrijeme::preklapajuSe(subota, Vrijeme(23, 0), 2, nedjelja, Vrijeme(0, 30), 1));

    // Trenutno vrijeme
    Datum danas;
    Vrijeme sada;
    Vrijeme::zadajTrenutno(Datum(29, 2, 2028), Vrijeme(12, 30));
    Vrijeme::trenutno(danas, sada);
    provjeriJednako("zadati datum", danas.uTekst(), "29.02.2028.");
    provjeriJednako("zadato vrijeme", sada.uTekst(), "12:30");

    Vrijeme::zadajTrenutno(Datum(1, 1, 2001), Vrijeme(0, 0));
    Vrijeme::vratiStvarno();
    Vrijeme::trenutno(danas, sada);
    provjeri("poslije vratiStvarno vraca pravi datum", danas > Datum(1, 1, 2026));
}
