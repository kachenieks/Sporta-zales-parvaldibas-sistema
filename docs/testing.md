# Programmas testēšana

Programmas testēšanai tiek izmantoti automatizētie testi un manuālas funkcionalitātes pārbaudes. Automatizētie testi atrodas failā `tests/test_main.cpp`.

Testi pārbauda klašu darbību, datu validāciju, sistēmas loģiku, abonementu derīgumu, nodarbību pārvaldību, apmeklējumu uzskaiti un datu saglabāšanu failos.

Sākotnējā testu sagatavošanā tika izmantoti arī mākslīgā intelekta rīki, kuru izmantošana aprakstīta [README.md](../README.md) failā.

## Automatizēto testu rezultāti

| Pārbaude | Sagaidāmais rezultāts | Rezultāts |
|---|---|---|
| `make test` | Visi testi veiksmīgi izpildīti | Izpildīts |
| Datu validācija | Nekorekti dati tiek noraidīti | Izpildīts |
| Nodarbības datuma maiņa | Nederīgs abonements tiek noraidīts | Izpildīts |
| Treneru meklēšana | Atbilstošais treneris tiek atrasts | Izpildīts |
| Apmeklējumi pēc datuma | Korekta ierakstu atlase | Izpildīts |
| Abonementu derīgums | Pareizi noteikts derīguma periods | Izpildīts |
| Datu saglabāšana un ielasīšana | Dati tiek atjaunoti | Izpildīts |
| Bojāts ieraksts | Bojātais ieraksts tiek izlaists | Izpildīts |
| Trūkstoši datu faili | Programma turpina darbu | Izpildīts |

## Testu palaišana

Automatizēto testu izpildei izmanto komandu:

```bash
make test
```

Pēc veiksmīgas testu izpildes programma parāda paziņojumu:

```text
Visi testi veiksmīgi izpildīti.
```

## Koda kvalitātes pārbaude

Koda kvalitātes pārbaudei izmantots Clang-Tidy,
izpildot komandu `make lint`.

Sākotnējā pārbaudē tika konstatēti trīs koda
lasāmības brīdinājumi, kuri tika novērsti.

Atkārtotajā pārbaudē netika konstatēti
nefiltrēti brīdinājumi.

## Secinājumi

Automatizētie testi ir veiksmīgi izpildīti. Tie apliecina pārbaudītās programmas funkcionalitātes atbilstību paredzētajiem darbības nosacījumiem.
