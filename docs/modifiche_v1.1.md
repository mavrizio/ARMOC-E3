# Modifiche per la V1.1

Difetti trovati montando la V1.0 e come sono corretti nel modello.

| Difetto | Correzione | Pezzi da rifare | Stato |
|---|---|---|---|
| La mensola del relè non lasciava posto alla guida della linguetta | apertura da 22,4 mm e due angoli corti | mensola del relè (piatto 17) | da provare |
| Il ponticello dell'ESP32-C3 copriva i primi pin delle due file | barra davanti ai pin, linguetta da 12 mm tra le file, preme solo sulla USB | ponticello (piatto 18), il fondo non cambia | da provare |
| La finestra USB e microSD della base chiedeva supporti che lo slicer non riusciva a mettere | tre costole da togliere dopo la stampa | base (piatti 16 e K2), solo se non ancora stampata | da provare |
| Le feritoie esterne della ventola si univano ai fori delle viti | feritoie da 24,4 mm invece di 29,4, sei file invece di cinque, barretta centrale | base (piatti 16 e K2) | da provare |
| Le viti M2,5 dei finecorsa sono una misura in più: le M3, standard sulla Ender, vanno bene | asole da 2,8 a 3,3 mm su montante e staffa del gomito; prefori nella base da 2,1 a 2,5 mm; fori dell'XT60 nella base da 2,8 a 3,3 mm; via tutte le M2,5 da lista e guida | montante, staffa del finecorsa, base | **da fare nel CAD**; M3 provate da Maurizio il 30 dicembre 2026 allargando le asole a mano |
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

Quando i fori dell'XT60 passeranno a 3,3 mm, tra foro e finestra resteranno circa 0,35 mm: rivedere anche la finestra o l'interasse.
