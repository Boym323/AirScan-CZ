# Roadmapa AirScan CZ

Stav vývojového kandidáta 1.0.0-rc.1: RX-only overlay pro Quansheng UV-K1, F4HWN Fusion 7.0.0, ABI 1/API 4. Softwarový rozsah kandidáta: scan listy, priorita, diagnostika a volitelný USB export. HW akceptace, licence a stabilní vydání zůstávají otevřené. Viz acceptance.md.

## 0.2 – stabilizace a ruční RF profily
- Hostitelské regresní testy a ARM build na přesně připnutém SDK, limit 4096 B.
- Fyzická akceptace: záloha konfigurace, ověřený firmware a možnost odstranění overlay; TX zakázán, bez vysílání. AM VFO v leteckém pásmu, dual watch vypnutý.
- Ověřit start/EXIT, prázdnou paměť, výběr a deduplikaci kanálů, HOLD/SCAN včetně timeoutu, obnovení původního VFO, AGC a audio cesty. Ověřit, že uložené paměti zůstaly beze změny.
- Srovnat profily 0–3 a externí FM band-stop filtr ve stejném místě: RSSI, falešná zastavení, slabý signál, srozumitelnost. Relativní zisk není kalibrovaný útlum. Používat pouze příjem, měření zapisovat jako agregované údaje bez obsahu komunikace.
- Gate: PASS CI + úspěšný bench test; bez něj nepovažovat za stabilní.

## 0.3 – efektivita skenování
Měřit dobu přeladění a celý cyklus, ověřit krátké signály; teprve poté upravovat dwell, potvrzení a prahy. Ověřit podporu scan listů v SDK (API 4 vrací údaje o paměti a příslušnosti k seznamu; přesnou sémantiku před implementací zkontrolovat). Zůstat v limitu overlay.

## 0.4 – ovládání a RF automatika
Přehled stavu, prioritní kanály, nastavitelné parametry. Automatické přepínání zisku pouze pokud fyzické A/B testy potvrdí přínos bez nepřiměřené ztráty citlivosti. Výchozí režim původní AGC.

## 0.5 – volitelný export
Ověřit dostupnost USB serial API a rozpočet RAM. Export pouze metadat vlastního měření, bez záznamu obsahu neveřejné komunikace; Raspberry Pi dashboard oddělený od overlay.

## 1.0 – stabilní vydání
Zdokumentovaný kompatibilní hardware, reprodukovatelný build, testovací protokol, instalace/rollback, kontrolní součet artefaktu, licence a bezpečnostní kontrola RX-only. Žádné TX API, žádný zápis pamětí. Vydání až po splnění všech povinných akceptačních podmínek.
