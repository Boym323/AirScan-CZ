# AirScan CZ 1.0.0-rc.1 – kandidát k fyzické akceptaci

Experimentální RX-only aplikace pro Quansheng UV-K1 a F4HWN Fusion 7.0.0, ABI 1 / API 4. **Nepoužívejte neověřenou binárku.**

## Funkce
- Prvních 32 unikátních leteckých nosných frekvencí z paměti (118 až méně než 137 MHz) pro vybraný scan list. Klávesy 5/6 mění seznam 0–24 (0 = všechny paměti; kanály označené „every“ patří do každého seznamu). Prázdný seznam zůstane bezpečně ztlumený; 5/6 vybere jiný seznam. Znak + označuje překročení limitu 32. Seznam se neukládá do firmware.
- AM profil převzatý z aktuálního VFO. Před spuštěním vypněte dual watch a TX.
- RSSI práh -95 dBm, dvě potvrzující měření, hystereze 4 dB, doběh 500 ms, maximální automatické setrvání 15 s.
- MENU: HOLD/SCAN, navigace: kanál, 1/3: práh, 2: statistiky, 4: RF profil 0–3, 5/6: scan list, EXIT: návrat. HOLD umožní poslech i kanálu blokovaného automatickým timeoutem; návrat do SCAN začíná nový interval setrvání.
- 7: označit/zrušit aktuální prioritní kanál; vloží jeho kontrolu mezi běžné kanály, nepřeruší aktivní příjem. Volba se resetuje po změně seznamu a EXIT.
- 2: cyklus RSSI / statistiky kanálu / diagnostika (počet automatických přeladění, poslední interval v ms; zahrnuje čekání na signál, nejde o kalibrovanou dobu syntézy).
- 0: jednorázový volitelný USB export agregovaných čítačů. USB port přebírá overlay do EXIT, Live Viewer nebude během tohoto režimu dostupný; EXIT proveďte fyzickým tlačítkem na rádiu. Y = odesláno, ! = nedostupné/selhalo. Viz [USB export](docs/usb-export.md).
- Žádné volání TX API ani změny uložených kanálů. Přímé ladění RX a obnovení VFO ještě vyžaduje ověření na zařízení.

## Sestavení
`bash build.sh` stáhne upstream v7.0.0 a ověří přesný commit `f6f34cbc3e10dd688f8348cc7f4300a859064621` i nezměněné sledované soubory před sestavením overlay. Výsledek: dist/AirScanCZ.app. GitHub Actions spouští hostitelské testy a ARM build. Bez ověření skutečného SDK a hardware nelze garantovat kompatibilitu.

## Testy
`cc -std=c11 -Wall -Wextra -Werror tests/test_core.c -o /tmp/test_core && /tmp/test_core`

## Anti-Overload (experiment)
Klávesa 4 cyklí mezi původním AGC (0) a třemi pevnými profily zisku (1–3). Profily vycházejí z FoxHunt v7.0.0; jejich účinek v AM nebyl ověřen na stanici. RSSI není kompenzováno podle zisku, proto se při změně profilu resetují statistiky. Práh RSSI se nastavuje ručně. Automatický režim zatím není implementován. Viz docs/anti-overload.md.

## Instalace a akceptace
Viz [instalace, návrat a finální protokol](docs/acceptance.md). Kandidát není stabilní vydání; neověřenou binárku neinstalujte mimo kontrolovaný test.

## Další kroky
Viz [roadmapa a podmínky akceptace](docs/roadmap.md). Úspěšné CI nenahrazuje fyzický test přijímače.

SDK: https://github.com/armel/uv-k1-k5v3-firmware-custom/tree/v7.0.0/App/apps
Dokumentace: https://github.com/armel/uv-k1-k5v3-firmware-custom/wiki/Writing-an-overlay-app
