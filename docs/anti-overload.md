# Anti-Overload — experimentální ruční režim + plán automatiky

Silný vysílač FM na 102 MHz může přebudit RF vstup nebo způsobit intermodulaci. Zvýšení squelche ani blokování kanálů neobnoví ztracenou citlivost.

## Fáze 1: reprodukce
- Základní RX-only test s nezměněným ziskem, stejnou anténou a stejným místem.
- Zaznamenat RSSI na tichých a známých aktivních leteckých kanálech a počet falešných detekcí.
- Opakovat s FM band-stop filtrem; případně s pasivním útlumem. Žádné vysílání přes přijímací filtr.
- Ověřit, zda je skutečně příčinou FM rozhlas, nikoli interní rušení nebo jiný vysílač.

## Fáze 2: experimentální regulace zisku

Implementována ruční volba klávesou 4: 0 = původní AGC, 1–3 = pevné profily 0x03D9, 0x0379, 0x0139 v dolních 10 bitech REG13. Jde o část upstream FoxHunt ATT_REG13, nikoli kalibrovaný útlum v dB. REG7E vybírá pevný index 3. Při návratu na 0 nebo EXIT se obnoví původní REG13 a konfigurační bity REG7E. RSSI není kompenzováno podle zisku (viz BK4819_GetRSSI_dBm); proto upravte práh ručně a neporovnávejte přímo hodnoty dBm mezi profily. Automatika není implementována.

Zdroje: [FoxHunt gain ladder](https://github.com/armel/uv-k1-k5v3-firmware-custom/blob/v7.0.0/App/apps/foxhunt/gen_assets.py), [driver](https://github.com/armel/uv-k1-k5v3-firmware-custom/blob/v7.0.0/App/driver/bk4819.c), [AM path](https://github.com/armel/uv-k1-k5v3-firmware-custom/blob/v7.0.0/App/radio.c).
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
