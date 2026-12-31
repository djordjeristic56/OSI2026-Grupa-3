#pragma once

enum class Uloga
{
    Administrator,
    Referent,
    Instruktor,
    InstruktorPrvePomoci,
    Kandidat
};

enum class Kategorija
{
    A,
    B,
    C,
    D
};

enum class StatusCasa
{
    NaCekanju,
    Potvrdjen,
    Odbijen,
    Povucen,
    Istekao,
    Otkazan,
    Odrzan,
    NijeOdrzan
};

enum class StatusKandidata
{
    NaObuci,
    PolozenTeorijski,
    CekaDodatneCasove,
    DodatnaObuka,
    ZavrsenaObuka
};

// Ne upisuje se u fajl, racuna se iz preostalog iznosa zaduzenja
enum class StatusZaduzenja
{
    Neplaceno,
    DjelimicnoPlaceno,
    Placeno
};

enum class VrstaZaduzenja
{
    Obuka,
    DodatniCas,
    TaksaPonovniIzlazak
};

enum class VrstaIspita
{
    Teorijski,
    Prakticni
};
