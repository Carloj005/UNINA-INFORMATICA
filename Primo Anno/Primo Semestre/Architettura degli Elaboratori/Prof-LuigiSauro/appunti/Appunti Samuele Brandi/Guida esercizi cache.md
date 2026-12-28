# Svolgimento Esercizi seconda parte scritto

## Es Tipologia 1: Considerata una memoria cache set associativa da x parole, suddivisa in y blocchi da z locazioni, in cui si sceglie di avere q blocchi per insieme. Sia data la parola p, in quale insieme della cache sarà essa inserita e con quale etichetta?

#### Passo 1: Lunghezza dell'indirizzo e byte offset
Lo svolgimento è lineare e meccanico.
Prima di tutto verifica:
- **Coerenza dei dati:** $y \cdot z = x$.
- **Lunghezza dell'indirizzo ($N$):** si ottiene facendo $4 \times (\text{numero di cifre esadecimali di } p)$, ottenendo generalmente un indirizzo da 32 bit (8 cifre esadecimali).
- **Byte offset ($B$):** se la memoria è **indirizzata al byte** con parole da 32 bit (4 byte, tipicamente indirizzi che finiscono per `0`, `4`, `8`, `C`), vanno riservati e scartati gli ultimi **2 bit a destra** ($\log_2(4) = 2$ bit). In generale si scartano $\log_2(W)$ bit per parole da $W$ byte.
  *(Nota: non scartare nulla, quindi $B = 0$, se la memoria è indirizzata alla parola oppure se $z$ è già espresso in byte.)*

#### Passo 2: Lunghezza in bit dei campi
- **Byte Offset ($B$):** $2$ bit *(oppure $0$ nei casi sopra)*
- **Word Offset ($O$):** $\log_2(z)$ bit *(locazioni per blocco)*
- **Index ($I$):** $\log_2(y / q)$ bit *(blocchi totali / blocchi per insieme; se $q = 1$ è a corrispondenza diretta, se $q = y$ è completamente associativa e l'index scompare)*
- **Tag ($T$):** tutto ciò che avanza a sinistra:
  $$T = N - B - O - I$$

*(Verifica rapida: la somma $T + I + O + B$ deve fare esattamente $N$.)*

#### Passo 3: Conversione, taglio e lettura
1. Converti l'indirizzo `p` da esadecimale a binario, **cifra per cifra** (`0`–`F`, sempre esattamente 4 bit per cifra, inclusi gli zeri iniziali). Riconta i bit ottenuti per verificare che siano esattamente $N$.
2. Taglia la stringa binaria **da destra verso sinistra**: stacca prima i $B$ bit del **Byte Offset** (troncati), poi gli $O$ bit del **Word Offset**, poi gli $I$ bit dell'**Index**, e infine isola tutti i $T$ bit rimasti a sinistra come **Tag**.
3. Converti l'**Index** in decimale (controllando che sia compreso tra $0$ e $(y/q) - 1$) e trascrivi il **Tag** in binario o in esadecimale (in hex raggruppa i bit a 4 a 4 partendo da destra).

#### Controllo rapido (divisioni intere)
Convertito `p` in decimale (con $W = 4$ se si tolgono 2 bit, oppure $W = 1$ se $B = 0$) e posto $S = y / q$:
- $\text{parola} = \lfloor p / W \rfloor$
- $\text{blocco} = \lfloor \text{parola} / z \rfloor$
- $\text{Index} = \text{blocco} \bmod S$ *(resto)*
- $\text{Tag} = \lfloor \text{blocco} / S \rfloor$ *(quoziente)*

---

## Es Tipologia 2: Si ipotizzi che il d% delle istruzioni in un programma effettui un'operazione di scrittura o di lettura in RAM, e che l'hit-rate della cache sia del h_i% per le istruzioni e del h_d% per l'accesso in lettura o scrittura dei dati. Si supponga che, in cicli di clock, un accesso diretto in memoria costi x, uno in cache costi y e infine un accesso sia in cache che in memoria costi z. Quale sarebbe il guadagno utilizzando la cache?

#### Passo 1: Accessi totali e costo senza cache
Si ragiona su **100 istruzioni**. Gli **accessi totali in memoria** sono $100 + d$ ($100$ per il fetch delle istruzioni + $d$ per le operazioni di lettura/scrittura dati).

$$T_{\text{senza}} = (100 + d) \cdot x$$

#### Passo 2: Costo totale con cache
Calcola separatamente istruzioni e dati, ricordando che $\text{miss-rate} = (100 - \text{hit-rate})\%$:

- **Istruzioni** (su $100$ accessi):
  $$T_{\text{istruzioni}} = h_i \cdot y + (100 - h_i) \cdot z$$
- **Dati R/W** (su $d$ accessi):
  $$T_{\text{dati}} = \left(\frac{h_d}{100} \cdot d\right) \cdot y + \left(\frac{100 - h_d}{100} \cdot d\right) \cdot z$$
  *(Forma compatta più comoda alla calcolatrice: $T_{\text{dati}} = \frac{d}{100} \cdot \bigl[h_d \cdot y + (100 - h_d) \cdot z\bigr]$.)*
- **Totale con cache:**
  $$T_{\text{con}} = T_{\text{istruzioni}} + T_{\text{dati}}$$

*(Promemoria: verifica sempre che $z$ indichi il costo complessivo cache + RAM — tipicamente $z > x$. Se il testo parlasse invece di una penalità aggiuntiva oltre al ciclo in cache, il costo di un miss sarebbe $y + z$.)*

#### Passo 3: Guadagno G
$$G = \frac{T_{\text{senza}}}{T_{\text{con}}} = \frac{\text{Costo totale (istruzioni + dati) senza cache}}{\text{Costo totale (istruzioni + dati) con cache}}$$

*(Controllo di buon senso: $G$ deve essere sempre compreso tra $1$ e $x / y$.)*
