# Sporta zāles pārvaldības sistēma

C++ konsoles programma sporta zāles administratoram. Ar to var pārvaldīt klientus, abonementus, trenerus, treniņu nodarbības un apmeklējumus, kā arī apskatīt statistiku. Visi dati tiek saglabāti teksta failos un automātiski ielasīti nākamajā palaišanas reizē.

Projekta izstrādātāji: **Katrīna Blažkova** un **Markuss Šterns**.

## Projekta ideja un aktualitāte

Mazas un vidējas sporta zāles bieži vēl uzskaiti veic piezīmēs vai Excel tabulās. Tas apgrūtina atbildes uz ikdienas jautājumiem: vai klientam ir derīgs abonements, cik vietu atlicis nodarbībā, kurš treneris kurā laikā strādā un cik naudas ienesuši abonementi.

Šī programma apvieno šīs darbības vienā vietā. Administrators var reģistrēt klienta ierašanos tikai tad, ja abonements ir derīgs, nevar pārpildīt nodarbību un var redzēt, kuras nodarbības ir populārākās.

## Funkcionalitāte

- **Klienti** – pievienošana, meklēšana (pēc ID, vārda, tālruņa vai e-pasta), rediģēšana, dzēšana un saraksts ar abonementa statusu.
- **Abonementi** – abonementu veidi (nosaukums, ilgums dienās, cena), piešķiršana klientam, pagarināšana, derīguma pārbaude un klienta abonementu vēsture.
- **Treneri** – pievienošana, meklēšana pēc ID, vārda, tālruņa vai specializācijas, rediģēšana, dzēšana, specializācija, trenera nodarbību apskate un trenera piesaiste nodarbībai.
- **Treniņu nodarbības** – izveide ar datumu, laiku, treneri un dalībnieku limitu, rediģēšana, klientu reģistrēšana un reģistrācijas atcelšana, dalībnieku saraksts.
- **Apmeklējumi** – ierašanās un aiziešana, apmeklējumu vēsture, filtrēšana pēc datuma, šobrīd zālē esošie klienti. Ieeja tiek atļauta tikai ar derīgu abonementu.
- **Statistika** – klientu skaits, aktīvie abonementi, apmeklējumi, ieņēmumi (kopā un pa abonementu veidiem) un populārākās nodarbības.
- **Datu saglabāšana** – pēc katras izmaiņas dati tiek ierakstīti failos `data/` mapē, un programma tos ielasa startā.

Biznesa noteikumi, ko programma kontrolē:

- nodarbībai var reģistrēt tikai klientu, kuram nodarbības datumā ir derīgs abonements;
- nevar pārsniegt nodarbības limitu un nevar reģistrēt vienu klientu divreiz;
- treneris nevar vadīt divas nodarbības vienā datumā un laikā;
- mainot nodarbības informāciju, jau reģistrētajiem dalībniekiem tiek atkārtoti pārbaudīts abonements;
- atvērts apmeklējums vienam klientam var būt tikai viens, arī ielasot datus no faila;
- nevar dzēst treneri, kuram ir nodarbības, un abonementa veidu, kas jau piešķirts klientiem;
- abonementa pagarinājums sākas dienu pēc pašreizējā abonementa beigām (vai šodien, ja abonements jau beidzies);
- abonementa cena tiek saglabāta piešķiršanas brīdī, tāpēc vēlāka cenu maiņa neietekmē ieņēmumu statistiku;
- dzēšot klientu, tiek dzēsti arī viņa abonementi, apmeklējumi un nodarbību reģistrācijas (pirms tam programma jautā apstiprinājumu).

## Izmantotās tehnoloģijas un to izvēles pamatojums

| Tehnoloģija | Kāpēc izvēlēta |
| --- | --- |
| C++17 un standarta bibliotēka (`string`, `vector`, `map`, `algorithm`, `fstream`, `functional`, `ctime`) | Izmanto standarta C++ bibliotēku; nav vajadzīgas trešo pušu bibliotēkas. Windows konsoles kodējumam tiek izmantota platformas galvene. |
| Teksta faili (lauki atdalīti ar vertikālu svītru) | Vienkārši lasāmi un labojami ar parastu redaktoru, kas ērti pārbaudīt un demonstrēt. Datubāze šādam apjomam nav nepieciešama. |
| Mantošana (`Person` → `Client`, `Trainer`) | Klientam un trenerim ir kopīgi lauki (vārds, uzvārds, tālrunis) un uzvedība; kopīgais kods atrodas vienā vietā. |
| Izņēmumi (`try/catch`) | Modeļa klases un `GymSystem` met `std::invalid_argument`, ja dati vai darbība nav pareiza; izvēlne to noķer un parāda paziņojumu. |
| `cassert` | Vienībtesti bez ārējām bibliotēkām. |
| Clang-Tidy | Automātiska koda kvalitātes pārbaude (`.clang-tidy` failā iestatītas `bugprone`, `performance`, `readability` un `modernize` pārbaudes). |
| Makefile | Vienkārša būvēšana, palaišana, testēšana un lint ar vienu komandu. |

## Uzstādīšana un palaišana

Nepieciešams: `g++` ar C++17 atbalstu, `make`. Koda kvalitātes pārbaudei papildus nepieciešams clang-tidy.

```bash
make          # uzbūvē programmu (build/gym)
make run      # uzbūvē un palaiž programmu
make test     # uzbūvē un palaiž vienībtestus
make lint     # pārbauda kodu ar clang-tidy
make clean    # izdzēš build mapi un testu pagaidu failus
make rebuild  # notīra un uzbūvē no jauna
make help     # parāda komandu sarakstu
```

Programmu jāpalaiž no projekta saknes mapes, jo noklusējuma datu mape ir `data/`. Citu mapi var norādīt kā argumentu: `./build/gym cita_mape/` (mapei jau jāeksistē).

Pirmajā palaišanā datu failu vēl nav, tāpēc programma parāda brīdinājumus un pievieno četrus standarta abonementu veidus (dienas, mēneša, 3 mēnešu un gada). Faili tiek izveidoti pēc pirmās saglabāšanas. Ievades beigas (Ctrl+D) programma apstrādā korekti: saglabā datus un aizveras.

### Datu faili

Katrs ieraksts ir vienā rindā, lauki atdalīti ar `|`. Ievadē simbols `|` tiek automātiski aizvietots ar `/`.

| Fails | Lauki |
| --- | --- |
| `plans.txt` | id, nosaukums, ilgums dienās, cena |
| `clients.txt` | id, vārds, uzvārds, tālrunis, e-pasts, reģistrācijas datums |
| `trainers.txt` | id, vārds, uzvārds, tālrunis, specializācija |
| `memberships.txt` | id, klienta id, veida id, sākuma datums, beigu datums, samaksātā summa |
| `sessions.txt` | id, nosaukums, datums, laiks, trenera id, limits, dalībnieku id (atdalīti ar komatiem) |
| `attendance.txt` | id, klienta id, ierašanās laiks, aiziešanas laiks (tukšs, ja klients vēl ir zālē) |

Ja fails nav atrasts, programma turpina ar tukšiem datiem. Ja kāda rinda ir bojāta (nepareizs lauku skaits, nekorekts datums vai skaitlis, dublēts ID, atsauce uz neesošu klientu vai treneri), tā tiek izlaista, un startā tiek parādīts brīdinājums ar faila nosaukumu un rindas numuru. Pārējie ieraksti tiek ielasīti normāli.

## Testēšana

```bash
make test
```

Vienībtesti atrodas tests/test_main.cpp, un pārbaudēm tiek izmantota assert() funkcionalitāte no cassert.

- `Utils` funkcijas: teksta apstrāde, skaitļu parsēšana, datumu un laiku pārbaude (arī garie gadi), datumu aritmētika;
- modeļa klases: validācija, mantošana un polimorfisms, ierakstu pārvēršana tekstā un atpakaļ;
- `GymSystem` loģiku: abonementu piešķiršana un pagarināšana, nodarbību limitu un trenera aizņemtības pārbaudi, apmeklējumus, kaskādes dzēšanu, ieņēmumus un populārākās nodarbības;
- `Storage`: saglabāšanu un ielasīšanu, trūkstošus failus, bojātus ierakstus un nepieejamu mapi.

Testi saglabā pagaidu failus mapē `tests/data/` un pēc izpildes tos dzēš.

Ieteicamās manuālās pārbaudes: nekorekts tālrunis, e-pasts, datums, nezināms izvēlnes numurs, neeksistējošs ID un ievades beigas. 

### Izvades piemērs

Programmas statistikas izvades piemērs: (statistika pēc viena klienta, viena trenera, vienas nodarbības un viena apmeklējuma pievienošanas):

```text
Statistika
Klientu skaits: 1
Treneru skaits: 1
Aktīvie abonementi šodien: 1
Nodarbību skaits: 1
Apmeklējumu skaits kopā: 1
Šobrīd zālē: 0
Ieņēmumi no abonementiem kopā: 29.90 EUR
Ieņēmumi pa abonementu veidiem:
  Dienas abonements: 0.00 EUR
  Mēneša abonements: 29.90 EUR
  3 mēnešu abonements: 0.00 EUR
  Gada abonements: 0.00 EUR
Populārākās nodarbības (pēc reģistrāciju skaita):
  Rīta joga: 1
```
## Programmas ekrānuzņēmumi

### Galvenā izvēlne

Programmas galvenā izvēlne, kurā iespējams
piekļūt visām sistēmas funkcijām.

![Galvenā izvēlne](docs/screenshots/main_menu.png)

### Klientu pārvaldība

Reģistrēto klientu saraksts un informācija
par viņu abonementu statusu.

![Klientu pārvaldība](docs/screenshots/clients.png)

### Treniņu nodarbības

Izveidotās nodarbības, treneri un reģistrēto
dalībnieku skaits.

![Treniņu nodarbības](docs/screenshots/sessions.png)

### Statistika

Kopsavilkums par klientiem, abonementiem,
apmeklējumiem un ieņēmumiem.

![Statistika](docs/screenshots/statistics.png)

### Testēšana

Automatizēto testu izpildes rezultāts.

![Testēšana](docs/screenshots/tests.png)

## Arhitektūra

Pilna klašu diagramma ir failā [`docs/architecture.md`](docs/architecture.md). Īsa shēma:

```mermaid
flowchart TD
    A[main.cpp] --> B[Menu: konsoles izvēlnes]
    B --> C[GymSystem: datu un noteikumu loģika]
    B --> D[Storage: teksta faili]
    C --> E[Modeļa klases]
    D --> E
    D --> F[(data/*.txt)]
    B --> G[Utils: ievade, datumi, validācija]
    C --> G
    D --> G
    E --> G
```

Projekta mapes:

```text
include/   galvenes faili (.h)
src/       realizācija (.cpp)
data/      datu faili (tiek izveidoti darbības laikā)
tests/     vienībtesti
docs/      arhitektūras diagramma
Makefile   būvēšana, palaišana, testi, lint
```

Paskaidrojums:

- **`Person`** ir abstrakta bāzes klase ar privātiem laukiem (`id`, vārds, uzvārds, tālrunis), publiskiem getteriem un setteriem ar validāciju un aizsargātu metodi `baseFields()`, ko izmanto apakšklases. No tās manto **`Client`** (e-pasts, reģistrācijas datums) un **`Trainer`** (specializācija). Virtuālās metodes `getRole()`, `describe()` un `toRecord()` apakšklasēs darbojas dažādi.
- **`MembershipPlan`** apraksta abonementa veidu, **`Membership`** – konkrētu abonementu klientam ar sākuma un beigu datumu, **`TrainingSession`** – nodarbību ar dalībnieku sarakstu, **`AttendanceRecord`** – vienu apmeklējumu.
- **`GymSystem`** glabā visus ierakstus un satur visus biznesa noteikumus. Tā nezina neko par konsoli vai failiem, tāpēc to var testēt atsevišķi.
- **`Storage`** ielasa un saglabā datus failos, izlaižot bojātas rindas.
- **`Menu`** nolasa administratora ievadi un izsauc `GymSystem`. Realizācija sadalīta divos failos: `Menu.cpp` (galvenā izvēlne, klienti, abonementi, treneri) un `MenuSessions.cpp` (nodarbības, apmeklējumi, statistika).
- **`Utils`** satur palīgfunkcijas: drošu ievadi, datumus un validāciju. `main.cpp` palīgfunkciju nesatur.

Ieraksti uz citiem ierakstiem atsaucas ar ID (piemēram, `Membership` glabā `clientId` un `planId`). Tas ir vienkāršāks par rādītājiem un ļauj ērti saglabāt datus failos.

## Testu pārbaudes un zināmie ierobežojumi

Skatīt [testēšanas ceļvedi](docs/testing.md). Clang-Tidy ir konfigurēts, bet tā izpilde jāpārbauda izstrādes vidē.

## Mākslīgā intelekta izmantošana

Projekta izstrādes laikā darbu sadalījām vairākos posmos, strādājot ar programmas struktūru, funkcionalitāti, koda integrēšanu, testēšanu un kļūdu novēršanu.

Ņemot vērā ierobežoto izstrādes laiku svētku periodā, izmantojām arī mākslīgā intelekta rīkus ChatGPT un Claude sākotnējā prototipa ģenerēšanai, koda papildināšanai, optimizēšanai, sarežģītāku risinājumu izpratnei un dokumentācijas sagatavošanai.

AI izmantošana palīdzēja paātrināt izstrādes procesu un papildināt mūsu esošās zināšanas C++ programmēšanā.

## Turpmāko uzlabojumu idejas

- Meklēšana un kārtošana nodarbību sarakstā (pēc datuma vai trenera).
- Atskaites par periodu (ieņēmumi un apmeklējumi mēnesī).
- Brīdinājumi par abonementiem, kas drīz beigsies.
- Klientu grupu vai ģimeņu abonementi un atlaides.
- Meklēšana, kas ņem vērā latviešu burtus ar diakritiskajām zīmēm (pašlaik reģistrs tiek ignorēts tikai latīņu burtiem).
- Datu glabāšana datubāzē (piemēram, SQLite), ja ierakstu skaits būtiski pieaugtu.
- Lietotāju pieteikšanās un lomas (administrators, treneris).
- Grafiskā lietotāja saskarne.

## Izstrādātāji

- Katrīna Blažkova
- Markuss Šterns
