# Changelog

## 1.0.0-rc.1 – kandidát
- Volitelná priorita mezi běžnými kanály, bez přerušení aktivního příjmu.
- Diagnostika intervalů přeladění a agregovaný jednorázový USB export; offline HTML přehled pro Raspberry Pi/PC.
- Kontroly povinných API callbacků, rozšířená simulace, kontrola shodného opakovaného buildu a SHA-256.
- Fyzická akceptace dosud neprovedena, automatika zisku záměrně není součástí kandidáta.

## 0.3.0 – experimentální scan listy
- Čtecí filtrování pamětí podle scan listu API 4, klávesy 5/6, seznam 0 = všechny paměti.
- Podpora kanálů EVERY, bezpečné prázdné seznamy, indikace překročení kapacity.
- Host integrační testy nad připnutým SDK včetně přechodů seznamů a návratu do původního VFO.
- Fyzická akceptace odložena; rychlost skenování a RF automatika beze změny.

## 0.2.0 – experimentální Anti-Overload
- Ruční A/B volba původního AGC a tří RF profilů z upstream FoxHunt v7.0.0.
- Uložení a obnovení REG13 a konfiguračních bitů REG7E; bez zápisů do TX registrů.
- Oprava AM AF cesty podle radio.c UV-K1 a režimu HOLD (bez automatického timeoutu).
- Statistika se resetuje při změně zisku; RSSI není gain-kompenzováno.
- Doplňkové testy masek, obnovení a HOLD; blokace z AUTO se v HOLD neuplatní, po návratu do AUTO nový interval setrvání.
- Připnutí upstream commitu a odmítnutí změněných sledovaných souborů; kontrola nového CI a fyzický test zůstávají podmínkou akceptace.
- Automatická regulace zůstává odložena do získání měření.

## 0.1.0 – experimentální zdrojový prototyp
- Import unikátních leteckých pamětí přes API 4.
- RX skener, nastavitelný práh, ochrana proti dlouhému signálu, statistiky, HOLD.
- Hostitelské testy logiky, skript pro upstream build a CI.
- ARM sestavení a test na zařízení zatím neověřeny.
- Specifikace samostatného experimentu Anti-Overload pro rušení z 102 MHz.
