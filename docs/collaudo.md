# Collaudo da banco

## Compilazione e caricamento

Dalla cartella ARMOC-E3, compila il firmware e identifica la porta USB.
Confronta l'elenco delle porte prima e dopo aver collegato la scheda.

```sh
cd firmware
pio run
pio device list
```

Per l'upload serve un bootloader compatibile. Il profilo usa 115200 baud
(Optiboot). Se la scheda ha un bootloader Melzi tradizionale, prova a impostare
`upload_speed = 57600` in `platformio.ini`. Una scheda senza bootloader richiede
un programmatore ISP. Prima di riscriverla, valuta il salvataggio del firmware
originale se vuoi poterlo ripristinare.

Sostituisci `/dev/cu.PORTA` con la porta comparsa. Chiudi il monitor seriale
prima di ripetere l'upload.

```sh
pio run -t upload --upload-port /dev/cu.PORTA
pio device monitor --port /dev/cu.PORTA
```

## Sequenza di prova

1. A scheda spenta, lascia scollegati riscaldatori e motori e collega il
   pannello originale alla porta EXP1 del display, verificando orientamento e
   serigrafia. Alimenta la scheda con il suo alimentatore.
2. Verifica la scritta ARMOC-E3. Ruota l'encoder nei due sensi, quindi premi e
   rilascia. Controlla che il canale e il messaggio cambino.
3. Invia `?` dal monitor seriale e verifica la risposta.
4. Spegni la scheda e scollega anche l'USB. Collega un solo stepper, fissato
   sul banco e con l'albero libero, al connettore X. Rialimenta la scheda,
   seleziona X con `1` e invia `+` e `-` separatamente. Verifica i due
   sensi di movimento e che l'albero torni libero a fine impulso.
5. Ripeti su Y, Z ed E0 con `2`, `3` e `4`, spegnendo e scollegando l'USB
   prima di spostare ogni connettore motore. Ripeti sulle altre schede e
   annota per ciascuna porta USB, velocità di upload e risultato dei test.

## Riferimenti

- [Marlin, piedinatura Creality Melzi e display originale](https://github.com/MarlinFirmware/Marlin/blob/2.1.x/Marlin/src/pins/sanguino/pins_MELZI_CREALITY.h)
- [Marlin, segnali STEP e DIR](https://github.com/MarlinFirmware/Marlin/blob/2.1.x/Marlin/src/pins/sanguino/pins_SANGUINOLOLU_11.h)
- [Marlin, enable e riscaldatori](https://github.com/MarlinFirmware/Marlin/blob/2.1.x/Marlin/src/pins/sanguino/pins_SANGUINOLOLU_12.h)
- [Marlin, profili di upload AVR](https://github.com/MarlinFirmware/Marlin/blob/2.1.x/ini/avr.ini)
