# Anti-Overload — návrh, nikoli hotová funkce

Silný vysílač FM na 102 MHz může přebudit RF vstup nebo způsobit intermodulaci. Zvýšení squelche ani blokování kanálů neobnoví ztracenou citlivost.

## Fáze 1: reprodukce
- Základní RX-only test s nezměněným ziskem, stejnou anténou a stejným místem.
- Zaznamenat RSSI na tichých a známých aktivních leteckých kanálech a počet falešných detekcí.
- Opakovat s FM band-stop filtrem; případně s pasivním útlumem. Žádné vysílání přes přijímací filtr.
- Ověřit, zda je skutečně příčinou FM rozhlas, nikoli interní rušení nebo jiný vysílač.

## Fáze 2: experimentální regulace zisku
- Nejprve ověřit přesné rozhraní SDK a BK4829 gain table, způsob obnovení registrů a interakci s AM AGC.
- Výchozí režim OFF, možnost ručního A/B přepnutí.
- Adaptace pouze mezi ověřenými profily zisku; hystereze, pomalý návrat, žádné rychlé oscilace.
- Obnovení původního profilu při ukončení aplikace.
- Nepoužívat neověřené hodnoty registrů, nezasahovat do TX.
- Hodnotit citlivost na slabé signály i počet falešných detekcí; RSSI při různém zisku nemusí být přímo porovnatelné.

## Akceptace
- Nulové změny uložené konfigurace a bezpečný návrat do běžného RX režimu.
- Méně falešných zastavení bez nepřiměřené ztráty slabého signálu.
- Pokud je přebuzení před místem regulace zisku, doporučit externí FM filtr místo softwarového řešení.
