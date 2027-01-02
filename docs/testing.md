# Pārbaudes ceļvedis

Sagatavotās mācību versijas ChatGPT pārbauda ar C++17 kompilatoru un `make test`. Testi ietver modeļus, drošu ievadi, sistēmas loģiku, datu ielasīšanu un saglabāšanu. Gala kontrolpunkta papildtesti pārbauda arī nederīgas e-pasta adreses, nederīgas cenas, nodarbības pārcelšanu, divus atvērtus apmeklējumus, datuma filtru un treneru meklēšanu.

Clang-Tidy izpilde nav apstiprināta, jo sagatavošanas vidē rīks nav pieejams. Studentiem jāpalaiž `make lint` savā vidē, jāpārskata brīdinājumi un vajadzības gadījumā jāveic labojumi.

## Studentu pārbaudes uz sava datora

Aizpildiet faktisko rezultātu pēc pārbaudes; nav iepriekš atzīmēti nepārbaudīti rezultāti.

| Pārbaude | Sagaidāmais rezultāts | Faktiskais rezultāts |
| --- | --- | --- |
| make rebuild | Kompilējas | Jāpārbauda |
| make test | Visi testi izpildīti | Jāpārbauda |
| make lint | Brīdinājumi pārskatīti | Jāpārbauda |
| Nepareiza ievade | Programma turpina darbu | Jāpārbauda |
| Nodarbības datuma maiņa | Nederīgs abonements noraidīts | Jāpārbauda |
| Treneru meklēšana | Atbilstošais treneris atrasts | Jāpārbauda |
| Apmeklējumi pēc datuma | Korekta atlase | Jāpārbauda |
| Programmas restartēšana | Iepriekšējie dati saglabājas | Jāpārbauda |
| Bojāts ieraksts | Brīdinājums, citi ieraksti ielasīti | Jāpārbauda |

Testēšanai izmantojiet izdomātus piemērus un atsevišķu datu mapi. README pievienojiet tikai reāli uzņemtus ekrānšāviņus. Git vēsturē uzrādiet faktisko darbu un MI rīku izmantošanu.
