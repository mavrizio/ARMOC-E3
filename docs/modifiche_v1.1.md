# Modifiche per la V1.1

Difetti trovati montando la V1.0 e come sono corretti nel modello.

| Difetto | Correzione | Pezzi da rifare | Stato |
|---|---|---|---|
| La mensola del relè non lasciava posto alla guida della linguetta | apertura da 22,4 mm e due angoli corti | mensola del relè (piatto 17) | da provare |
| Il ponticello dell'ESP32-C3 copriva i primi pin delle due file | barra davanti ai pin, linguetta da 12 mm tra le file, preme solo sulla USB | ponticello (piatto 18), il fondo non cambia | da provare |
| La finestra USB e microSD della base chiedeva supporti che lo slicer non riusciva a mettere | tre costole da togliere dopo la stampa | base (piatti 16 e K2), solo se non ancora stampata | da provare |
| Le feritoie esterne della ventola si univano ai fori delle viti | feritoie da 24,4 mm invece di 29,4, sei file invece di cinque, barretta centrale | base (piatti 16 e K2) | da provare |
| Le viti M2,5 dei finecorsa sono una misura in più: le M3, standard sulla Ender, vanno bene | asole da 2,8 a 3,3 mm su montante e staffa del gomito; prefori nella base da 2,1 a 2,5 mm; fori dell'XT60 nella base da 2,8 a 3,3 mm; via tutte le M2,5 da lista e guida | montante, staffa del finecorsa, base | **da fare nel CAD**; M3 provate da Maurizio il 30 dicembre 2026 allargando le asole a mano |

Per il ponticello il modello lascia 0,3 mm tra la barra e i connettori Dupont.
Conta sul primo pin a 2,1 mm dal bordo del circuito, lato USB: misura tipica, da controllare sul modulo.
