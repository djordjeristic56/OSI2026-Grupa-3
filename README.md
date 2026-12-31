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
| `dokumenti` | projektna dokumentacija |

## Format podataka

Podaci su u CSV fajlovima u folderu `podaci`. Polja, redoslijed i primjeri su u dokumentu [Format fajlova](dokumenti/format-fajlova.md).

## Kompajliranje

Potreban je `g++` sa podrškom za C++17. Komande se pokreću iz glavnog foldera repozitorija.

Program za zaposlene:

```
g++ -std=c++17 -Wall -Wextra zajednicko/*.cpp zaposleni/main.cpp -o program_zaposleni.exe
```

Program za kandidate:

```
g++ -std=c++17 -Wall -Wextra zajednicko/*.cpp kandidati/main.cpp -o program_kandidati.exe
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
