# Probni podaci

Izmišljeni podaci za isprobavanje programa. Zapisani su po dokumentu [Format fajlova](../dokumenti/format-fajlova.md). Kako se kopiraju u folder `podaci` piše u [glavnom README](../README.md#probni-podaci).

## Prijava

Korisnička imena su u `nalozi.csv` (zaposleni) i `kandidati.csv` (kandidati). Nalog `admin` ima lozinku `admin123`, a svi ostali `proba123`. U fajlovima su lozinke šifrovane.

Prva prijava traži promjenu lozinke za zaposlene 1, 4 i 9 i kandidata 1.

## Šta se može provjeriti

Brojevi su oznake (`id`), a datumi su složeni prema 31.12.2026.

| Zaposleni | Slučaj |
|---|---|
| 1 | jedini aktivni administrator, ne može se deaktivirati |
| 2, 10 | deaktiviran administrator i deaktiviran instruktor |
| 3, 4 | referenti |
| 5 | instruktor bez posebnosti, ima dva kandidata |
| 6 | kategorije A i B, a vozilo je A, pa kandidatu za B treba zamjena |
| 7 | vozilu je istekla registracija |
| 8 | kategorije C i D, a vozilo je C, pa kandidatu za D treba zamjena |
| 9 | vozilo je na servisu |
| 11, 12 | instruktori prve pomoći |

| Vozilo | Slučaj |
|---|---|
| 2 | ima završen servis |
| 3 | zadužio ga je deaktiviran instruktor, pa je slobodno kao zamjena |
| 4 | registracija je istekla 15.11.2026. |
| 5 | na servisu od 29.12.2026. |
| 7 | registracija ističe 20.01.2027. |

| Kandidat | Slučaj |
|---|---|
| 1, 2 | isto ime i prezime, različito korisničko ime |
| 3, 4, 5 | na obuci, a instruktorovo vozilo se ne može koristiti |
| 6 | položio teorijski ispit |
| 7 | položio teorijski ispit i označen kao spreman za praktični |
| 8 | pao praktični ispit, čeka dodatne časove |
| 9 | pao praktični ispit, ostala su mu 2 dodatna časa |
| 10 | završio obuku |

Pitanja ima 42, iz 5 oblasti. Pitanja 17 i 26 su deaktivirana i ne smiju se pojaviti na testu. Pitanja su preformulisana s [driver.ba](https://driver.ba/pitanja/b-kategorija), a bodovi su naš izbor.

Kandidati još nemaju časove, uplate, zaduženja ni ispite. Zato su statusi kandidata 6 do 10 samo upisani, bez zapisa koji bi inače stajali iza njih.

## Izmjene

- Fajlovi se mijenjaju u uređivaču teksta (npr. VS Code) i čuvaju kao UTF-8 bez BOM-a. Ne čuvati ih iz Excela, jer može promijeniti datume i obrisati nulu na početku JMBG-a.
- Kad se promijeni ime ili prezime, treba promijeniti i `korisnickoIme`: `ime.prezime`, malim slovima i bez kvačica. Oznake i lozinke ostaju iste.
- JMBG-ovi imaju 13 cifara, ali namjerno pogrešnu kontrolnu cifru, da ne pripadaju nikome. Stvarni podaci ne smiju u repozitorij.
