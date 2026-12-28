# Collaudo da banco

Il firmware è lo stesso per due schede: la Creality V1.1.5 (ambiente
`creality_v115`) e la [Creality V4.2.7](#creality-v427) (ambiente
`creality_v427`). Indica sempre l'ambiente con `-e`: senza, PlatformIO li
esegue tutti.

## Creality V1.1.5: compilazione e caricamento

Dalla cartella ARMOC-E3, compila il firmware e identifica la porta USB.
Confronta l'elenco delle porte prima e dopo aver collegato la scheda.

```sh
cd firmware
pio run -e creality_v115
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
pio run -e creality_v115 -t upload --upload-port /dev/cu.PORTA
pio device monitor --port /dev/cu.PORTA
```

## Creality V1.1.5: sequenza di prova

1. A scheda spenta, lascia scollegati riscaldatori e motori e collega il
   pannello originale alla porta EXP1 del display, verificando orientamento e
   serigrafia. Alimenta la scheda con il suo alimentatore.
2. Verifica la scritta ARMOC-E3. Ruota l'encoder nei due sensi per scorrere
   gli assi. Premi per aprire il menu Movimento, percorri le voci un
   dentino alla volta e seleziona **Indietro** per tornare all'elenco.
3. Invia `?` dal monitor seriale e verifica la risposta.
4. Spegni la scheda e scollega anche l'USB. Collega un solo stepper, fissato
   sul banco e con l'albero libero, al connettore X. Rialimenta la scheda,
   seleziona X con `1` e invia `+` e `-` separatamente. Verifica i due
   sensi di movimento e che l'albero torni libero a fine impulso. Ripeti
   anche dal menu Movimento, usando **Avvia +** e **Avvia -**.
   Imposta poi una corsa più lunga e verifica l'arresto con un click.
   Per calibrare il modo Giri, segna l'albero e prova 1,0 giro a bassa
   velocità. Verifica gli impulsi per giro in base al motore e al
   microstepping effettivi.
5. Ripeti su Y, Z ed E0 con `2`, `3` e `4`, spegnendo e scollegando l'USB
   prima di spostare ogni connettore motore. Ripeti sulle altre schede e
   annota per ciascuna porta USB, velocità di upload e risultato dei test.

## Creality V4.2.7

Microcontrollore STM32F103RET6, 24 V, quattro TMC2225 con corrente regolata
dai trimmer. PC3 abilita **tutti e quattro** i motori insieme. Le uscite di
hotend, piatto e ventola restano sempre spente.

### Caricamento da microSD

```sh
cd firmware
pio run -e creality_v427
```

Ogni compilazione crea `firmware/dist/armoc-v427-AAAAMMGG-HHMM.bin`.

1. Copia **solo l'ultimo** `.bin` nella radice di una microSD FAT32.
2. A scheda spenta e USB scollegata, inserisci la microSD.
3. Accendi e attendi l'avvio.

Il bootloader ignora un file con lo stesso nome dell'ultimo caricato: per
ripetere il caricamento ricompila, così il nome cambia. L'upload da USB è
bloccato di proposito.

```sh
pio device monitor -e creality_v427 --port /dev/cu.PORTA
```

All'avvio la seriale (115200 baud) stampa versione, scheda, flash, clock e
causa dell'ultimo reset. Valori attesi: `Flash: 512 KB` e
`Clock: 72 MHz, quarzo`. Il bootloader può azzerare la causa del reset: in
quel caso compare "sconosciuta". Con l'USB collegata la scheda resta accesa
anche senza i 24 V: per rileggere queste righe invia `v`.

### Caricamento con ST-Link

Serve solo per il debug e richiede i pin saldati su P2.

```sh
pio run -e creality_v427_stlink -t upload
```

Scrive a `0x08007000` e lascia intatto il bootloader. Non usare `-t erase` e
non rimuovere l'eventuale protezione in lettura del chip: entrambe le
operazioni cancellano anche il bootloader.

### Comandi

| Seriale | Pannello | Effetto |
|---|---|---|
| `1` `2` `3` `4` | elenco assi | sceglie X, Y, Z, E0 |
| `+` `-` | menu Movimento | 160 impulsi da seriale, corsa impostata da menu |
| `!` | click | ferma il movimento; **non** toglie la tenuta e non spegne il servo |
| `i` | Ingressi | stato degli ingressi e ADC grezzo di TH e TB (0-4095) |
| `h` | Tenuta | alimenta o libera subito tutti i motori |
| `s` | Servo | attiva o spegne gli impulsi, sempre partendo da 1500 µs |
| `<` `>` | Servo, Durata | meno o più 50 µs, tra 1000 e 2000 |
| `v` | | ristampa le righe di avvio, compresa la causa dell'ultimo reset |
| `?` | | aiuto |

Durante un movimento la seriale accetta solo `!`. Le righe ricevute su PB11
compaiono precedute da `PB11>`; oltre 80 caratteri vengono spezzate.

### Sequenza di prova

PA4, PA5, PA6, PA7, PB0 e PB1 **non tollerano 5 V**.

Su questa scheda il pin OUT di BL_T (PB1) sta a circa 4,86 V a vuoto. Usalo solo
con un contatto pulito verso massa e non collegarlo mai all'ESP32-C3.

1. **Solo scheda e pannello.** Niente motori né riscaldatori. Verifica avvio,
   scritta ARMOC-E3, encoder nei due sensi, click e risposta a `?`.
2. **Tester, a scheda accesa.** Hotend, piatto e ventola (PA1, PA2, PA0)
   spenti. Misura a riposo il pin S di J1: attesi 3,3 V. **Se è 5 V, non
   collegare l'ESP32-C3.**
3. **Ingressi.** Apri la voce Ingressi e chiudi a massa un ingresso alla volta:
   finecorsa X, Y e Z, poi PA4 (J1) e PB1. Deve cambiare solo quello, da
   "aperto" a "chiuso".
4. **Motore su X.** Scheda spenta e USB scollegata per collegarlo, fissato al
   banco e con l'albero libero. Prova `+` e `-`, poi un giro completo dal menu
   Movimento. Con 1/16 di passo servono 3200 impulsi: se il giro non torna, il
   microstepping è diverso.
5. **Motore su Y, Z ed E0.** Ripeti la prova. Spegni la scheda e scollega
   l'USB prima di ogni spostamento.
6. **Tenuta.** Albero bloccato e scritta TENUTA sul display quando è attiva,
   albero libero quando è spenta. Controlla la temperatura dei driver.
7. **Servo.** Segnale da PB0, alimentazione a 5 V esterna, massa in comune.
   Nessun movimento finché non invii `s`. Prova poi `<` e `>` a piccoli passi,
   senza arrivare contro i fermi meccanici.
8. **Seriale su PB11.** Adattatore a **3,3 V**, 115200 baud, massa in comune.
   Invia alcune righe e controlla che arrivino sulla USB. Ripeti girando
   l'encoder: deve continuare a funzionare.

### Risultati

Data: 28/12/2026. Firmware: dalla v0.4.0 alla v0.4.2, ultimo file
`armoc-v427-20261228-2129.bin`.

| Prova | Esito | Valori misurati e note |
|---|---|---|
| 1. Avvio, scritta, encoder, seriale | OK | |
| 1. Flash, clock e causa del reset | OK | 512 KB; 72 MHz, quarzo; accensione (RCC_CSR 0xC000000) |
| 2. PA0, PA1, PA2 spenti | OK | circa 0 V sulle uscite |
| 2. Tensione su S di J1 | OK | circa 3,3 V a riposo |
| 3. Finecorsa X | OK | |
| 3. Finecorsa Y | OK | |
| 3. Finecorsa Z | OK | |
| 3. PA4 (J1) | OK | chiuso con 1 kΩ verso massa |
| 3. PB1 | OK | chiuso con 1 kΩ verso massa; **circa 4,86 V a vuoto** su OUT di BL_T |
| 4. Motore su X, impulsi per giro | OK | 3200 impulsi = un giro esatto, 1/16 di passo |
| 5. Motore su Y | OK | |
| 5. Motore su Z | OK | |
| 5. Motore su E0 | OK | |
| 6. Tenuta e temperatura dei driver | tenuta OK | albero bloccato; temperatura da annotare |
| 7. Servo su PB0 | OK | con la v0.4.1; la v0.4.0 si bloccava all'attivazione |
| 8. Seriale su PB11 | | |

### Da ricordare per il firmware del braccio

Con l'USB collegata il microcontrollore resta acceso anche senza i 24 V. Dopo il
fungo il firmware non riparte da zero: al ritorno dei 24 V una tenuta attiva
rialimenta subito i motori e un movimento in corso può continuare. Fino a quando
il firmware non rileva la mancanza dei 24 V, usa il braccio senza USB collegata.
Il firmware definitivo dovrà rilevarla, fermarsi e richiedere l'azzeramento.

## Riferimenti

- [Marlin, piedinatura Creality Melzi e display originale](https://github.com/MarlinFirmware/Marlin/blob/2.1.x/Marlin/src/pins/sanguino/pins_MELZI_CREALITY.h)
- [Marlin, segnali STEP e DIR](https://github.com/MarlinFirmware/Marlin/blob/2.1.x/Marlin/src/pins/sanguino/pins_SANGUINOLOLU_11.h)
- [Marlin, enable e riscaldatori](https://github.com/MarlinFirmware/Marlin/blob/2.1.x/Marlin/src/pins/sanguino/pins_SANGUINOLOLU_12.h)
- [Marlin, profili di upload AVR](https://github.com/MarlinFirmware/Marlin/blob/2.1.x/ini/avr.ini)
- [Marlin, piedinatura Creality V4.2.7](https://github.com/MarlinFirmware/Marlin/blob/bugfix-2.1.x/Marlin/src/pins/stm32f1/pins_CREALITY_V427.h)
- [Marlin, piedinatura comune Creality V4](https://github.com/MarlinFirmware/Marlin/blob/bugfix-2.1.x/Marlin/src/pins/stm32f1/pins_CREALITY_V4.h)
- [Klipper, configurazione Creality V4.2.7](https://github.com/Klipper3d/klipper/blob/master/config/generic-creality-v4.2.7.cfg)
