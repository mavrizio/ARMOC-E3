# ARMOC-E3

Braccio robotico hobbystico basato su componenti recuperati da una Ender 3.
Il primo traguardo è collaudare a banco le schede Creality V1.1.5, il display
e gli stepper. La progettazione meccanica stampata in 3D partirà dopo il
collaudo. Il riduttore epicicloidale 4:1 per NEMA 17 è in sviluppo separato.

## Firmware di banco v0.3.0

Il progetto PlatformIO è in [firmware](firmware/). Il target è una Creality
V1.1.5 con ATmega1284P a 16 MHz e pannello originale ST7920 128×64 con encoder.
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
