# Reti e Programmazione Distribuita — Seconda prova valutativa

Cognome: ...

Nome: ...

Matricola: ...

Compilare le celle e gli spazi contrassegnati con `...`, seguendo la traccia PDF. Riportare i calcoli e le motivazioni quando richiesti.

## Esercizio 1 — Subnetting e forwarding (4 punti)

**A (2 punti).**

Subnet mask (decimale puntata): 255.255.255.192 (/26 -> 26 bit a 1, ultimo ottetto 11000000 = 192)

Numero massimo di host utilizzabili per sottorete: 62 (con 32 - 26 = 6 bit per gli host: 2^6 - 2 = 64 - 2 = 62)

| LAN | Broadcast |
|---|---|
| LAN 1 | 192.168.10.63 (rete 192.168.10.0/26, indirizzi 0..63) |
| LAN 2 | 192.168.10.127 (rete 192.168.10.64/26, indirizzi 64..127) |
| LAN 3 | 192.168.10.191 (rete 192.168.10.128/26, indirizzi 128..191) |

**B (1 punto).** Tabella di forwarding di R.

| Prefisso | Interfaccia di uscita |
|---|---|
| 192.168.10.0/26 | 0 |
| 192.168.10.64/26 | 1 |
| 192.168.10.128/26 | 2 |

**C (1 punto).**

| Pacchetto | Passa per R? | Interfaccia di uscita di R (se applicabile) |
|---|---|---|
| A -> B | No (A 192.168.10.10 e B 192.168.10.50 sono entrambi nella LAN 1 192.168.10.0/26) | — |
| A -> D | Sì (D 192.168.10.150 è nella LAN 3 192.168.10.128/26) | 2 |

## Esercizio 2 — Distance Vector (4 punti)

Calcoli:
- B: min(2 + 0, 5 + 4) = min(2, 9) = 2 (via B)
- C: min(2 + 4, 5 + 0) = min(6, 5) = 5 (via C)
- D: min(2 + 6, 5 + 2) = min(8, 7) = 7 (via C)
- E: min(2 + 3, 5 + 4) = min(5, 9) = 5 (via B)

| Destinazione | Distanza | Next hop |
|---|---:|---|
| A | 0 | — |
| B | 2 | B |
| C | 5 | C |
| D | 7 | C |
| E | 5 | B |

## Esercizio 3 — Analisi di una cattura di rete (5 punti)

**A (2 punti).**

Numero di router intermedi: 2

Percorso (indicare gli IP osservati nelle risposte ICMP):

A -> 10.0.0.1 -> 10.0.1.1 -> B

**B (1 punto).** Motivo dei messaggi ICMP Time Exceeded:

Il primo datagramma UDP parte con TTL = 1: arrivato al primo router (10.0.0.1), il TTL viene decrementato a 0, quindi il router lo scarta e invia ad A un ICMP Time Exceeded. Il secondo datagramma parte con TTL = 2, supera il primo router (TTL = 1) e arriva al secondo router (10.0.1.1), dove il TTL si azzera, provocando il secondo ICMP Time Exceeded.

**C (1 punto).** Motivo del messaggio ICMP Port Unreachable:

Il terzo datagramma parte con TTL = 3, attraversa i due router intermedi e raggiunge l'host di destinazione B (10.0.3.20) con TTL = 1. Poiché su B non c'è nessuna applicazione in ascolto sulla porta UDP 33434, B risponde ad A con un messaggio ICMP Port Unreachable.

**D (1 punto).** Caso in cui sia presente un'applicazione UDP in ascolto:

No, il messaggio ICMP Port Unreachable non verrebbe generato: il datagramma verrebbe consegnato regolarmente al socket dell'applicazione in ascolto sulla porta UDP 33434 tramite demultiplexing.

## Esercizio 4 — OSPF e BGP (3 punti)

**A (2 punti).** Tabella dopo il guasto.

| Destinazione | Primo salto (next hop) | Costo OSPF |
|---|---|---|
| BG1 | R3 | 9 |
| BG2 | R3 | 5 |
| 203.0.113.0/24 | R3 | — |

**B (1 punto).**

Router di uscita selezionato prima del guasto: BG2

Router di uscita selezionato dopo il guasto: BG2

Motivazione: Nella selezione delle rotte BGP, l'attributo Local Preference ha precedenza rispetto alla lunghezza dell'AS-PATH e al costo OSPF verso il NEXT_HOP (hot-potato routing). Poiché la rotta via BG2 ha Local Preference 200 contro 100 di BG1 (a parità di lunghezza AS-PATH pari a 2), R1 seleziona BG2 già prima del guasto nonostante il costo OSPF verso BG1 sia inferiore (3 contro 5). Dopo il guasto gli annunci BGP restano invariati, quindi R1 continua a selezionare BG2 (che ora ha anche costo OSPF minore: 5 contro 3 + 4 + 2 = 9).

## Esercizio 5 — NAT (4 punti)

**A (2 punti).** Segmento inviato da A al server.

| Tratto | IP sorgente | Porta sorgente | IP destinazione | Porta destinazione |
|---|---|---:|---|---:|
| Prima del NAT | 192.168.1.10 | 5100 | 198.51.100.10 | 80 |
| Dopo il NAT | 203.0.113.8 | 7001 | 198.51.100.10 | 80 |

**B (2 punti).** Segmento di risposta del server, dopo la traduzione NAT.

| IP sorgente | Porta sorgente | IP destinazione | Porta destinazione |
|---|---:|---|---:|
| 198.51.100.10 | 80 | 192.168.1.20 | 5100 |

## Esercizio 6 — Switch Ethernet (4 punti)

**A (3 punti).**

| Frame | Porte di uscita | Flooding (Sì/No) |
|---|---|---|
| B -> A | 1 (impara B -> 2, A è noto su porta 1) | No |
| A -> D | 2, 3, 4 (A -> 1 già noto, D non è in tabella) | Sì |
| D -> C | 3 (impara D -> 4, C è noto su porta 3) | No |
| C -> B | 2 (C -> 3 già noto, B è noto su porta 2) | No |

**B (1 punto).** Learning table finale.

| Indirizzo MAC | Porta |
|---|---|
| A | 1 |
| B | 2 |
| C | 3 |
| D | 4 |

## Esercizio 7 — Controllo degli errori (6 punti)

### Hamming

**A (2 punti).** Distanze fra le coppie di codeword.

| Coppia | Distanza |
|---|---:|
| 00, 01 | 4 |
| 00, 10 | 3 |
| 00, 11 | 5 |
| 01, 10 | 5 |
| 01, 11 | 3 |
| 10, 11 | 4 |

Distanza minima L: 3

**B (1 punto).** Il codice soddisfa il requisito di correzione e rilevazione simultanee?

Risposta e motivazione: No. Per garantire simultaneamente la correzione di c errori e la rilevazione fino a d errori complessivi (con d >= c) deve valere L >= c + d + 1. Con c = 1 e d = 2 occorre L >= 1 + 2 + 1 = 4, mentre questo codice ha distanza minima L = 3. Infatti, usando la correzione di 1 errore, una parola con 2 errori (es. 110000 ottenuta da 000000) dista 1 da 110001 e verrebbe corretta erroneamente invece di essere rilevata.

**C (1 punto).**

| Codeword | Distanza dalla parola ricevuta |
|---|---:|
| 000000 | 4 |
| 001111 | 4 |
| 110001 | 1 |
| 111110 | 3 |

Parola di codice corretta: 110001

Messaggio originario: 10

### CRC

**D (1 punto).** Divisione modulo 2 (riportare i passaggi).

```text
11010111 | 1011
1011     | Quoziente: 11110
----
01100
 1011
 ----
 01111
  1011
  ----
  01001
   1011
   ----
   00101
    0000
    ----
    0101
```

Resto: 101

Esito del controllo: Errore rilevato (il resto 101 è diverso da 000, quindi la sequenza ricevuta non è divisibile per G).

**E (1 punto).** Significato di un resto nullo:

No, un resto nullo non garantisce l'assenza di errori: indica soltanto che la sequenza ricevuta è divisibile per G(x). Se il canale introduce un pattern di errore E(x) diverso da zero che risulta divisibile per G(x) (ad esempio un burst di lunghezza >= r + 1 multiplo di G(x)), il resto della divisione sarà comunque 0 e l'errore non verrà rilevato.
