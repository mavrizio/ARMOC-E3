# Parametri e scelte di progetto

I numeri per il firmware sono in [`config/braccio.json`](../config/braccio.json), che è l'unica fonte: se cambia il
modello, si aggiorna quel file. I valori `null` sono ancora da definire o misurare.

## Cinematica

Assi del modello: X a destra, Y verso il retro, Z in alto, origine sull'asse di rotazione. Il braccio punta verso −Y.
`s` è la spalla (0 = braccio verticale), `g` il gomito (0 = avambraccio orizzontale, positivo verso il basso).
Le aste di livellamento tengono la pinza verticale, e `g` non cambia quando si muove la spalla.

```
r = 12 + 150·sin(s) + 150·cos(g) + 31      distanza della pinza dall'asse di rotazione
z = 188 + 150·cos(s) − 150·sin(g) − 124,7  altezza delle punte
piano del tavolo: z = −11
```

Controllo: s = 20° e g = 15° danno r ≈ 239 mm e z ≈ 165 mm, come nel modello.

## Trasmissioni

| Asse | Riduzione | Impulsi/grado (1/16) | Velocità a 2000 impulsi/s |
|---|---|---|---|
| Rotazione | cinghia 20:120 = 6:1 | 53,33 | 37,5°/s |
| Spalla | 4:1 epicicloidale × 32:100 = 12,5:1 | 111,11 | 18°/s |
| Gomito | 4:1 epicicloidale × 32:100 = 12,5:1 | 111,11 | 18°/s |

### Cinghie di spalla e gomito

Sono spezzoni di GT2 aperta, larga 10 mm, coi due capi chiusi da un morsetto sulla puleggia da 100 denti.

- Sviluppo da chiudere: 130 passi, 260 mm. La cinghia ne copre 123 (246 mm), gli altri 7 sono la spianata sotto il morsetto.
- La lunghezza si regola a scatti di un dente (2 mm) al morsetto; la tensione fine la dà il rullo, che recupera circa 1,3 mm.
- La puleggia gira di 105° (spalla) o 90° (gomito) e la cinghia la abbraccia per circa 230°: il morsetto resta sempre nella parte abbracciata.
- A fine corsa, dal bordo del morsetto al punto in cui la cinghia lascia la puleggia restano almeno 31°. Ogni capo ha almeno 13 denti in presa, 5 dei quali premuti dal morsetto.
- Sulla puleggia motrice la presa non cambia: circa 13 denti su 32.
- La rotazione usa una cinghia chiusa, 280 × 6 mm.

## Limiti

| | Min | Max |
|---|---|---|
| Rotazione | −150° | 150° |
| Spalla | −15° | 90° |
| Gomito | −20° | 70° |

I limiti dei singoli assi **non bastano**. Il firmware deve rispettare anche:

- **s − g ≤ 60°**: oltre, l'asta motrice tocca il bullone della spalla.
- **g − s ≤ 50°**: oltre circa 54° l'avambraccio tocca il braccio, e più avanti la pinza urta la torretta.

Sono verificati a campione sul modello rigido, non in tutte le posizioni.

## Cosa cambia nel firmware

1. La v0.3.0 disabilita i driver a fine corsa: con il braccio montato **scenderebbe dopo ogni movimento**. I motori devono restare alimentati.
2. X, Y ed E0 condividono l'enable: rotazione e spalla si accendono e spengono insieme.
3. Servono lettura dei finecorsa, azzeramento, movimento coordinato e i limiti qui sopra.
4. Rampe dolci: in movimento la coppia copre a malapena un'accelerazione di 1 g.

## Stime e verifiche

Sono calcoli, non misure. Il carico previsto è 250 g.

| Verifica | Risultato |
|---|---|
| Coppia di tenuta alla spalla | circa 4 Nm (0,4 Nm per motore, rendimento 80%), ne servono circa 1 |
| Ribaltamento, braccio disteso con 250 g | baricentro a 110 mm, 85 mm dentro i piedi, limite statico circa 38° |
| Guancia, scossa da 3 g sui motori | margine 3,3 (obiettivo 2) |
| Braccio, spinta laterale | margine 3,5 |
| Avambraccio, urto sul tavolo | margine 2,2; stampato male cederebbe |
| Morsetto della cinghia, strappo a 126 N | margine 3,5 al calcolatore, circa 2 a mano (obiettivo 2) |
| Inclinazione dell'asse della puleggia, scossa da 3 g | 0,27° con la traversa, 1,3° senza |

Restano fuori viti, urti ripetuti, fatica, calore, vibrazioni e gioco del riduttore.

## Alimentazione

24 V → XT60 → fusibile T 5 A → contatto NC del fungo → scheda Creality e convertitore LM2596.
Dal convertitore, a **5,0 V**, partono due rami separati: servo (con 1000 µF) ed ESP32 (diodo Schottky, poi 470 µF).
Massa in comune in un punto solo.

## Misure

| Cosa | Valore | Origine |
|---|---|---|
| Scheda, interassi dei fori | 62,15 / 31,80 / 95,68 e 34,98 / 37,63 / 64,47 mm | disegno BTT SKR Mini E3 V2.0, verificato |
| Finecorsa, fori | 15 mm | misurato |
| Alberino encoder | 6 mm, punta a 21,7 mm dal circuito | misurato, manopola stampata e provata |
| ADXL345 | 20 × 16 mm, fori a 15 mm | misurato |
| LM2596 | 43,4 × 21,4 mm | misurato |
| LM2596, fori | 30,6 × 16,3 mm | da foto, provati sul pezzo stampato |
| Prefori viti autofilettanti | 2 mm | scelti sul pezzo stampato; vite prevista da 2,6 mm |
| Sedi dei cuscinetti 608 e 625 | 22,08 e 16,08 mm | provate in PETG |
| Sede quadra della puleggia motrice | 20,25 mm, profonda 4,9 mm | approfondita dopo la prova, da riprovare |
| ESP32-C3 SuperMini | 22,5 × 18 mm | confermato |
| Display, fori | 88 × 65 mm | da foto, ±0,5 mm |
| Display, circuito–faccia LCD | 9,3 mm | **ipotesi, da misurare** |
| ADXL345, fori dal bordo | 2,6 mm | da foto, da misurare |
| Servo S03N e foro XT60 | vedi montaggio | misure tipiche, da controllare |
