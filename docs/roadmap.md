# Roadmapa AirScan CZ

## 1.0.0-rc.1 – rozsah kandidáta
Cíl: Quansheng UV-K1, F4HWN Fusion 7.0.0, ABI 1/API 4. RX-only. Kandidát obsahuje softwarový rozsah etap 0.1–0.5; vývojové PR zůstávají oddělené od hlavní větve do akceptace.

| Etapa | Implementace | Zbývající ověření |
| --- | --- | --- |
| 0.2 | Stabilizace, ruční RF profily, HOLD, integrační testy | AM audio, účinek rušení, paměti, absence TX |
| 0.3 | Scan listy 0–24, EVERY, deduplikace a limit, měření intervalu přeladění | Reálný průchod seznamem, krátké signály |
| 0.4 | Ruční priorita bez preempce, nastavitelný SQL, diagnostika a bezpečné API kontroly | Priorita a ovládání na zařízení |
| 0.5 | Explicitní volitelný agregovaný USB snapshot a offline HTML přehled pro PC/RPi | USB CDC a návrat Live Viewer |
| 1.0 | Opakovaný build a hash, instalace, rollback, akceptační protokol | Kompletní HW akceptace, licence, schválení release |

## Záměrně mimo RC
Automatické přepínání RF zisku a změny výchozích časů skenování nejsou podloženy fyzickým měřením. Původní AGC je výchozí. Automatická RF regulace ani zrychlení skenu nejsou deklarovány jako dokončené funkce. Hodnoty časů, citlivost a přínos ručních profilů se ověří v HW akceptaci. Export neobsahuje zvuk ani názvy/frekvence kanálů; nejde o nepřetržité streamování.

## Gate stabilního vydání
Viz [acceptance.md](acceptance.md). Úspěšné CI nenahrazuje fyzické měření. Pokud experimentální profily nepřinesou doložený přínos, omezit jejich podporu nebo oddělit od stabilní aplikace. Do vyjasnění licence nevydávat stabilní release.
