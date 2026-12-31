# Format fajlova s podacima

Ovdje piše kako izgleda svaki fajl u folderu `podaci`, da oba programa čitaju i pišu isto. Klase, fajlovi i enumi su sa strane 4 „Zadatka grupe“ (verzija 3), a pravila iz specifikacije, verzija 2.1.

**Status: prijedlog.** Kod za fajlove se piše tek kad grupa potvrdi ovaj opis. Šta još treba provjeriti piše [na kraju](#šta-treba-potvrditi).

## Opšta pravila

1. Podaci su u `.csv` fajlovima, a parametri u `konfiguracija.txt`. Kodiranje je UTF-8 bez BOM-a.
2. Prvi red je zaglavlje s nazivima kolona, tačno kao u ovom dokumentu. Prazan fajl s podacima ima samo zaglavlje.
3. Jedan red je jedan zapis. Polja razdvaja tačka-zarez (`;`), a na kraju reda nema `;`.
4. Više vrijednosti u jednom polju razdvaja zarez, bez razmaka: `B,C`. Takva polja sadrže samo oznake, brojeve ili enume, nikad slobodan tekst.
5. Znak `;` i novi red nisu dozvoljeni u unosu teksta. Program prikaže poruku i traži ponovni unos. Zarez u tekstu je dozvoljen. Navodnici nemaju posebno značenje.
6. Prazno polje znači da vrijednosti nema. Dozvoljeno je samo tamo gdje u opisu piše „može biti prazno“.
7. Red se pri čitanju ne skraćuje i razmaci se ne brišu. Uklanja se samo `\r` na kraju reda, ako postoji.
8. Fajl je oštećen ako zaglavlje nije ispravno, ako red nema tačan broj polja ili ako vrijednost nije ispravna. Program tada javlja naziv fajla i ništa ne upisuje.

### Zapis vrijednosti

| Vrsta | Zapis | Primjer |
|---|---|---|
| Oznaka (ID) | cijeli broj od 1, za jedan veći od najvećeg u tom fajlu; ne mijenja se | `7` |
| Datum | `DD.MM.GGGG.`, s tačkom na kraju | `11.01.2027.` |
| Vrijeme | `HH:MM` | `08:00` |
| Iznos | cijeli broj feninga | `120000` je 1.200,00 KM |
| Da/ne | `1` je da, `0` je ne | `1` |
| Enum | naziv vrijednosti, tačno kao u tabeli enuma | `NaCekanju` |
| JMBG, telefon | tekst, jer mogu početi nulom | `0101008000000` |

Kolona koja se završava na `Id` je oznaka zapisa iz drugog fajla. Kandidati i zaposleni imaju odvojene oznake, pa kandidat 1 i zaposleni 1 nisu ista osoba.

### Lozinka

Lozinka se čuva šifrovana (Cezarova šifra, pomak 3, znakovi od 32 do 126). Šifrovana lozinka može sadržati `;`, jer se cifra `8` pretvara u `;`. Zato važi:

- `lozinka` je uvijek **posljednja kolona** u `nalozi.csv` i `kandidati.csv`.
- U ta dva fajla sve poslije pretposljednjeg polja, do kraja reda, pripada lozinci. Znak `;` se tu ne tumači kao razdvajanje.
- Lozinka može imati samo znakove od 32 do 126, dakle bez č, ć, ž, š i đ.

### Enumi

| Enum | Vrijednosti |
|---|---|
| `Uloga` | `Administrator`, `Referent`, `Instruktor`, `InstruktorPrvePomoci`, `Kandidat` |
| `Kategorija` | `A`, `B`, `C`, `D` |
| `StatusCasa` | `NaCekanju`, `Potvrdjen`, `Odbijen`, `Povucen`, `Istekao`, `Otkazan`, `Odrzan`, `NijeOdrzan` |
| `StatusKandidata` | `NaObuci`, `PolozenTeorijski`, `CekaDodatneCasove`, `DodatnaObuka`, `ZavrsenaObuka` |
| `StatusZaduzenja` | `Neplaceno`, `DjelimicnoPlaceno`, `Placeno` |
| `VrstaZaduzenja` | `Obuka`, `DodatniCas`, `TaksaPonovniIzlazak` |
| `VrstaIspita` | `Teorijski`, `Prakticni` |

- `StatusZaduzenja` se ne upisuje u fajl, nego se računa iz preostalog iznosa.
- Uloga `Kandidat` se ne upisuje u `nalozi.csv`, jer su kandidati u `kandidati.csv`.

## Fajlovi

| Fajl | Jedan red je |
|---|---|
| [`nalozi.csv`](#nalozicsv) | nalog zaposlenog |
| [`kandidati.csv`](#kandidaticsv) | kandidat i njegov nalog |
| [`vozila.csv`](#vozilacsv) | vozilo |
| [`servisi.csv`](#servisicsv) | jedan servis vozila |
| [`pitanja.csv`](#pitanjacsv) | pitanje za probni test |
| [`testovi.csv`](#testovicsv) | urađen probni test |
| [`grupe.csv`](#grupecsv) | grupa kandidata |
| [`termini_nastave.csv`](#termini_nastavecsv) | termin teorije ili prve pomoći |
| [`prisustvo.csv`](#prisustvocsv) | prisustvo jednog kandidata na terminu |
| [`casovi_voznje.csv`](#casovi_voznjecsv) | čas vožnje ili zahtjev za čas |
| [`zaduzenja.csv`](#zaduzenjacsv) | zaduženje ili rata |
| [`uplate.csv`](#uplatecsv) | uplata |
| [`raspodjela_uplata.csv`](#raspodjela_uplatacsv) | dio uplate za jedno zaduženje |
| [`ispiti.csv`](#ispiticsv) | prijava na ispit i rezultat |
| [`konfiguracija.txt`](#konfiguracijatxt) | parametar sistema |

Svi podaci u primjerima su izmišljeni. U svakom primjeru prvi red je zaglavlje.

### nalozi.csv

```
id;uloga;ime;prezime;korisnickoIme;kategorije;voziloId;aktivan;pocetnaLozinka;lozinka
2;Instruktor;Petar;Petrović;petar.petrovic;B,C;1;1;0;yr}qmd45
```

| Kolona | Opis |
|---|---|
| `id` | oznaka zaposlenog |
| `uloga` | enum `Uloga`, osim vrijednosti `Kandidat` |
| `ime`, `prezime` | tekst |
| `korisnickoIme` | jedinstveno u `nalozi.csv` i `kandidati.csv` zajedno |
| `kategorije` | jedna ili više kategorija; prazno ako nije `Instruktor` |
| `voziloId` | zaduženo vozilo; prazno ako nije `Instruktor` |
| `aktivan` | `0` ako je nalog deaktiviran |
| `pocetnaLozinka` | `1` dok korisnik ne promijeni početnu lozinku |
| `lozinka` | šifrovana lozinka |

Kad fajl ne postoji, uz zaglavlje se upisuje početni administrator (`admin`, `admin123`):

```
1;Administrator;Admin;Admin;admin;;;1;1;dgplq456
```

### kandidati.csv

```
id;ime;prezime;jmbg;datumRodjenja;telefon;adresa;kategorija;instruktorId;datumUpisa;status;preostaliDodatniCasovi;datumSpreman;spremanInstruktorId;korisnickoIme;aktivan;pocetnaLozinka;lozinka
1;Marko;Marković;0101008000000;01.01.2008.;065000000;Izmišljena 1, Banja Luka;B;2;11.01.2027.;NaObuci;0;;;marko.markovic;1;1;nW7pz<sd
```

| Kolona | Opis |
|---|---|
| `id` | oznaka kandidata |
| `ime`, `prezime`, `telefon`, `adresa` | tekst |
| `jmbg` | 13 cifara |
| `datumRodjenja`, `datumUpisa` | datum |
| `kategorija` | enum `Kategorija` |
| `instruktorId` | instruktor iz `nalozi.csv` |
| `status` | enum `StatusKandidata` |
| `preostaliDodatniCasovi` | dodatni časovi iz UC-17 koje još mora odvesti, inače `0` |
| `datumSpreman` | kad je označen kao spreman za ispit; može biti prazno |
| `spremanInstruktorId` | ko ga je označio; prazno kad i `datumSpreman` |
| `korisnickoIme`, `aktivan`, `pocetnaLozinka`, `lozinka` | isto kao u `nalozi.csv` |

### vozila.csv

```
id;marka;model;registracija;kategorija;istekRegistracije
1;Škoda;Fabia;A00-A-000;B;15.09.2027.
```

| Kolona | Opis |
|---|---|
| `id` | oznaka vozila |
| `marka`, `model` | tekst |
| `registracija` | registarska oznaka, jedinstvena |
| `kategorija` | enum `Kategorija` |
| `istekRegistracije` | datum |

Vozilo je na servisu ako u `servisi.csv` ima red s praznim `datumZavrsetka`.

### servisi.csv

```
id;voziloId;datumPocetka;datumZavrsetka;opis
1;1;04.01.2027.;05.01.2027.;Zamjena ulja, filtera i kočnica
```

| Kolona | Opis |
|---|---|
| `id` | oznaka servisa |
| `voziloId` | vozilo |
| `datumPocetka` | datum |
| `datumZavrsetka` | prazno dok je vozilo na servisu |
| `opis` | tekst |

### pitanja.csv

```
id;oblast;tekst;odgovor1;odgovor2;odgovor3;odgovor4;tacanOdgovor;bodovi;aktivno
1;Saobraćajni znakovi;Šta vozač mora uraditi kod znaka STOP?;Zaustaviti vozilo;Samo usporiti;Dati zvučni signal;;1;3;1
```

| Kolona | Opis |
|---|---|
| `id` | oznaka pitanja |
| `oblast`, `tekst` | tekst |
| `odgovor1`, `odgovor2` | tekst, obavezni |
| `odgovor3`, `odgovor4` | mogu biti prazni; `odgovor4` samo ako postoji `odgovor3` |
| `tacanOdgovor` | redni broj ponuđenog odgovora, od 1 do 4 |
| `bodovi` | od 1 do 5 |
| `aktivno` | `0` ako je pitanje deaktivirano |

Odgovori su u posebnim kolonama jer njihov tekst može sadržati zarez.

### testovi.csv

```
id;kandidatId;datum;vrijeme;osvojeniBodovi;maksimalniBodovi;polozen;pogresnaPitanja;pogresniOdgovori
1;1;20.01.2027.;18:30;52;60;0;4,17,23;2,1,3
```

| Kolona | Opis |
|---|---|
| `id` | oznaka testa; veća oznaka znači noviji test |
| `kandidatId` | kandidat |
| `datum`, `vrijeme` | datum i vrijeme testa |
| `osvojeniBodovi`, `maksimalniBodovi` | cijeli brojevi; iz njih se računa procenat |
| `polozen` | da/ne, po pragu koji je važio na dan testa |
| `pogresnaPitanja` | oznake pogrešno odgovorenih pitanja; može biti prazno |
| `pogresniOdgovori` | redni brojevi odgovora kandidata, istim redoslijedom; prazno kad i `pogresnaPitanja` |

U primjeru je na pitanje 4 odgovoreno 2, na 17 odgovoreno 1, a na 23 odgovoreno 3.

### grupe.csv

```
id;naziv;kategorija;kandidati
1;Jutarnja grupa;B;1,2,5
```

| Kolona | Opis |
|---|---|
| `id` | oznaka grupe |
| `naziv` | tekst |
| `kategorija` | enum `Kategorija` |
| `kandidati` | oznake kandidata, najmanje jedna |

### termini_nastave.csv

```
id;vrsta;grupaId;datum;vrijemePocetka;brojCasova;instruktorId
1;PrvaPomoc;1;16.01.2027.;10:00;3;4
```

| Kolona | Opis |
|---|---|
| `id` | oznaka termina |
| `vrsta` | `Teorija` ili `PrvaPomoc`; nije enum, nego samo kaže da li se pravi `TerminTeorije` ili `TerminPrvePomoci` |
| `grupaId` | grupa |
| `datum`, `vrijemePocetka` | datum i vrijeme |
| `brojCasova` | jedan čas traje 60 minuta |
| `instruktorId` | instruktor prve pomoći iz `nalozi.csv`; prazno za `Teorija` |

Otkazan termin se briše iz fajla. Termin koji je održan se ne briše.

### prisustvo.csv

```
id;terminId;kandidatId;prisutan
1;1;1;1
```

| Kolona | Opis |
|---|---|
| `id` | oznaka prisustva |
| `terminId` | termin |
| `kandidatId` | kandidat |
| `prisutan` | da/ne |

Za isti termin i kandidata postoji najviše jedan red. Ispravka mijenja taj red.

### casovi_voznje.csv

```
id;kandidatId;instruktorId;voziloId;datum;vrijemePocetka;status;razlog;biljeska
1;1;2;1;18.01.2027.;10:00;Odrzan;;Dobro parkira, treba vježbati kružni tok.
```

| Kolona | Opis |
|---|---|
| `id` | oznaka časa |
| `kandidatId`, `voziloId` | kandidat i vozilo |
| `instruktorId` | instruktor iz `nalozi.csv` |
| `datum`, `vrijemePocetka` | datum i pun sat; čas traje 60 minuta |
| `status` | enum `StatusCasa` |
| `razlog` | razlog odbijanja, otkazivanja ili neodržavanja; može biti prazno |
| `biljeska` | do 300 znakova; prazno ako status nije `Odrzan` |

Kad čas otkaže instruktor, `razlog` je obavezan. Kad ga otkaže kandidat, `razlog` je prazan.

### zaduzenja.csv

```
id;kandidatId;vrsta;iznos;preostalo;datumUpisa;datumDospijeca
2;1;Obuka;20000;15000;11.01.2027.;10.02.2027.
```

| Kolona | Opis |
|---|---|
| `id` | oznaka zaduženja |
| `kandidatId` | kandidat |
| `vrsta` | enum `VrstaZaduzenja` |
| `iznos` | cijeli iznos u feninzima |
| `preostalo` | neplaćeni dio u feninzima, od 0 do `iznos` |
| `datumUpisa` | datum kad je zaduženje upisano |
| `datumDospijeca` | datum do kojeg treba platiti |

Svaka rata je poseban red. `StatusZaduzenja` se računa: `Placeno` ako je `preostalo` 0, `Neplaceno` ako je `preostalo` jednako `iznos`, inače `DjelimicnoPlaceno`.

### uplate.csv

```
id;kandidatId;datum;iznos
1;1;11.01.2027.;25000
```

| Kolona | Opis |
|---|---|
| `id` | oznaka uplate, ujedno i broj potvrde |
| `kandidatId` | kandidat |
| `datum` | datum |
| `iznos` | ukupan iznos u feninzima |

Na koja je zaduženja uplata raspoređena piše u `raspodjela_uplata.csv`.

### raspodjela_uplata.csv

```
id;uplataId;zaduzenjeId;iznos
1;1;1;20000
2;1;2;5000
```

| Kolona | Opis |
|---|---|
| `id` | oznaka raspodjele |
| `uplataId` | uplata |
| `zaduzenjeId` | zaduženje na koje ide ovaj dio uplate |
| `iznos` | dio uplate u feninzima |

Zbir raspodjele jedne uplate jednak je njenom iznosu. U primjeru je uplata 1 od 250,00 KM raspoređena na zaduženje 1 (200,00 KM) i zaduženje 2 (50,00 KM). Raspodjela je potrebna za izvještaj o prihodima po vrsti zaduženja (UC-13).

### ispiti.csv

```
id;kandidatId;instruktorId;vrsta;datum;brojIzlaska;polozen
1;1;2;Teorijski;22.03.2027.;1;1
```

| Kolona | Opis |
|---|---|
| `id` | oznaka prijave |
| `kandidatId` | kandidat |
| `instruktorId` | instruktor kandidata u trenutku prijave, za izvještaj o prolaznosti |
| `vrsta` | enum `VrstaIspita` |
| `datum` | datum ispita |
| `brojIzlaska` | redni broj izlaska na tu vrstu ispita, od 1 |
| `polozen` | `1` ako je položio, `0` ako nije; prazno dok rezultat nije unesen |

Otkazana prijava se briše iz fajla. Prijava s rezultatom se ne briše.

### konfiguracija.txt

Nema zaglavlja. U svakom redu je `NAZIV=vrijednost`, bez razmaka oko znaka `=`. Svih 15 parametara mora postojati, svaki tačno jednom. Redoslijed pri upisu je kao ispod, a pri čitanju nije bitan. Početne vrijednosti su iz odjeljka 2.5.3 specifikacije:

```
CIJENA_OBUKE_A=80000
CIJENA_OBUKE_B=120000
CIJENA_OBUKE_C=150000
CIJENA_OBUKE_D=200000
CIJENA_DODATNOG_CASA=3000
MAX_BROJ_RATA=6
MIN_CASOVA_TEORIJE=40
MIN_CASOVA_PRVE_POMOCI=9
MIN_CASOVA_VOZNJE=35
BROJ_PITANJA_TESTA=20
PRAG_PROLAZNOSTI=90
DANI_DO_PONOVNE_PRIJAVE=15
TAKSA_PONOVNI_IZLAZAK=5000
POCETAK_RADA=08:00
KRAJ_RADA=20:00
```

Cijene i taksa su u feninzima, a prag je cijeli broj procenata.

## Šta se ne čuva, nego računa

- **Časovi teorije i prve pomoći:** zbir `brojCasova` za termine te vrste na kojima je kandidat bio prisutan.
- **Odvoženi časovi:** broj časova kandidata sa statusom `Odrzan`.
- **Dug:** zbir `preostalo` za zaduženja kandidata. Za dospjeli dug računaju se samo ona kojima je `datumDospijeca` danas ili ranije.

## Šta treba potvrditi

Razlike od strane 4 „Zadatka grupe“:

- [ ] Da li je vozilo na servisu ne čuva se u `vozila.csv`, nego se vidi iz `servisi.csv`.
- [ ] Procenat probnog testa se ne čuva, nego se računa iz bodova.
- [ ] Broj potvrde nije posebno polje, nego je to `id` uplate.

Ostalo:

- [ ] Polja su usklađena s klasama modela (#46).
- [ ] Grupa je potvrdila opis.
