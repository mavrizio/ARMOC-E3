# ARMOC-E3

Braccio robotico hobbystico basato su componenti recuperati da una Ender 3.
Il primo traguardo è collaudare a banco le schede Creality V1.1.5, il display
e gli stepper. La progettazione meccanica stampata in 3D partirà dopo il
collaudo. Il riduttore epicicloidale 4:1 per NEMA 17 è in sviluppo separato.

## Firmware di banco v0.1.0

Il progetto PlatformIO è in [firmware](firmware/). Il target è una Creality
V1.1.5 con ATmega1284P a 16 MHz e pannello originale ST7920 128×64 con encoder.
Il monitor seriale USB funziona a 115200 baud.

- Il display mostra il canale selezionato e il riscontro di rotazione, pressione
  e rilascio dell'encoder. Il pannello non avvia movimenti.
- `1`, `2`, `3`, `4` selezionano rispettivamente X, Y, Z, E0. Anche la rotazione
  dell'encoder seleziona il canale.
- `+` e `-` inviano 160 impulsi STEP a 500 Hz circa, in direzioni opposte.
  Il senso fisico dipende dal cablaggio. `?` mostra i comandi.
- I driver sono disabilitati all'avvio e dopo ogni prova. X, Y ed E0
  condividono l'enable. Per il collaudo si collega un solo stepper libero per volta.

La [procedura da banco](docs/collaudo.md) include compilazione, upload e verifiche.
