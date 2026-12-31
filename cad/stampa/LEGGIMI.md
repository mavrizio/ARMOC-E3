# File di stampa

Tutto in **PETG arancione** (previsto: Bambu PETG), ugello da 0,4 mm. I pezzi sono già orientati e disposti.

## A1 mini, 180 × 180 mm

Stampali in quest'ordine: il primo piatto serve a provare gli accoppiamenti.

| Piatto | Pezzi | Supporti | Filamento stimato |
|---|---|---|---|
| [`01_provini`](A1_mini/01_provini.3mf) | provino sedi elettronica, provino cuscinetti, puleggia motrice di prova, manopola, ponticello ESP32 | solo dal piatto, per la puleggia | 48 g |
| [`01b_puleggia_prova`](A1_mini/01b_puleggia_prova.3mf) | puleggia motrice corretta, da provare sul riduttore | **solo dal piatto** | 17 g |
| [`02_pinza_e_polso`](A1_mini/02_pinza_e_polso.3mf) | dito destro, dito sinistro, corpo pinza, polso, pignone servo 10d | **ovunque**, solo Corpo pinza | 88 g |
| [`03_rotazione`](A1_mini/03_rotazione.3mf) | puleggia rotazione 120d, piastra motore rotazione, staffa finecorsa gomito, fermo rotazione, puleggia motrice 1 di 2, puleggia motrice 2 di 2 | **solo dal piatto**, due pulegge motrici | 83 g |
| [`04_torretta`](A1_mini/04_torretta.3mf) | piatto girevole, montante | no | 148 g |
| [`05_pulegge_spalla_gomito`](A1_mini/05_pulegge_spalla_gomito.3mf) | puleggia spalla 100d, puleggia gomito 100d manovella, morsetto cinghia 1 di 2, morsetto cinghia 2 di 2 | no | 80 g |
| [`06_guancia_destra`](A1_mini/06_guancia_destra.3mf) | guancia destra | no | 63 g |
| [`07_guancia_sinistra`](A1_mini/07_guancia_sinistra.3mf) | guancia sinistra | no | 63 g |
| [`08_traversa_e_triangolo`](A1_mini/08_traversa_e_triangolo.3mf) | traversa posteriore, triangolo | no | 47 g |
| [`09_zampe_dietro`](A1_mini/09_zampe_dietro.3mf) | zampa dietro destra, zampa dietro sinistra | no | 52 g |
| [`10_zampe_davanti`](A1_mini/10_zampe_davanti.3mf) | zampa davanti destra, zampa davanti sinistra | no | 42 g |
| [`09_zampe`](A1_mini/09_zampe.3mf) | le quattro zampe insieme, **al posto** dei piatti 09 e 10 | no | 94 g |
| [`11_aste`](A1_mini/11_aste.3mf) | asta di livellamento 1 di 2, asta di livellamento 2 di 2, asta motrice | no | 35 g |
| [`12_pannello_frontale`](A1_mini/12_pannello_frontale.3mf) | pannello frontale | no | 37 g |
| [`13_avambraccio`](A1_mini/13_avambraccio.3mf) | avambraccio | no | 97 g |
| [`14_braccio`](A1_mini/14_braccio.3mf) | braccio | no | 195 g |
| [`15_fondo`](A1_mini/15_fondo.3mf) | fondo | no | 87 g |
| [`16_base`](A1_mini/16_base.3mf) | base | no | 309 g |
| [`17_mensola_rele`](A1_mini/17_mensola_rele.3mf) | mensola rele | no | 6 g |
| [`18_ponticello_esp32`](A1_mini/18_ponticello_esp32.3mf) | ponticello ESP32 V1.1 | no | 1 g |
| [`19_colonnina_provvisoria`](A1_mini/19_colonnina_provvisoria.3mf) | 2 colonnine M5 provvisorie (una di scorta) | no | 2 g |
| [`20_rinforzi_base`](A1_mini/20_rinforzi_base.3mf) | 2 rinforzi da incollare negli angoli dietro, solo per la base stampata prima del 31 dicembre 2026 | no | 11 g |
| [`21_dima_e_piastrina_xt60`](A1_mini/21_dima_e_piastrina_xt60.3mf) | dima di taglio e piastrina interna per l'XT60, solo per la base stampata prima del 31 dicembre 2026 | no | 3 g |

Totale circa 1494 g, senza supporti e scarti.

- **La puleggia motrice del piatto 01 è solo di prova**: ha ancora un bordo sospeso sui denti. Usala per controllare la sede quadra; quelle da montare sono nel piatto 03.
- **Piatto 01b**: la stessa puleggia con la sede più profonda di 1 mm. Se va bene è una delle due da montare: nel piatto 03 elimina allora la seconda.
- **La manopola** c'è solo nel piatto 01.
- **Ponticello ESP32 V1.1** (piatti 01 e 18, 29 dicembre 2026): gira davanti alle due file di pin e preme solo sulla USB. Si monta sul fondo già stampato, con le stesse viti. La barra dritta di prima copriva i primi pin: non usarla.
- **Piatto 19**: sostituisce per ora il distanziale esagonale M5 × 15 del passo 20. In verticale, strato 0,16 mm, pieno. Due inserti M5 × 5,8, uno per lato; è alta 14 mm perché tra colonnina e cuscinetto 625 va una rondella M5 da 1 mm, che tocca solo l'anello interno. Non più larga di così: la cinghia della spalla passa a circa 1 mm. Quando arriva il distanziale in acciaio, sostituiscila.
- **Piatti 02 e 04**: i fori per gli inserti M3 sono più profondi, per gli inserti da 5,7 mm: 6 mm nel corpo pinza, 7 mm per la staffa sul piatto girevole.
- **Piatto 02**: corpo pinza e pignone sono adattati al GWS S03N STD misurato, col suo disco da 20 mm: finestra da 40,8 mm, asole, tacche per le nervature, servo arretrato di 6 mm, pignone con flangia. Le versioni precedenti di questi due pezzi vanno rifatte; il polso non cambia. Le dita hanno la lama da 5 mm invece di 4 (29 dicembre 2026): se le hai già da 4 mm, vanno bene per le prove di presa ma temono gli urti.
- **Piatto 04**: l'occhiello della molla del gomito è 8 mm più indietro, così la molla non striscia. Con la versione precedente limita il gomito a 60°.
- **Piatto 05**: le due pulegge hanno ora la sede del morsetto, per usare la cinghia aperta. Se ne hai già stampata una versione precedente, va rifatta.
- **Piatto 12**: il pannello ha la finestra dell'OLED sotto il fungo. Se ne hai già stampata una versione precedente, va rifatto.
- **Piatto 15 (o K1)**: il fondo ha le torrette del relè e la zavorra 10 mm più indietro. Le versioni precedenti vanno rifatte.
- **Puleggia di rotazione** (piatto 03): il dente del finecorsa ora è a filo sotto e il pezzo poggia piatto, senza supporti. Le versioni precedenti vanno rifatte e non vanno d'accordo con la base nuova.
- **Piatto 16 (o K2)**: la ventola è 3,4 mm più in alto, sopra la zavorra, e il finecorsa di rotazione 1,3 mm. Le versioni precedenti vanno rifatte. Dal 30 dicembre 2026 la griglia ha sei file di feritoie più corte, che non toccano più i fori delle viti, con una barretta centrale.
- **Piatto 17**: mensola del relè, rifatta il 29 dicembre 2026. Il lato destro ha un'apertura da 22,4 mm per la guida in rilievo della linguetta (21 mm), con due angoli corti che fermano il relè. Nella prima versione la guida poggiava sugli angoli. I fori sono gli stessi: il fondo non cambia. Il piatto K1 la contiene già aggiornata, `A1_mini_completo` no.
- **Staffa del finecorsa** (piatto 03): ha ora un po' di gioco per le teste delle viti. È alta 31 mm su una base stretta, aggiungi un brim.
- **31 dicembre 2026**: base con angoli posteriori pieni, foro dell'XT60 sul connettore vero e prefori da 2,5 mm; montante (04, 04b) e staffa del finecorsa (03) con asole per viti M3. Le stampe precedenti si adattano: vedi [`modifiche_v1.1.md`](../../docs/modifiche_v1.1.md).
- **`A1_mini_completo` e `Kobra_X_Completo` sono superati**: contengono pezzi vecchi. Stampa solo dai singoli piatti.

## Kobra X, 260 × 260 mm

Alternative agli stessi pezzi, **non da stampare in più**. Non servono supporti.

- [`K1_fondo`](Kobra_X/K1_fondo.3mf) al posto di `15_fondo` e `17_mensola_rele`
- [`K2_base`](Kobra_X/K2_base.3mf) al posto di `16_base`. Dal 30 dicembre 2026 ha tre costole sottili nella finestra micro-USB e microSD: accorciano il ponte da 43 a circa 11 mm, senza supporti. **Toglile dopo la stampa** con un tronchesino. La barretta al centro della griglia della ventola invece resta. `16_base` le ha uguali, l'STL no
- [`K3_braccio`](Kobra_X/K3_braccio.3mf) al posto di `14_braccio`
- [`K4_piatto_girevole`](Kobra_X/K4_piatto_girevole.3mf) e [`04b_montante`](A1_mini/04b_montante.3mf) (A1 mini) al posto di `04_torretta`: stessi due pezzi, separati, con riempimento gyroid. Il tubo del piatto è 39,95 mm: provalo in un 6808 prima di mettere gli inserti

Sulla A1 mini fondo, base e braccio restano a 1–5 mm dal bordo, senza spazio per il brim: meglio la Kobra X.

## Impostazioni

Sono geometrie 3MF, non progetti già sezionati: stampante, piatto e filamento si scelgono nello slicer.
Il file contiene pareti, riempimento e altezza dello strato di ogni pezzo.  
Negli altri file l'altezza dello strato sta in un intervallo di altezza: con i supporti ad albero lo slicer può bloccarsi per lo strato variabile. In quel caso elimina l'intervallo dall'oggetto e metti 0,2 mm nel profilo. `K2_base` e `16_base` non hanno intervalli.

- **Bambu Studio** li mostra come intervallo di altezza: Processo › Oggetti, sotto il pezzo. Se non compaiono, impostali a mano dalla tabella.
- **I supporti vanno sempre controllati**: lo slicer può ignorare quelli scritti nel file. Nell'anteprima non devono mai toccare i denti delle pulegge: per loro scegli *normal(auto)* e *On build plate only*, non i supporti ad albero.
- Asciuga il PETG e usa il piatto PEI ruvido.

| Pezzo | Pareti | Riempimento | Strato | Supporti |
|---|---|---|---|---|
| base | 4 | 25% | 0,2 mm | – |
| pannello frontale | 4 | 25% | 0,2 mm | – |
| fondo | 3 | 25% | 0,2 mm | – |
| manopola | 4 | 30% | 0,16 mm | – |
| piastra motore rotazione | 5 | 50% | 0,2 mm | – |
| puleggia rotazione 120d | 5 | 40% | 0,2 mm | – |
| piatto girevole | 6 | 40% | 0,2 mm | – |
| montante | 5 | 40% | 0,2 mm | – |
| puleggia spalla 100d | 6 | 50% | 0,2 mm | – |
| puleggia gomito 100d manovella | 6 | 50% | 0,2 mm | – |
| braccio | 7 | 100% | 0,2 mm | – |
| avambraccio | 7 | 100% | 0,2 mm | – |
| asta motrice | 5 | 60% | 0,2 mm | – |
| triangolo | 5 | 60% | 0,2 mm | – |
| polso | 5 | 50% | 0,2 mm | – |
| corpo pinza | 5 | 40% | 0,2 mm | ovunque |
| pignone servo 10d | 6 | 100% | 0,16 mm | – |
| zampa dietro destra | 4 | 40% | 0,2 mm | – |
| guancia destra | 5 | 35% | 0,2 mm | – |
| asta livellamento | 5 | 60% | 0,2 mm | – |
| dito destro | 6 | 60% | 0,16 mm | – |
| fermo rotazione | 6 | 100% | 0,2 mm | – |
| staffa finecorsa gomito | 4 | 50% | 0,2 mm | – |
| puleggia motrice 32d | 8 | 100% | 0,2 mm | solo dal piatto |
| traversa posteriore | 5 | 40% | 0,2 mm | – |
| ponticello esp32 | 4 | 50% | 0,2 mm | – |
| morsetto cinghia | 6 | 100% | 0,2 mm | – |
| mensola rele | 4 | 40% | 0,2 mm | – |

Zampe, guance e dita hanno le stesse impostazioni a destra e a sinistra.
Gli STL in [`STL/`](STL/) sono già appoggiati sul lato giusto, ma senza impostazioni. `_x2` vuol dire stampane due.

I pezzi del riduttore non sono qui: vedi i crediti nel [README](../../README.md).
