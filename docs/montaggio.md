# Montaggio

Guida ricavata dal modello; la versione animata è nella scheda **Build it** del progetto 3D.
Non è ancora stata provata su un esemplare reale: dove qualcosa non torna, fidati del pezzo in mano.

> **Attenzione.** Il fungo toglie corrente ai motori e **il braccio scende**, solo rallentato dalle molle.
> Sostienilo e tieni le mani lontane da aste, cinghie e pulegge. Non collegare o staccare motori con la corrente accesa.
> Fai controllare progetto e cablaggio a una persona qualificata prima dell'uso.

![Interno della base](img/interno_base.png)

## Prima di stampare tutto

**Misura display, servo e connettori**  
Prima di stampare confronta col calibro:  
fori display 88 mm × 65 mm; dal circuito alla faccia dell'LCD, poco meno di 9,3 mm.  
Servo: fori delle alette 49,5 mm × 10 mm, corpo 39,5 mm × 20 mm.  
Foro XT60: 16,6 mm × 9 mm.  
Correggi le misure diverse nella scheda Editor.  
Finecorsa: punta della leva a 23,2 mm dai fori. Convertitore: fori 30,6 mm × 16,3 mm.  
ESP32-C3 SuperMini: circuito 22,5 mm × 18 mm, spesso 1,2 mm. ADXL345: fori dal bordo 2,6 mm.

**Prova la chiave del riduttore**  
Misura la chiave dell'uscita: 20 mm di lato, alta 4 mm. Misura il corpo con spacer e cap: 37 mm.  
Stampa una puleggia motrice: la chiave deve entrare a mano, senza gioco, e il bordo smussato non deve toccare il cap. Se balla, stringi la sede nella scheda Editor.

**Controlla il contatto del fungo**  
Deve essere NC e adatto ad almeno 5 A a 24 V in continua (DC). Il valore in alternata non basta.

**Stampa prima un pezzo di prova**  
Le sedi dei cuscinetti 608 e 625 sono già provate in PETG e vanno bene.  
Se cambi materiale o stampante, ristampa prima il provino.

**Scegli la stampante**  
Tutto entra nel piatto da 180 mm della A1 mini. Braccio e avambraccio ci stanno solo in diagonale.  
Base e fondo lasciano 2–5 mm per lato: meglio la Kobra X, che dà spazio al brim.

Il piatto [`01_provini.3mf`](../cad/stampa/A1_mini/01_provini.3mf) serve a queste prove: contiene le sedi di
convertitore, ADXL345 ed ESP32, le sedi dei cuscinetti 608 e 625 e una puleggia motrice di prova.

**Esito, 28 dicembre 2026 (PETG, A1 mini):**

| Provino | Esito | Cosa è cambiato nel modello |
|---|---|---|
| Cuscinetti 608 e 625 | giusti | niente |
| Interassi di LM2596, ADXL345 ed ESP32 | giusti | prefori da 2 mm per viti autofilettanti, al posto degli inserti |
| Puleggia motrice, sede quadra | da approfondire di 1 mm | sede da 4,9 mm e smusso per non toccare il cap |

La nuova puleggia si prova con [`01b_puleggia_prova.3mf`](../cad/stampa/A1_mini/01b_puleggia_prova.3mf).

La **manopola** è già stata stampata e provata: il foro calza bene sull'alberino da 6 mm.

## Dopo la stampa

- Togli i supporti dalla sede quadra delle due **pulegge motrici** e spiana il fondo: la puleggia deve poggiare sul disco da 30 mm e girare senza sfiorare il cap.
- Togli i supporti dalla finestra del servo nel **corpo pinza** e da sotto la **puleggia di rotazione**.
- Nessun supporto deve toccare i denti delle pulegge.

## Materiali

### Meccanica

| Q.tà | Pezzo |
|---|---|
| 2 | Cuscinetto 6808-2RS, 40 × 52 × 7 mm |
| 9 | Cuscinetto 608-2RS |
| 8 | Cuscinetto 625-2RS |
| 4 | Cuscinetto 6706, 30 × 37 × 4 mm (due per riduttore) |
| 4 | Cuscinetto flangiato F695-2RS (due per rullo tendicinghia), con rondelle |
| 2 | Spezzone di cinghia GT2 **aperta**, larga 10 mm, 246 mm (123 denti): basta un rotolo da 1 m |
| 1 | Cinghia GT2 chiusa, 280 mm, larga 6 mm |
| 1 | Puleggia GT2 20 denti, foro 5 mm (dalla Ender, se sfilabile) |
| 2 | Barra rettificata 8 mm, lunga 41 mm |
| – | Tubetto alluminio 12 × 8 mm: 42, 16, 6, 6, 1, 1 mm |
| – | Tubetto alluminio 8 × 5 mm: 10, 5, 1,5 mm |
| 1 + 1 | Vite M8 × 120 e M8 × 50, con 2 dadi M8 autobloccanti |
| 9 | Vite M3 × 6 a testa bombata |
| 6 | Vite M3 × 8 a testa bombata |
| 6 / 2 | Vite autofilettante per plastica 2,6 × 6 / 2,6 × 8, testa bombata (convertitore, ADXL345, ponticello ESP32) |
| 14 | Vite M3 × 10 a testa bombata |
| 19 | Vite M3 × 16 a testa bombata |
| 8 / 18 / 4 | Vite M3 svasata × 8 / × 14 / × 16 |
| 4 | Vite M3 × 12 a testa cilindrica (corona del riduttore al motore) |
| 6 | Vite M2.5 × 12, con 4 dadi (finecorsa) |
| 2 / 1 / 3 / 3 / 1 | Vite M5 a testa bombata × 12 / × 14 / × 20 / × 25 / × 40 |
| 1 / 2 | Vite M5 svasata × 14 / × 30 |
| 8 | Dado M5 autobloccante |
| 1 | Distanziale esagonale M5 femmina-femmina, 15 mm |
| 60 + 4 | Inserto a caldo M3 × 5 e M3 × 4, foro 4 mm |
| 6 | Inserto M3 × 6, diametro 5 mm (riduttori e chiave) |
| 1 + 2 | Inserto a caldo M5 × 9,5 e M5 × 7, foro 6,4 mm |
| 2 + 2 | Vite ad occhiello M4 × 10 e inserto M4 |
| 4 | Dado M3 (ventola) |
| 1 | Piatto in acciaio 90 × 44 × 15 mm (zavorra) |
| 4 | Piedino in gomma adesivo 12 × 4 mm |

### Elettronica

| Q.tà | Pezzo |
|---|---|
| 3 | NEMA17 42 × 42 × 40 mm (già disponibili) |
| 1 | Creality V1.1.5 con display ENH12864Z-1 (già disponibili) |
| 3 | Finecorsa Creality (già disponibili) |
| 1 | Servo GWS S03N (già disponibile) |
| 2 | ADXL345, 20 × 16 mm (uno già disponibile) |
| 1 | ESP32-C3 SuperMini |
| 1 | Modulo LM2596, 43,4 × 21,4 mm, regolato a 5,0 V (già disponibile) |
| 1 | Fungo da 16 mm a ritenuta, contatto NC da almeno 5 A a 24 V **DC**, con disco giallo |
| 1 | Portafusibile da pannello 5 × 20 mm con fusibile T 5 A |
| 1 | XT60 da pannello (XT60E-M) |
| 1 | Ventola 24 V 40 × 40 × 10 mm |
| 1 | Condensatore 1000 µF 10 V, all'uscita del convertitore |
| 1 | Condensatore 470 µF 10 V, dopo il diodo, vicino all'ESP32 |
| 1 | Diodo Schottky 1N5819 |

### Altro

- 4 × Viti M4 × 12 a testa bombata – Per le alette del servo
- 4 × Dadi M4 autobloccanti
- 2 × Dadi M2.5 – Per le due viti del connettore XT60
- 2 × Rondelle di spessore 8 × 12 × 1 mm – Se non vuoi tagliare dal tubetto i due distanziali da 1 mm
- 3 × Cavo motore a 4 fili, circa 1 m – Uno per motore. Vanno bene quelli della Ender, se arrivano.
- 1 × Prolunga per servo a 3 fili, circa 1 m
- Cavo rosso e nero 1 mm² (18 AWG) – 1,5 m per colore
- 10 × Capicorda a puntale 1 mm²
- Guaina termorestringente e fascette da 2,5 mm
- Gomma adesiva da 1–2 mm – Due strisce per le punte delle dita
- 1 × Molla di trazione spalla, 0,5 N/mm – Lunga 30 mm a riposo tra i ganci, allungabile almeno fino a 70 mm, diametro 8 mm circa
- 1 × Molla di trazione gomito, 0,6 N/mm – Lunga 45 mm a riposo tra i ganci, allungabile almeno fino a 90 mm, diametro 8 mm circa
- 1 × Cavo multipolare a 6 fili sottili, flessibile, circa 1 m – Per il sensore del polso, meglio se schermato
- 10 × Cavetti Dupont femmina, 20 cm – Per il sensore della base
- Biadesivo strutturale, per la zavorra

Attrezzi: Chiavi a brugola 2, 2,5 e 3 mm, meglio con testa a sfera; Due chiavi da 13 mm e una da 8 mm; Saldatore con punta per inserti; Calibro; Tester (multimetro); Seghetto per metallo e lima; Morsa; Spelafili e pinza crimpatrice.

## Preparazione

- **Taglia i due alberi.** Barra da 8 mm, lunghi 41 mm. Togli la bava con la lima: devono entrare a mano nella puleggia e nel cuscinetto 608.
- **Taglia i distanziali.** Dal tubetto 12 × 8: 42, 16, 6, 6 mm e due da 1 mm. Dal tubetto 8 × 5: 10, 5 e 1,5 mm.  
Le facce devono essere parallele: spianale sulla lima e controlla col calibro.

### Riduttori

Si montano seguendo la pagina dell'autore: *Stackable Nema 17 Gearbox* di **Advanced Hobby Lab**, su Printables,
licenza CC BY-NC-SA 4.0. I suoi file non sono in questo repository.
Prima di montarli prova ogni riduttore al banco con il firmware attuale: 4 giri del motore devono dare un giro in uscita.

## Passi

### 1. Inserti nella base

Saldatore a circa 240 °C per il PETG. Spingi dritto e fermati a filo.  
Otto nelle colonne, quattro nelle staffe del motore, sei nella faccia inclinata, due sopra per il fermo.

### 2. Inserti nella torretta

Otto nei fianchi del piatto, quattro in fondo al tubo, due sopra per la staffa, tre sotto il montante.  
Sopra il piatto, vicino al foro, anche i due inserti M4 per gli occhielli.  
Tre per lato nella traversa posteriore.

### 3. Inserti in braccio, pinza e pannelli

Tre M5: manovella, coda dell'avambraccio, codino del braccio.  
Quattro M3 nel braccio, due sulla spianata di ogni puleggia da 100 denti, quattro nella pinza, quattro dietro il pannello, cinque nel fondo, per la scheda.  
Convertitore, sensori e ponticello non hanno inserti: usano viti autofilettanti da 2,6 mm nei prefori da 2.

### 4. Cuscinetti di base e torretta

Spingi sull'anello esterno, con una bussola o un tubo della stessa misura.  
I due grandi 6808 vanno nella base, uno da sopra e uno da sotto.

### 5. Cuscinetti di puleggia, braccio e triangolo

Tra i due 608 della puleggia con manovella, e tra i due del gomito, metti prima il distanziale da 6 mm.  
Nel triangolo il cuscinetto sporge di 0,8 mm: è giusto così.

### 6. Cuscinetti di aste e avambraccio

Otto 625: due per asta e due nella punta dell'avambraccio, con in mezzo il distanziale da 10 mm.

### 7. Montante e finecorsa sul piatto

Tre viti M3 × 16 da sotto: dopo, la base le copre.  
Finecorsa della spalla sulla linguetta e quello del gomito sulla staffa: viti M2.5 × 12 e dadi, a metà asola.  
Avvita i due occhielli M4.

### 8. Fermo e finecorsa sulla base

Finecorsa sotto il piano, componenti in giù e leva verso il centro. Due viti M2.5 × 12: si fanno il filetto, senza forzare.  
Fermo con due viti svasate M3 × 8. Inserisci già il cavo del finecorsa.

### 9. Infila il piatto nella base

Il tubo scende nei due cuscinetti. Il dente sotto il piatto va lontano dal fermo, che è sul retro.  
Da sotto, puleggia da 120 denti con quattro viti svasate M3 × 16, a croce.  
Deve girare libero e senza gioco.

### 10. Motore di rotazione sulla sua piastra

Al banco: motore sotto la piastra, quattro viti M3 × 8 da sopra, ben strette.  
Puleggia da 20 denti sull'albero, grano sul lato piatto.

### 11. Piastra del motore e cinghia

Alza la piastra col motore da sotto e passa la cinghia sulla puleggia.  
Quattro viti M3 × 10 ai lati del motore, ancora lente. Spingi la piastra lontano dal centro per tendere, poi stringi.  
La cinghia deve flettere di circa 2 mm.

### 12. Connettori e ventola sul retro

Salda prima 25 cm di cavo su XT60 e portafusibile: rosso sul +, nero sul –.  
Ventola dall'interno, con l'aria che soffia fuori. Viti M3 × 16 da fuori, dadi dentro.

### 13. Riduttori e motori fuori dalle guance

Prima monta motore, ingranaggi, corona e cap come spiega l'autore, senza le due viti del cap.  
Poggia il cap sulla guancia: due viti M3 × 16 dall'interno attraversano guancia e cap e prendono gli inserti della corona.  
Inserto M3 nel foro da 4,6 della chiave. Cavi verso il basso, dentro dalla finestra.

### 14. Puleggia della spalla sul braccio

Prima il distanziale da 42 mm nel mozzo del braccio.  
Poi quattro viti M3 × 10 nei fori incassati: i fori non sono simmetrici, quindi entra in un solo verso.  
Nel codino in basso la vite M5 × 14, con sotto la testa l'occhiello della molla della spalla.

### 15. Asta motrice sulla manovella

Vite M5 × 20 nell'inserto, col distanziale da 5 mm: sotto la testa infila l'occhiello della molla del gomito.  
Vite ferma, ma l'asta deve girare libera. Fallo ora, perché il braccio coprirà la vite.

### 16. Impila la spalla sulla guancia destra

Guancia sdraiata su due spessori alti 80 mm, motore in basso. Vite M8 × 120 da sotto.  
In ordine: distanziale 1 mm, puleggia con manovella, distanziale 16, braccio, distanziale 1.  
La cinghia si mette dopo. Il perno della guancia entra nella cava curva.

### 17. Puleggia motrice destra

Infila la sede quadra della puleggia da 32 denti sulla chiave, finché poggia sul disco da 30 mm.  
Vite M3 × 10 dal foro da 8. Girala a mano: non deve sfiorare il cap. Poi l'albero da 8 × 41 mm.  
Infine il rullo tendicinghia, ancora lento e tutto lontano dalla puleggia motrice.

### 18. Cinghia del gomito col suo morsetto

Taglia dalla cinghia aperta uno spezzone di 123 denti (246 mm), con le forbici nel vano tra due denti. Le fibbie di rame non servono, e la fessura al centro della cinghia è solo nel disegno.  
Passalo attorno alla puleggia motrice e ingrana i due capi dal primo vano intero ai due lati della spianata.  
Morsetto sopra i due capi, due viti svasate M3 × 14. Stringile un po' per volta, finché preme bene la cinghia.

### 19. Avvita la guancia destra al piatto

Sorreggi il braccio. L'albero entra nel cuscinetto del montante.  
Il motore sporge di lato: reggilo.  
Porta il suo cavo dentro dalla finestra e fallo scendere nel foro centrale del piatto.  
Quattro viti svasate M3 × 14.

### 20. Prepara la guancia sinistra

Colonnina M5 all'interno, vite svasata M5 × 14 da fuori, e rullo tendicinghia.  
Subito dopo un'asta di livellamento, con M5 × 12: più tardi la vite resta coperta.  
Puleggia da 32 denti, vite M3 × 10 e albero come a destra.  
Taglia il secondo spezzone, uguale al primo, passalo attorno alla puleggia motrice e fermalo col nastro.

### 21. Chiudi la torretta

Accosta la guancia alla vite M8, coi due capi della cinghia liberi verso il davanti.  
Quattro viti svasate M3 × 14, poi il dado M8.  
Stringilo finché il gioco sparisce: il braccio deve ancora muoversi con un dito.  
Infine aggancia le due molle ai loro occhielli, con le pinze: sono in tensione, usa gli occhiali.

### 22. Traversa posteriore

Infilala da dietro tra le due guance: sei viti svasate M3 × 14, tre per lato.  
Tiene dritte le guance sotto il peso dei motori: non far girare il braccio senza.

### 23. Cinghia della spalla col suo morsetto

Togli il nastro e ingrana i due capi sulla puleggia della spalla, dal primo vano intero ai due lati della spianata.  
Morsetto e due viti svasate M3 × 14, dal davanti.  
Porta il braccio a fine corsa nei due versi: il morsetto non deve toccare niente.

### 24. Tendi le due cinghie

Il morsetto dà la lunghezza, il rullo la tensione.  
Premi il rullo sul dorso della cinghia e stringi la sua vite: deve flettere di circa 2 mm.  
Se il rullo arriva in fondo e la cinghia è ancora lenta, allontana un capo di un dente dalla spianata.  
Muovi il braccio a mano: nessun dente deve saltare e la puleggia motrice non deve ballare sulla chiave.  
Sotto le cinghie e tra le pulegge le dita si pizzicano: toglile prima di dare corrente.

### 25. Avambraccio sul gomito

La forcella abbraccia la cima del braccio.  
Metti il triangolo a sinistra, infila la vite M8 × 50 da destra e il dado a sinistra.  
Stringi solo fino a togliere il gioco.

### 26. Asta motrice sulla coda

Rondella da 1,5 mm tra coda e cuscinetto, poi vite M5 × 12 da destra nell'inserto.  
Muovendo la puleggia destra, l'avambraccio deve seguire.

### 27. Polso in punta all'avambraccio

Vite M5 × 40 da destra, dado a sinistra.  
Il perno sporgente sta a sinistra, dallo stesso lato del triangolo.

### 28. Chiudi le aste di livellamento

L'asta già montata sale al triangolo, l'altra va dal triangolo al polso.  
Sul triangolo due M5 × 20 con dado; sul polso M5 × 25 con dado.  
Muovi il braccio: la base del polso deve restare in piano.

### 29. Dita e servo nella pinza

Viti svasate M5 × 30 da dietro, dita davanti, denti ingranati e dita simmetriche. Dadi fermi, ma le dita girano libere.  
Servo GWS S03N da dietro, con quattro M4 × 12 e dadi.  
Portalo a metà corsa col firmware o un tester per servo.  
Avvita il pignone al disco del servo, a dita semiaperte, poi al suo albero.

### 30. Pinza sotto il polso

Quattro viti M3 × 10 da sopra. Incolla la gomma sulle punte.  
Porta la prolunga del servo lungo braccio e avambraccio con le fascette, larga ai giunti, poi giù nel foro centrale.

### 31. Sensore di vibrazione sul polso

Pin verso l'alto e verso l'esterno, componenti sotto. Due autofilettanti 2,6 × 6, strette senza spanare: deve muoversi col polso.  
Il suo cavo segue quello del servo, con le stesse anse larghe ai giunti.

### 32. Scheda, convertitore e zavorra sul fondo

USB e microSD verso la finestra sul fianco sinistro. Cinque viti M3 × 6, senza forzare.  
Convertitore con due autofilettanti 2,6 × 6. Zavorra nella sua cornice, col biadesivo strutturale: non ometterla.

### 33. Sensore ed ESP32 sul fondo

Prima salda i fili all'ESP32 da sopra: sotto deve restare piatto.  
Sensore coi pin in alto, due autofilettanti 2,6 × 6, senza biadesivo né gomma: falserebbero la misura.  
ESP32 nella culla, USB-C verso il fianco destro. Il ponticello preme sulla presa USB: due autofilettanti 2,6 × 8.  
Ferma i fili con una fascetta nelle due asole.

### 34. Display e manopola nel pannello

Viti M3 × 6 da dietro, appena strette.  
Premi la manopola reggendo il circuito da dietro: deve girare e fare clic.

### 35. Fungo di emergenza nel pannello

Stacca contatto e dado. Disco giallo e fungo da davanti, dado da dietro, poi riaggancia il contatto.

### 36. Cabla i 24 V: fusibile, poi fungo

Alimentatore staccato dalla presa.  
Rosso: XT60 → fusibile → contatto NC del fungo → + della scheda. Nero: XT60 → – della scheda.  
Prendi l'ingresso del convertitore dopo il fungo, così si spegne anche il servo.  
Usa i puntali e lascia 25 cm liberi verso il pannello.

### 37. Regola il convertitore del servo

Regolalo a 5 V col tester prima di collegare il servo, poi mettici il condensatore in uscita, con la polarità giusta.  
Il cavo del servo sale dal foro centrale con quelli dei motori.  
Servo: rosso e nero al convertitore, segnale a un pin libero della scheda. Massa in comune con la scheda.

### 38. Collega motori, finecorsa e ventola

Rotazione → X, spalla (motore sinistro) → Y, gomito (motore destro) → Z. I tre finecorsa allo stesso modo.  
Segui le scritte sulla scheda: le posizioni nel disegno sono indicative.  
Nel foro centrale lascia un'ansa morbida: la torretta gira di 150° per lato.  
Passa i cavi lontano da cinghia e puleggia.

### 39. Collega il display

Cavo piatto originale, sullo stesso attacco che aveva nella stampante. La tacca dà il verso.

### 40. Collega i sensori all'ESP32

Usa la SPI per entrambi: SCL, SDA e SDO in comune, un filo CS per ciascuno. Alimentali a 3,3 V.  
Evita i pin 2, 8 e 9, che servono all'avvio.  
ESP32 dai 5 V del convertitore, col diodo in serie: la banda verso l'ESP32. Così la USB non alimenta il resto.  
Massa in comune con la scheda. Prima di chiudere prova che la spina USB-C entri a fondo.

### 41. Controlla col tester, senza corrente

Fusibile montato, fungo rilasciato: il + dell'XT60 suona col + della scheda. Fungo premuto: non suona.  
Tra + e – nessun corto stabile. Ricontrolla la polarità.

### 42. Fondo e zampe

Ogni coppia di viti M3 × 16 prende insieme zampa, fondo e base.  
Servono contro il ribaltamento: non ometterle. Per lavori veloci avvita le zampe al tavolo, dai loro fori da 5 mm.

### 43. Chiudi il pannello frontale

Gira prima il braccio di lato.  
Raccogli i cavi lontano dalla puleggia, poi sei viti svasate M3 × 8.  
Gira la torretta a mano da un fermo all'altro: nessun cavo deve tirare.

### 44. Prima prova, a bassa corrente

Motori a corrente ridotta e velocità minima. Prova prima il fungo.  
Il fungo toglie corrente: le molle dovrebbero rallentare la caduta, ma il braccio scende. Sostienilo e tieni le mani lontane da aste e pulegge.  
Riduzioni: rotazione 6:1, spalla e gomito 12,5:1. A 1/16 di passo sono 53,3 e 111,1 passi per grado.  
Regola i finecorsa nelle asole: devono scattare poco prima della battuta. Premili a mano e controlla che il firmware lo veda, poi azzera: spalla indietro, gomito in alto, rotazione verso il fermo.  
Non collegare o staccare motori con la corrente accesa.
