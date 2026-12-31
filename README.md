# ARMOC-E3

Braccio robotico hobbystico basato su componenti recuperati da una Ender 3.
Il primo traguardo è collaudare a banco le schede Creality V1.1.5, il display
e gli stepper. In parallelo è pronta la prima versione della meccanica stampata
in 3D: un braccio palettizzatore a 3 assi con pinza.

![Il braccio ARMOC-E3](docs/img/braccio.png)

*I colori sono quelli del modello: la prima stampa è tutta in PETG arancione.*

## Stato

| Parte | Stato |
|---|---|
| Firmware di banco | v0.4.2, provato sulla Creality 4.2.7: motori, finecorsa e servo |
| Meccanica | V1.0 stampata quasi tutta e in montaggio; correzioni in [`docs/modifiche_v1.1.md`](docs/modifiche_v1.1.md) |
| Riduttori 4:1 | in montaggio, da provare al banco |
| Firmware del braccio | da scrivere |

## Il braccio

- 3 assi più pinza, 250 g di carico previsto, bracci da 150 + 150 mm
- Motori in basso, parallelogramma per il gomito e aste che tengono la pinza in piano
- Spalla e gomito 12,5:1 (epicicloidale 4:1 e cinghia), rotazione 6:1 a cinghia
- Elettronica e display nella base, fungo di emergenza sul pannello
- ESP32-C3 e due ADXL345 per misurare inclinazione e vibrazioni

> Senza corrente il braccio scende, solo rallentato dalle molle. Le verifiche sono stime al calcolatore:
> prima di dare corrente segui le prove in [`docs/montaggio.md`](docs/montaggio.md).

## Cosa c'è nel repository

| Cartella | Contenuto |
|---|---|
| [`cad/stampa`](cad/stampa/LEGGIMI.md) | Piatti 3MF per Bambu A1 mini, alternative per Kobra X, STL |
| [`cad/step`](cad/step/) | Assieme e singoli pezzi in STEP |
| [`cad/sorgenti`](cad/sorgenti/LEGGIMI.md) | Modello parametrico |
| [`config/braccio.json`](config/braccio.json) | Lunghezze, riduzioni, limiti e pin per il firmware |
| [`docs/montaggio.md`](docs/montaggio.md) | Materiali, montaggio e cablaggio |
| [`docs/disegni`](docs/disegni/) | Manuale in PDF: lista ferramenta, tagli, inserti, sequenza di montaggio, schema elettrico |
| [`docs/modifiche_v1.1.md`](docs/modifiche_v1.1.md) | Difetti trovati montando e correzioni |
| [`docs/parametri.md`](docs/parametri.md) | Cinematica, scelte e verifiche |
| [`docs/collaudo.md`](docs/collaudo.md) | Collaudo a banco delle schede |
| [`firmware`](firmware/) | Progetto PlatformIO |

Per iniziare: stampa [`01_provini.3mf`](cad/stampa/A1_mini/01_provini.3mf) e controlla gli accoppiamenti.

## Firmware di banco v0.4.2

Il progetto PlatformIO è in [firmware](firmware/). Funziona su due
schede, Creality V4.2.7 (`creality_v427`, quella del braccio) e V1.1.5 (`creality_v115`), con il
pannello originale ST7920 128×64 con encoder.
Il monitor seriale USB funziona a 115200 baud.

- Ruota l'encoder per scegliere X, Y, Z o E0 e premi per aprire il menu
  **Movimento**. Premi su un valore per modificarlo e premi di nuovo per
  confermarlo. L'asterisco indica se la corsa è impostata in impulsi o giri.
- **Impulsi** imposta da 10 a 50.000 impulsi STEP, a incrementi di 10.
  **Giri** imposta da 0,1 a 5,0 giri dell'albero a incrementi di 0,1.
  **Imp/giro** è la calibrazione per il modo Giri. Il valore iniziale 3200
  presume un motore da 200 passi interi/giro con microstepping 1/16.
- **Imp/s** imposta la velocità obiettivo da 50 a 2000 impulsi al secondo.
  **Avvia +** e **Avvia -** eseguono la corsa con una rampa di avvio e frenata.
  Durante la corsa, premi la manopola per fermare il motore.
- Da USB, `1`, `2`, `3`, `4` selezionano X, Y, Z, E0. `+` e `-`
  avviano la prova breve da 160 impulsi, `!` ferma il moto e `?` mostra l'aiuto.
- I driver sono disabilitati all'avvio e dopo ogni prova. X, Y ed E0
  condividono l'enable. Per il collaudo si collega un solo stepper libero per volta.

La [procedura da banco](docs/collaudo.md) include compilazione, upload e verifiche.

## Crediti

Il riduttore epicicloidale è lo *Stackable Nema 17 Gearbox* di **Advanced Hobby Lab**, pubblicato su Printables
con licenza [CC BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/).
Video dell'autore: <https://www.youtube.com/watch?v=z6qtcwyZMJQ>.
I suoi file non sono inclusi: vanno scaricati dalla sua pagina. La licenza non consente usi commerciali.
