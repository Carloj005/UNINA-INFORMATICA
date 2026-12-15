---
marp: true
theme: default
paginate: true
header: "Reti e Programmazione Distribuita - Prof. Alberto Finzi"
footer: "Università degli Studi di Napoli Federico II"
style: |
  section {
    font-size: 20px;
    line-height: 1.36;
    padding: 46px 52px 50px 52px;
  }
  h1 { font-size: 1.85em; }
  h2 { font-size: 1.32em; margin-top: 0; margin-bottom: 0.4em; }
  h3 { font-size: 1.05em; margin: 0.35em 0 0.2em 0; }
  p, ul, ol { margin: 0.28em 0; }
  li { margin: 0.16em 0; }
  pre { font-size: 0.7em; line-height: 1.24; padding: 0.5em 0.75em; margin: 0.35em 0; }
  table { font-size: 0.84em; margin: 0.35em 0; }
  th, td { padding: 0.28em 0.5em; }
---

# Reti e Programmazione Distribuita
## Lezioni 27–29: Il Livello di Collegamento — Servizi, Framing e Gestione degli Errori

Università degli Studi di Napoli Federico II
*(Traduzione in italiano delle slide del Prof. Alberto Finzi)*

---

## Il Ruolo di un Singolo Salto (*Hop*) e Nodi/Link

- Il **livello di rete** determina il cammino end-to-end fra host (anche remoti) e sceglie il *next hop*.
- Il **livello di collegamento (*Data Link*)** trasferisce i pacchetti tra nodi **adiacenti** lungo un singolo collegamento fisico (*link*), mentre il **livello fisico** trasmette i singoli bit come segnali (impulsi elettrici, luce, onde radio).
- Nodi e collegamenti compongono l'intera infrastruttura (host, router, switch, access point):
  - **Link point-to-point:** collega due soli nodi (nessuna contesa).
  - **Link broadcast:** canale condiviso tra più nodi → richiede indirizzamento MAC e controllo d'accesso (*Multiple Access*).
- **Un datagramma, molti incapsulamenti:** attraversando Wi-Fi → Switch Ethernet → Router → Fibra ISP, il pacchetto viene imbustato e sbustato in un frame diverso ad ogni salto, mantenendo intatto il datagramma IP end-to-end.

---

## Struttura del Frame e Servizi del Livello Data Link

```text
+--------+-------------------------+---------+
| Header | Payload (Datagramma IP) | Trailer |   [Trailer = es. FCS / CRC]
+--------+-------------------------+---------+
```

- **MTU (*Maximum Transmission Unit*):** dimensione massima del pacchetto di rete trasportabile in un singolo frame.
- I **4 servizi possibili** del livello di collegamento:
  1. **Framing:** incapsulare i datagrammi in frame delimitando inizio e fine (header + payload + trailer).
  2. **Link Access (MAC):** regolare l'accesso al mezzo su canali condivisi (*Medium Access Control*).
  3. **Consegna affidabile (*Reliable Delivery*):** opzionale; ritrasmissioni locali utili su link rumorosi (Wi-Fi), evitate su link cablati veloci (Ethernet) per limitare l'overhead.
  4. **Rilevazione e correzione degli errori:** controlli hardware veloci su header e payload dell'intero frame (parità, checksum, CRC, codici a correzione d'errore).

---

## Tre Classi di Servizio e Ottimizzazione Locale

| Classe di servizio | ACK | Connessione | Esempio tipico |
| :--- | :---: | :---: | :--- |
| **Unacknowledged connectionless** | No | No | Ethernet (errori rari; voce/video real-time) |
| **Acknowledged connectionless** | Sì | No | IEEE 802.11 Wi-Fi (ritrasmissione locale) |
| **Acknowledged connection-oriented** | Sì | Sì | Link satellitari lunghi (consegna in ordine) |

- **Ritrasmissioni locali vs end-to-end:** recuperare un frame corrotto sul singolo link wireless evita di doverlo ritrasmettere attraverso l'intero cammino TCP. Tuttavia l'affidabilità hop-by-hop **non** sostituisce quella end-to-end (pacchetti possono comunque perdersi per congestione nei router).
- **Controllo di flusso su singolo link:** previene il trabocco del buffer del ricevitore (*feedback-based* es. frame `PAUSE` Ethernet, o *rate-based*).

---

## Implementazione Hardware/Software e Media Fisici

- Il livello di collegamento vive principalmente nella **scheda di rete (NIC)** (espansione PCIe o integrata su scheda madre/SoC), combinando CPU/driver e silicio dedicato:
  - **Software (CPU + driver):** configurazione interfaccia, risoluzione indirizzi, incapsulamento base, buffer di memoria e gestione interrupt.
  - **Hardware (Controller NIC):** trasmissione/ricezione frame, generazione/verifica **CRC**, filtraggio indirizzi MAC, controllo MAC e trasferimento **DMA** in RAM.
  - **Hardware Fisico:** modulazione/demodulazione del segnale.

| Mezzo trasmissivo | Segnale | Vantaggi principali | Limiti principali |
| :--- | :--- | :--- | :--- |
| **Wireless** (Wi-Fi/BT) | Onde radio | Mobilità, posa immediata | Interferenze, canale condiviso |
| **Doppino in rame** | Impulsi elettrici | Basso costo, installazione facile | Distanza limitata, interferenze EM |
| **Fibra ottica** | Impulsi luminosi | Alte velocità, lunghe distanze, immune a EM | Costo e complessità d'installazione |

---

## Il Problema del Framing e Requisiti

- Il livello fisico consegna un **flusso continuo di bit** (soggetto ad errori e problemi di sincronizzazione); il livello di rete ragiona su **pacchetti discreti**.
- Il ricevitore deve poter identificare con certezza **inizio e fine** di ogni frame per estrarre i pacchetti, controllare gli errori e abilitare eventuali ritrasmissioni selettive.
- **3 requisiti fondamentali:**
  1. **Delimitazione non ambigua** di inizio e fine frame.
  2. **Efficienza:** minimo overhead trasmissivo e computazionale.
  3. **Risincronizzazione:** dopo un errore sui delimitatori, il ricevitore deve riallinearsi rapidamente ai frame successivi.
- **4 tecniche classiche:** *Byte Count*, *Byte Stuffing*, *Bit Stuffing*, *Violazioni di codifica fisica*.

---

## Byte Count e Byte Stuffing

- **1. Byte Count (quasi mai usato):** ogni frame inizia con un campo che indica la sua lunghezza totale in byte. Se un solo bit del contatore viene corrotto, il ricevitore **perde la sincronizzazione su tutto lo stream successivo**.
- **2. Flag Bytes + Byte Stuffing:** un byte speciale `FLAG` delimita inizio e fine; due `FLAG` consecutivi separano frame adiacenti.
  - Se `FLAG` o `ESC` compaiono nei dati utili, il mittente inserisce davanti un byte di escape `ESC`:

| Dati originali | Dopo Byte Stuffing | Regola di Destuffing |
| :--- | :--- | :--- |
| `A FLAG B` | `A ESC FLAG B` | Alla lettura di un `ESC`, scartarlo e prendere il byte successivo alla lettera. |
| `A ESC B` | `A ESC ESC B` | Efficace: un errore fa perdere **un solo frame** (basta cercare la coppia di `FLAG`). |
| `A ESC FLAG B` | `A ESC ESC ESC FLAG B` | Overhead pessimo: **fino al 100%** ($100 \text{ B} \to 200 \text{ B}$). |

---

## Bit Stuffing, Costo dello Stuffing e Codifiche Fisiche

- **3. Flag Bits + Bit Stuffing:** delimitatore standard **`01111110`** (sei `1` consecutivi, usato es. in HDLC e USB).
  - **Trasmissione:** dopo ogni sequenza di **cinque `1` consecutivi** nei dati, il mittente inserisce uno **`0`** (*bit di stuffing*).
  - **Ricezione:** ogni **`0`** che segue cinque `1` viene eliminato (*bit destuffing*). Sei `1` di fila compaiono **solo** nei flag!
  - *Esempio:* ricevuto `[01111110] 011111[0]011111[0]11011111[0]01 [01111110]` → dati originali: `0111110111111101111101` (3 bit rimossi).
  - **Overhead massimo del bit stuffing:** **20%** (1 bit ogni 5, es. $100 \to 120$ bit). Svantaggio comune allo stuffing: la lunghezza trasmessa dipende dal *contenuto* del payload.
- **4. Violazioni di codifica al livello fisico:** usare parole di codice ridondanti riservando simboli vietati nei dati come delimitatori (es. **4B/5B**: mappa 4 bit in 5 bit → 32 codici disponibili ma solo 16 per i dati; niente stuffing!).
- In pratica (Ethernet 802.3, Wi-Fi 802.11) si combinano **Preambolo**, **Start Delimiter** e campo **Lunghezza** / delimitatore finale.

---

## Rilevazione vs Correzione degli Errori (EDC & FEC)

- Rumore elettromagnetico, attenuazione e interferenze alterano bit in transito:

```text
[ Header Link | D (d bit) | EDC ]  ===>  canale rumoroso  ===>  [ D' | EDC' ]  ---> Check(D' + EDC')
```

- **Error Detection (ED):** aggiunge poca ridondanza ($EDC$); se i conti non tornano, il frame viene **scartato** (e lasciato recuperare alle ritrasmissioni di livello link o TCP). Ideale per canali a **basso tasso d'errore** (fibra, doppino).
- **Forward Error Correction (FEC):** aggiunge più ridondanza così da **correggere direttamente al ricevitore** (entro i limiti del codice) senza attendere ritrasmissioni. Essenziale su link wireless rumorosi o ad alta latenza.
- *Avvertenza:* anche i bit di controllo $EDC$ possono corrompersi; rari pattern "patologici" possono risultare comunque indistinguibili e non rilevati.

---

## Controllo di Parità (Singola e Bidimensionale)

- **Parità singola:** si aggiunge 1 bit ai $d$ bit in modo che gli `1` totali siano **pari** (*even*, XOR dei bit dati) o dispari (*odd*).
  - **Distanza di Hamming minima:** $L = 2$. Rileva qualsiasi numero **dispari** di errori, ma fallisce su errori **pari** (su errori a raffica — *burst* — la mancata rilevazione sfiora il **50%**).
- **Parità bidimensionale:** i bit sono disposti in una matrice $n \times m$ calcolando un bit di parità per ogni **riga**, ogni **colonna** e il bit d'angolo:

```text
1 0 1 0 1 | 1         1 [0] 1 0 1 | 1   <- errore riga 2
1 1 1 1 0 | 0   ===>  1 [0] 1 1 0 | 0      + colonna 2
0 1 1 1 0 | 1         0 [1] 1 1 0 | 1   => corregge 1 bit!
-------------         ---------------
0 0 1 0 1 | 0         0 [0] 1 0 1 | 0   (rileva ma non corregge 2 errori)
```

- Inoltre, trasmettendo per righe e controllando per colonne, una raffica lunga $n$ bit tocca **al massimo un bit per colonna**, attivando più colonne fallite!

---

## Checksum vs Divisione Polinomiale

- **Checksum:** divide i dati in parole da $k$ bit e ne somma i valori.
  - **Internet Checksum (TCP/UDP):** somma in **complemento a 1** su parole da 16 bit, poi complemento a 1 del risultato. Molto veloce, ma debole (non rileva scambio d'ordine delle parole né errori compensati).
  - **Fletcher's Checksum:** pesa valore e **posizione** di ogni parola (migliora rispetto al riordino).
- **Perché Transport somma (Checksum) e Data Link divide (CRC)?**
  - TCP/UDP gira in **software sulla CPU** del kernel ad ogni segmento: servono somme economiche.
  - Il Data Link gira in **circuiti hardware dedicati sulla NIC** a velocità di linea (*wire speed*), dove i registri a scorrimento per dividere in modulo 2 costano pochissimo e offrono protezione molto più forte.

---

## Cyclic Redundancy Check (CRC): Fondamenti Matematici

- Una sequenza binaria equivale a un **polinomio sul campo finito** $\mathbb{F}_2 = (\{0,1\}, +_2, \cdot_2)$:
  - Es. `1101010` $\longleftrightarrow x^6 + x^5 + x^3 + x$.
  - Addizione e sottrazione polinomiale coincidono entrambe con lo **XOR bit-a-bit** ($1 + 1 = 1 - 1 = 0$ in $\mathbb{F}_2$).
  - Moltiplicare per $x^k$ significa fare **shift a sinistra** di $k$ bit (`shiftLeft(bin(P), k)`).
- Dati i bit $D$ ($d$ bit) e un polinomio generatore $G$ di grado $r$ ($r+1$ bit, MSB $= 1$):
  1. Si divide $x^r D(x)$ per $G(x)$ nel dominio $F_2[x]$ trovando resto $R(x)$ di grado $< r$:
     $$x^r D(x) = Q(x) G(x) + R(x) \implies R(x) = D(x)\, x^r \bmod G(x)$$
  2. Il messaggio trasmesso $M(x) = x^r D(x) + R(x) = x^r D(x) - R(x) = Q(x)G(x)$ è **esattamente divisibile per $G(x)$** per costruzione.

---

## CRC: Esempio Svolto (Mittente e Ricevente)

Dati $D = \texttt{101110}$ ($d=6$), generatore $G = \texttt{1001}$ ($r=3$, cioè $G(x)=x^3+1$):

```text
  MITTENTE (D append r=3 zeri: 101110000)       RICEVENTE (M' = 101110011)
  101110000 | 1001                              101110011 | 1001
  1001                                          1001
  ----                                          ----
  001010                                        001010
    1001                                          1001
    ----                                          ----
    001100                                        001101
      1001                                          1001
      ----                                          ----
      01010                                         01001
       1001                                          1001
       ----                                          ----
       0011  --> CRC = 011                           0000  --> Resto 0: nessun errore rilevato!
```

- Se al ricevente il resto è diverso da zero, la scheda di rete **scarta silenziosamente il frame** (su Ethernet nessun avviso al mittente né al livello di rete; eventuale recupero lasciato a TCP).

---

## CRC: Capacità su Errori a Raffica (*Burst Error*)

- Esempio standard **Ethernet IEEE 802.3 (CRC-32):** generatore da 33 bit (`100000100110000010001110110110111`).
- Un **burst error di lunghezza $L$** è una sequenza che inizia e finisce con un bit errato (i bit intermedi possono essere errati o intatti): $E(x) = x^k B(x)$ con $\deg B = L - 1$.
- Con generatore tale che $G(0) = 1$ e $\deg G = r$, l'errore passa inosservato **se e solo se $G(x)$ divide $B(x)$**:
  1. **$L \le r$:** $\deg B < \deg G \implies$ divisibilità impossibile → **$P_{\text{rilevazione}} = 1$ (100%)**.
  2. **$L = r + 1$:** stesso grado; l'unico pattern non rilevato è $B(x) = G(x)$ tra $2^{r-1}$ burst possibili → **$P_{\text{rilevazione}} = 1 - 2^{-(r-1)}$**.
  3. **$L > r + 1$:** multipli di $G(x)$ sono $2^{L-r-2}$ su $2^{L-2}$ pattern → **$P_{\text{rilevazione}} = 1 - 2^{-r}$**.

---

## Codici a Blocchi e Distanza di Hamming

- Un **codice $(n, m)$** mappa $m$ bit di dato in **codeword** da $n = m + r$ bit con **code rate** $m/n$. Solo $2^m$ parole su $2^n$ sono valide.
- La **distanza di Hamming minima $L$** è il minimo numero di bit in cui differiscono due qualunque codeword valide distinte.
  - *Es. parità singola:* $L=2$. *Es. $(10,2)$ con `{0000000000, 0000011111, 1111100000, 1111111111}`:* $L=5$.
- **Capacità massime teoriche:**
  - **Sola rilevazione:** fino a $d_{\max} = L - 1$ errori ($d$ flip non trasformano una codeword valida in un'altra).
  - **Sola correzione:** fino a $c_{\max} = \lfloor (L - 1) / 2 \rfloor$ errori (la codeword originaria resta l'unica più vicina).
- **Compromesso Rilevazione / Correzione:** non si possono massimizzare entrambe insieme! Per garantire correzione fino a $c$ errori e rilevazione fino a $d$ errori ($d \ge c$):
$$L \ge c + d + 1$$

---

## Trade-off di Hamming: Perché $L \ge c + d + 1$

- Esempio con $L = 5$ (codeword valide `00000` e `11111`). Mittente invia `00000`, `3` bit invertiti → ricevuto `11100` (distanza `3` da `00000`, `2` da `11111`):
  - **Solo rilevazione** ($c=0, d=4$): rifiuta `11100` → *errore rilevato*.
  - **Correzione $c=1$** ($d=3$, poiché $5 \ge 1+3+1$): accetta entro raggio $1$; per $2\text{–}3$ flip **rifiuta** → *errore rilevato*.
  - **Correzione massima $c=2$** ($d=2$): `11100` è entro raggio $2$ da `11111` → **correzione errata**!

```text
Errori:   0 flip   1 flip   |   2 flip   3 flip   |   4 flip   5 flip
          [ 00000   10000 ] |  [ 11000   11100 ]  |  [ 11110   11111 ]
          <--- Corregge --->|  <---- Rileva ----->|  <-- Nessuna garanzia -->  (con c=1, d=3)
```

---

## Codici di Hamming (Correzione Efficiente con Sindrome)

- Confrontare tutte le $2^m$ codeword è costoso; i **codici di Hamming** correggono errori singoli in modo diretto tramite la **sindrome**.
- Numerando le posizioni da `1`:
  - I **bit di parità** stanno alle potenze di `2` ($1, 2, 4, 8, \dots$).
  - Ogni bit di parità $P_{2^k}$ controlla le posizioni la cui rappresentazione binaria ha un `1` al bit $k$-esimo.

| Bit parità (Hamming $(11, 7)$) | Posizioni controllate | Esempio con errore sul bit 7 |
| :---: | :--- | :---: |
| **`P1`** (bit 0 = 1) | `1, 3, 5, 7, 9, 11` | **Fail (`1`)** |
| **`P2`** (bit 1 = 1) | `2, 3, 6, 7, 10, 11` | **Fail (`1`)** |
| **`P4`** (bit 2 = 1) | `4, 5, 6, 7` | **Fail (`1`)** |
| **`P8`** (bit 3 = 1) | `8, 9, 10, 11` | **Pass (`0`)** |

$$\text{Sindrome } (P_8 P_4 P_2 P_1)_2 = \texttt{0111}_2 = 7_{10} \implies \text{invertire il bit } 7\text{ per correggere!}$$

---

## Panoramica dei Codici Correttori (FEC) nella Pratica

- **Codici di Hamming (ed Extended Hamming):** individuano errori singoli tramite sindrome (la versione estesa rileva anche 2 errori). Usati nelle **memorie RAM ECC**.
- **Codici Convoluzionali:** ogni output codificato dipende dal bit corrente e dai precedenti tramite memoria a registro; decodifica a massima verosimiglianza (*Viterbi*). Usati in **Wi-Fi e comunicazioni spaziali**.
- **Codici di Reed–Solomon:** operano su blocchi di bit (*simboli*), rendendoli molto efficaci contro **errori a raffica** (*burst*). Usati in **CD/DVD, DSL, trasmissioni satellitari**.
- **Codici LDPC (*Low-Density Parity-Check*):** matrice sparsa di parità risolta iterativamente dal decodificatore vicino ai limiti teorici di Shannon. Usati in **Ethernet ad alta velocità e Wi-Fi moderno**.

---

## Sintesi delle Lezioni 27–29

- Il livello **Data Link** incapsula i datagrammi in **frame** lungo il singolo salto fisico tramite i **controller NIC** (hardware CRC + MAC + DMA) e i **driver**.
- **4 tecniche di framing:** *Byte Count* (fragile), *Byte Stuffing* (`ESC`, max 100% overhead), *Bit Stuffing* (`01111110` e `0` dopo cinque `1`, max 20% overhead), *Violazioni di codifica fisica* (es. `4B/5B`).
- **Rilevazione errori:** Parità 1D ($L=2$, debole ai burst), Parità 2D (corregge 1 errore, rileva 2 errori e resiste a burst fino a $n$), Checksum (software veloce per TCP/UDP), **CRC polinomiale su $\mathbb{F}_2[x]$** (hardware sulla NIC, rileva **100% dei burst** fino a $L \le r$).
- **Codici di Hamming e FEC:** distanza minima $L$ e trade-off $L \ge c + d + 1$; costruzione della **sindrome** binaria per localizzare l'errore singolo.
