# Grupa3

Informacioni sistem za auto školu. Sastoji se od dva konzolna programa koji rade nad istim fajlovima iz foldera `podaci`:

- **Program za zaposlene** (administrator, referent, instruktor i instruktor prve pomoći)
- **Program za kandidate**

## Struktura repozitorija

| Folder | Sadržaj |
|---|---|
| `zajednicko` | kod koji koriste oba programa |
| `zaposleni` | Program za zaposlene |
| `kandidati` | Program za kandidate |
| `testovi` | testovi |
| `uputstva` | korisnička uputstva |
| `podaci` | fajlovi sa podacima (Git ne prati sadržaj) |
| `probni_podaci` | izmišljeni podaci za isprobavanje programa |
| `dokumenti` | projektna dokumentacija |

## Format podataka

Podaci su u CSV fajlovima u folderu `podaci`. Polja, redoslijed i primjeri su u dokumentu [Format fajlova](dokumenti/format-fajlova.md).

## Probni podaci

Git ne prati sadržaj foldera `podaci`, pa je u početku prazan. Izmišljeni zaposleni, kandidati, vozila i pitanja su u folderu [`probni_podaci`](probni_podaci/README.md). Kopiraju se iz glavnog foldera repozitorija:

```
copy probni_podaci\*.csv podaci
```

Na Linuxu: `cp probni_podaci/*.csv podaci/`

Ako u folderu `podaci` već ima `.csv` fajlova, prvo ih obrisati, da se stari i novi podaci ne pomiješaju. Kopiranje poništava sve što je u programu uneseno.

## Kompajliranje

Potreban je `g++` sa podrškom za C++17. Komande se pokreću iz glavnog foldera repozitorija.

Program za zaposlene:

```
g++ -std=c++17 -Wall -Wextra zajednicko/*.cpp zaposleni/*.cpp -o program_zaposleni.exe
```

Program za kandidate:

```
g++ -std=c++17 -Wall -Wextra zajednicko/*.cpp kandidati/*.cpp -o program_kandidati.exe
```

Kod se mora kompajlirati bez upozorenja.

## Pokretanje

Programi se takođe pokreću iz glavnog foldera:

```
.\program_zaposleni.exe
.\program_kandidati.exe
```

## Testovi

Testovi su u folderu `testovi`. Kompajliraju se i pokreću iz glavnog foldera:

```
g++ -std=c++17 -Wall -Wextra testovi/*.cpp zajednicko/*.cpp -o program_testovi.exe
.\program_testovi.exe
```

Program ispiše svaki test i na kraju koliko ih je prošlo, a koliko palo. Primjer kako se dodaje novi test je na početku fajla [testovi/testovi.h](testovi/testovi.h).
