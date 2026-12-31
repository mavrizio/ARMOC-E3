# Modifiche per la V1.1

Difetti trovati montando la V1.0 e come sono corretti nel modello.

| Difetto | Correzione | Pezzi da rifare | Stato |
|---|---|---|---|
| La mensola del relè non lasciava posto alla guida della linguetta | apertura da 22,4 mm e due angoli corti | mensola del relè (piatto 17) | da provare |
| Il ponticello dell'ESP32-C3 copriva i primi pin delle due file | barra davanti ai pin, linguetta da 12 mm tra le file, preme solo sulla USB | ponticello (piatto 18), il fondo non cambia | da provare |
| La finestra USB e microSD della base chiedeva supporti che lo slicer non riusciva a mettere | tre costole da togliere dopo la stampa | base (piatti 16 e K2), solo se non ancora stampata | da provare |
| Le feritoie esterne della ventola si univano ai fori delle viti | feritoie da 24,4 mm invece di 29,4, sei file invece di cinque, barretta centrale | base (piatti 16 e K2) | da provare |
| Le viti M2,5 erano una misura in più: le M3, standard sulla Ender, vanno bene | asole da 3,3 mm su montante e staffa del gomito, prefori da 2,5 mm nella base, M3 × 12 cilindriche al posto delle M2,5 in tutti gli elenchi | montante (04, 04b), staffa del finecorsa (03), base (16, K2). Sui pezzi già stampati basta allargare a mano | corretto nel CAD; M3 provate da Maurizio il 30 dicembre 2026 |
| Il foro dell'XT60 era più piccolo del connettore vero: sagoma stimata, mai misurata | finestra da 19,4 × 12,1 mm, fori M3 da 3,3 mm a 25 mm, sulle misure prese da Maurizio | base (16, K2). Quella già stampata si allarga con dima e piastrina del piatto 21 | corretto nel CAD, da provare |
| **I due angoli posteriori della base si aprivano in una fessura**: raccordo esterno da 14 mm, vano interno a spigolo vivo, spessore zero nello spigolo | raccordo interno da 10 mm, parete da 4 mm anche in curva | base (piatti 16 e K2). Quella già stampata si recupera con i due rinforzi del piatto 20 | corretto nel CAD, da provare |

Per il ponticello il modello lascia 0,3 mm tra la barra e i connettori Dupont.
Conta sul primo pin a 2,1 mm dal bordo del circuito, lato USB: misura tipica, da controllare sul modulo.

## Rinforzi per la base stampata prima del 31 dicembre 2026

Piatto [`20_rinforzi_base`](../cad/stampa/A1_mini/20_rinforzi_base.3mf): due barrette uguali, 10,9 × 4,7 × 84 mm, una per angolo.

1. Prova a secco: la barretta va in verticale nell'angolo, spinta contro il soffitto. La faccia da 10,9 mm sta sulla parete posteriore, quella da 4,7 mm sul fianco, tra la parete e la colonna degli inserti. Lo smusso va verso lo spigolo.
2. Carteggia le facce da incollare con grana 80-120 e pulisci con alcol isopropilico.
3. Chiudi la fessura da fuori con nastro.
4. Epossidica bicomponente strutturale, non ciano. Riempi anche lo spigolo.
5. Tieni premuto contro la parete posteriore fino a indurimento completo.

In basso restano liberi circa 5 mm. Nel modello le barrette non toccano fondo, ventola, motore e zavorra.

Finestre della base per USB-C dell'ESP32-C3, microSD e micro-USB della Creality: **provate da Maurizio** il 31 dicembre 2026, perfette.

## XT60 sulla base stampata prima del 31 dicembre 2026

Piatto [`21_dima_e_piastrina_xt60`](../cad/stampa/A1_mini/21_dima_e_piastrina_xt60.3mf): la dima, lunga 54,6 mm, e la piastrina da montare dentro, 33 × 19 × 3,6 mm.
Da togliere: circa 1,4 mm per lato e 1,55 mm sopra e sotto.

1. Riempi i due fori vecchi con l'epossidica, insieme ai rinforzi degli angoli. Aspetta 24 ore: i fori nuovi cadono in parte sopra.
2. Appoggia la dima da fuori, col foro tondo su quello del portafusibile. La finestra vecchia deve restare centrata in quella della dima. Fissa con nastro e segna la finestra.
3. Fora da 2 mm attraverso la dima, poi togli la dima e passa a 3,3 mm. Legno premuto dietro, bassa velocità.
4. Solo dopo allarga la finestra con la lima piatta, dritto attraverso la parete, senza fare leva. Angoli un po' tondi.
5. Prova spesso il connettore e fermati appena entra a mano.
6. Monta la piastrina dietro la parete, con le sedi dei dadi verso l'interno: viti svasate M3 × 14 da fuori, dadi M3 nelle sedi.

Interasse di 25 mm **confermato da Maurizio** il 31 dicembre 2026. Le asole della piastrina accettano ±0,3 mm.

## Misure ancora stimate dei pezzi comprati

Da prendere col calibro prima di montarli, perché toccano parti stampate.

| Pezzo | Misura | Nel modello |
|---|---|---|
| Portafusibile | cappuccio e dado | 16 e 17 mm; cappuccio fino a 19. Foro da 12 e lunghezza 39 mm confermati dall'annuncio |
| Fungo | sporgenza dietro il pannello, contatti compresi | 40 mm, massimo circa 46; in arrivo |
| Zoccolo del relè | larghezza × profondità × altezza | 28 × 28 × 28 mm |
| ADXL345 | centro dei fori dal bordo | 2,6 mm |
| ESP32-C3 | primo pin dal bordo, lato USB | 2,1 mm |
| XT60E | sporgenza del corpo dietro la flangia | 9 mm |
