#include "testovi.h"
#include "../zajednicko/kandidat.h"
#include "../zajednicko/servisvozila.h"

void testoviModeli()
{
    // Datum spremnosti: prazan, pa postavljen, pa opet prazan kad instruktor ponisti oznaku
    Kandidat kandidat(1, "Marko", "Markovic", "0101008000000", Datum(1, 1, 2008), "065000000", "Izmisljena 1",
                      Kategorija::B, 2, Datum(11, 1, 2027), StatusKandidata::NaObuci, 0, std::nullopt, 0,
                      "marko.markovic", true, true, "nW7pz<sd");
    provjeri("novi kandidat nema datum spremnosti", !kandidat.getDatumSpreman().has_value());

    kandidat.setDatumSpreman(Datum(20, 3, 2027));
    provjeri("datum spremnosti je postavljen", kandidat.getDatumSpreman() == Datum(20, 3, 2027));

    kandidat.setDatumSpreman(std::nullopt);
    provjeri("datum spremnosti je opet prazan", !kandidat.getDatumSpreman().has_value());

    // Datum zavrsetka servisa: prazan dok je vozilo na servisu
    ServisVozila servis(1, 1, Datum(4, 1, 2027), std::nullopt, "Zamjena ulja");
    provjeri("servis u toku nema datum zavrsetka", !servis.getDatumZavrsetka().has_value());

    servis.setDatumZavrsetka(Datum(5, 1, 2027));
    provjeri("datum zavrsetka je postavljen", servis.getDatumZavrsetka() == Datum(5, 1, 2027));

    servis.setDatumZavrsetka(std::nullopt);
    provjeri("datum zavrsetka je opet prazan", !servis.getDatumZavrsetka().has_value());
}
