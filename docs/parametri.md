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
2. Sulla 4.2.7 l'enable (PC3) è comune a tutti i motori: si accendono e spengono insieme.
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
| Dito, coppia di stallo del servo a 6 V su un dito solo | margine 2,3 (era 1,4 con la lama da 4 mm) |
| Dito, urto laterale da 20 N in punta | margine 1,8, sotto l'obiettivo di 2 (era 1,3) |
| Morsetto della cinghia, strappo a 126 N | margine 3,5 al calcolatore, circa 2 a mano (obiettivo 2) |
| Inclinazione dell'asse della puleggia, scossa da 3 g | 0,27° con la traversa, 1,3° senza |

Restano fuori viti, urti ripetuti, fatica, calore, vibrazioni e gioco del riduttore.

## Alimentazione

Potenza: 24 V → XT60 → fusibile T 5 A → relè, 30–87 → scheda Creality e convertitore LM2596.
Comando: dopo il fusibile → contatto NC del fungo → bobina del relè, 86–85 → massa, con un 1N4007 in antiparallelo (banda verso l'86).
Nel fungo passa solo la corrente della bobina. Se lo premi, o se si stacca un filo della bobina, il relè dovrebbe aprirsi e togliere i 24 V.
La portata del relè è quella dichiarata dal venditore. Lo stacco non è ancora stato provato, e un contatto incollato resterebbe chiuso.
Dal convertitore, a **5,0 V**, partono due rami separati: servo (con 1000 µF) ed ESP32 (diodo Schottky, poi 470 µF).
Massa in comune in un punto solo.

## Schede e segnali

La scheda prevista è la **Creality V4.2.7**, collaudata al banco il 28 dicembre 2026 ([`collaudo.md`](collaudo.md)); restano la temperatura dei driver e PB11. Rispetto alla 4.2.2 ha STEP e DIR scambiati.

| Segnale | Pin della 4.2.7 | Dove |
|---|---|---|
| X, Y, Z: STEP / DIR | PB9 / PC2, PB7 / PB8, PB5 / PB6 | connettori motore |
| E0: STEP / DIR | PB3 / PB4 | libero |
| Enable, attivo basso | PC3 | comune |
| Finecorsa X-, Y-, Z- | PA5, PA6, PA7 | X- ha i pin nudi |
| Servo della pinza | PB0 | BL_T, pin IN |
| “Tutto ok” dall'ESP32-C3 | PA4 | J1, pin S |
| Telemetria dall'ESP32-C3 | PB11 | connettore del display, polo 4, **da verificare** |
| Debug | PA13, PA14 | P2, da saldare |

Il “tutto ok” è un filo diretto, senza transistor: l'ESP32 lo tiene basso con un'uscita open-drain. Se si spegne o il filo si stacca,
il pull-up della scheda lo porta alto e il firmware deve leggerlo come allarme: decelerare, fermarsi e **tenere i motori alimentati**.
Un livello fisso però non basta: un ESP32 senza alimentazione può tirare giù la linea e sembrare "ok". Nel firmware conviene un'onda quadra,
con allarme se mancano i fronti. Il collegamento non cambia.
Prima di collegarlo misura il pin S a riposo: deve stare a 3,3 V. Non collegare il + di J1.

Piedinatura proposta per l'ESP32-C3, da confermare nel firmware:

| GPIO | Uso |
|---|---|
| 4 / 5 | SPI, in comune: clock / MISO |
| 6 / 20 | MOSI (pin SDA) del sensore nella base / sul polso, su fili separati |
| 7 / 10 | CS del sensore nella base / sul polso |
| 0 / 1 | OLED I2C: SDA / SCL |
| 3 | “tutto ok”, open-drain |
| 21 | telemetria, solo trasmissione |
| 2, 8, 9 | da evitare, servono all'avvio |

I due ADXL345 hanno il MOSI separato perché, con CS alto, il chip ascolta in I2C e può scambiare per un comando il traffico diretto all'altro
(datasheet, "Preventing Bus Traffic Errors"). Il firmware deve tenere alto il MOSI del sensore non interrogato.
Il GPIO 20 è anche l'RX della UART0: console sulla USB, UART0 da non inizializzare su quel pin.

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
| Relè JD2912 | 27 × 28 × 25 mm, lame 12 mm; linguetta metallica non montata | disegno dell'annuncio |
| Relè, guida in rilievo della linguetta | larghezza 21 mm, sporgenza 3 mm | larghezza misurata, sporgenza **stimata dalle foto**; tra guida e base restano 4 mm |
| Zoccolo del relè | 28 × 28 × 28 mm | **ipotesi, da misurare**; spazio per i fili sopra: 15 mm |
| Fungo, sporgenza dietro il pannello | 40 mm | **ipotesi, da misurare** |
| Scheda 4.2.7, fori | come sopra | ritrovati sulla foto entro 1 mm |
| Scheda 4.2.7, connettori | vedi modello | stimati dalla foto, circa 1,5 mm |
| OLED, circuito e fori | 25 × 27 mm, 20 × 23 mm | misurati |
| OLED, parte visibile | 24 × 14 mm, da 8,3 mm sopra il bordo basso | misurata |
| OLED, diametro fori | 2,8 mm | misurato |
| OLED, spessore totale con il vetro | 3,1 mm (circuito 1,2 + vetro 1,9) | misurato |
| OLED, torrette del pannello | 2,5 mm | 0,6 mm d'aria davanti al vetro |
| Display, fori | 88 × 65 mm | misurati |
| Display, circuito–faccia LCD | 8,8 mm | misurato; torrette da 9,3 mm, 0,5 mm d'aria |
| ADXL345, fori dal bordo | 2,6 mm | da foto, da misurare |
| Servo S03N | vedi montaggio | corpo e disco misurati; fori delle alette **provati** nelle asole del corpo pinza |
| Pignone sul disco del servo | 4 fori a 7,4 mm dal centro | **provato sul pezzo**, 29 dicembre 2026: calza e i fori coincidono |
| Foro XT60E | 19,4 × 12,1 mm, viti M3 a 25 mm | Amass XT60E-F, femmina, fori svasati: **misurato** il 31 dicembre 2026: flangia 34,3 × 15,8 × 3,2, corpo 18,9 × 11,6, fori 3,3 mm |
| Portafusibile | foro 12,4 mm, cappuccio 16, dado 17 | acquistato: foro 12 mm e lunghezza 39 mm **dall'annuncio**; cappuccio da misurare, massimo 19 |
| Zoccolo del relè, ponticello ESP32, ADXL345 | vedi sopra e V1.1 | **da misurare** prima di montarli |
