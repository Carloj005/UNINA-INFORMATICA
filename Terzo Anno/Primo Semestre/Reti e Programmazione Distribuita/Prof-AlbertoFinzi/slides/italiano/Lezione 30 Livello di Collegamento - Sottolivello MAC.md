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
## Lezione 30: Il Livello di Collegamento — Il Sottolivello MAC e l'Accesso Multiplo

Università degli Studi di Napoli Federico II
*(Traduzione in italiano delle slide del Prof. Alberto Finzi)*

---

## Tipologie di Collegamento, Collisioni e Problema MAC

- Due architetture principali di collegamento:
  - **Point-to-point:** canale dedicato fra due soli nodi (es. PPP, link Ethernet full-duplex diretto verso switch) — nessuna contesa.
  - **Broadcast (mezzo condiviso):** più nodi trasmettono e ricevono sullo stesso canale (es. vecchio bus/hub Ethernet, Wi-Fi, reti satellitari/coassiali).
- **Collisione:** quando due o più nodi trasmettono simultaneamente sul canale condiviso, i segnali si sovrappongono → i frame corrotti vanno scartati, la capacità è sprecata e servono ritrasmissioni.
- **Sottolivello MAC (*Medium Access Control*):** coordina l'accesso per gestire collisioni, garantire equità (*fairness*) e massimizzare l'utilizzo.

---

## Desiderata e Tassonomia dei Protocolli MAC

- Su un canale broadcast di velocità $R\text{ bps}$, un protocollo MAC ideale dovrebbe:
  1. Con **1 solo nodo attivo**, assegnargli l'intera banda $R$.
  2. Con **$M$ nodi attivi**, garantire a ciascuno un throughput medio di $R/M$.
  3. Essere **decentralizzato** (nessun nodo master = nessun *single point of failure*).
  4. Essere **semplice e leggero**.
- **Modello di canale:** $N$ nodi condivisi, tempo continuo oppure suddiviso in slot (*slotted*), presenza di *carrier sensing* (ascolto portante) e rilevamento collisioni (*collision detection*).
- **Tre grandi famiglie:**
  1. **Partizionamento del canale** (*Channel Partitioning*): TDMA, FDMA, CDMA.
  2. **Accesso casuale** (*Random Access*): Pure ALOHA, Slotted ALOHA, CSMA, CSMA/CD, CSMA/CA.
  3. **Accesso a turno** (*Taking Turns*): Polling, Token Passing.

---

## Partizionamento del Canale: TDMA, FDMA e CDMA

| Protocollo | Come divide il canale ($N$ nodi, banda $R$) | Vantaggi | Svantaggi |
| :--- | :--- | :--- | :--- |
| **TDMA** *(Time Division)* | Frame temporali divisi in $N$ *time slot* fissi (uno per nodo). | Zero collisioni; equo ($R/N$ garantito). | Slot inattivi sprecati; nodo solo limitato a **$R/N$**; serve sincronizzazione. |
| **FDMA** *(Frequency Division)* | Spettro diviso in $N$ bande di frequenza dedicate (rate $R/N$). | Zero collisioni; equo; nessuna sincronia temporale. | Bande inattive sprecate; nodo solo limitato a **$R/N$**; servono *guard band*. |
| **CDMA** *(Code Division)* | Tutti trasmettono simultaneamente usando **codici ortogonali** (*spreading code* in $k$ chip). | Nessuna collisione; anti-jamming (militare, 3G). | Complesso da implementare; scala male al crescere di $N$. |

- Nel **CDMA**, ogni bit ($+1$ o $-1$) viene moltiplicato per il codice a $k$ chip del nodo; i segnali si sommano sul mezzo wireless e il ricevitore isola un nodo annullando gli altri grazie all'ortogonalità dei codici.

---

## Protocolli ad Accesso Casuale: Pure ALOHA

- Sviluppato all'Università delle Hawaii (anni '70) per terminali radio distribuiti.
- **Funzionamento:** ogni nodo trasmette un frame **immediatamente** quando è pronto, senza ascoltare il canale né sincronizzarsi. Se non riceve l'**ACK** entro il timeout, attende un tempo casuale (*random backoff*) e ritrasmette.
- **Periodo vulnerabile:** se ogni frame dura $T = F/R$, il frame iniziato al tempo $t$ collide con qualsiasi trasmissione iniziata in $(t - T,\, t)$ oppure in $(t,\, t + T)$:
$$\text{Periodo vulnerabile (Pure ALOHA)} = 2T$$
- **Analisi di Poisson** (carico offerto $G = \lambda T$ tentativi medi per tempo $T$):
  $$P(X=k) = \frac{G^k}{k!} e^{-G} \implies P_{\text{success}} = P(X=0\text{ in }2T) = e^{-2G}$$
  $$S = G \cdot P_{\text{success}} = G e^{-2G} \implies \text{Massimo a } G = 0.5:\quad S_{\max} = \frac{1}{2e} \approx \mathbf{18.4\%}$$

---

## Slotted ALOHA

- **Modifica chiave:** il tempo è diviso in **slot sincroni di durata $T$**; i nodi possono iniziare a trasmettere **solo all'inizio di uno slot**. Se due frame collidono nello stesso slot, ciascun nodo ritenta negli slot successivi con probabilità $p$ finché non riesce.
- Eliminando le sovrapposizioni parziali, il periodo vulnerabile si dimezza a **$T$**:
$$S = G e^{-G} \implies \text{Massimo a } G = 1:\quad S_{\max} = \frac{1}{e} \approx \mathbf{36.8\%}$$
- Al punto di picco ($G = 1$):
  - **Slot vuoti ($X=0$):** $e^{-1} \approx \mathbf{36.8\%}$
  - **Slot di successo ($X=1$):** $1 \cdot e^{-1} \approx \mathbf{36.8\%}$
  - **Slot in collisione ($X \ge 2$):** $1 - 2e^{-1} \approx \mathbf{26.4\%}$
- *Costo:* richiede **sincronizzazione oraria** globale tra tutti i nodi (beacon periodici, compensazione drift).

---

## CSMA (*Carrier Sense Multiple Access*) e Varianti

- **Carrier Sensing (CS):** *"Ascolta prima di parlare"* — se il canale è occupato, rimanda la trasmissione.
- **Perché in CSMA avvengono comunque collisioni?** Per il **ritardo di propagazione** $\tau_{BD}$: $B$ inizia a $t_0$ quando il canale è libero, ma prima che il segnale arrivi a $D$ ($t_1$), $D$ sente il canale localmente libero e trasmette! Condizione di collisione: $0 \le t_1 - t_0 < \tau_{BD}$.

| Politica CSMA | Comportamento a canale occupato / libero | Vantaggio / Svantaggio |
| :--- | :--- | :--- |
| **1-persistent** | Ascolta continuamente; trasmette subito appena libero (usato in Ethernet). | Tempo d'attesa minimo / molte collisioni se più nodi attendono. |
| **Non-persistent** | Attende un tempo casuale prima di riascoltare. | Meno collisioni / canale lasciato inutilmente inattivo. |
| **$p$-persistent** | Su canale libero trasmette con prob. $p$, attende lo slot successivo con $1-p$. | Compromesso attesa-collisioni / richiede slot sincroni e scelta di $p$. |

---

## CSMA/CD (*Collision Detection*)

- **Collision Detection (CD):** a differenza del CSMA puro (dove l'errore si scopre solo per assenza di ACK), in **CSMA/CD** la scheda di rete (NIC) monitora il segnale **mentre trasmette**: appena rileva un'anomalia da collisione, **interrompe subito** e invia un **jam signal**.
  - Facile su cavo condiviso, **impraticabile su wireless** perché il segnale emesso sovrasta localmente quelli in arrivo.
- **Algoritmo sulla NIC (completamente autonomo dai livelli superiori):**
  1. Prepara il frame nel buffer della NIC.
  2. Attendi che il canale sia libero (*carrier sense*), poi trasmetti monitorando il mezzo.
  3. **Nessuna collisione:** trasmissione completata!
  4. **Collisione rilevata:** abortisci, invia *jam signal*, esegui **Binary Exponential Backoff (BEB)** e torna al passo 2.

---

## Binary Exponential Backoff (BEB) e Tempo Minimo di Frame

- **BEB:** dopo $n$ collisioni sullo stesso frame, si sorteggia uniformemente $K \in \{0, 1, \dots, 2^{\min(n, 10)} - 1\}$ e si attende $T_{\text{backoff}} = K \cdot T_{\text{slot}}$.
  - In Ethernet classica a $10\text{ Mbps}$: $T_{\text{bit}} = 100\text{ ns}$, $T_{\text{slot}} = 512\text{ bit time} = 51.2\ \mu\text{s}$ ($n=1 \to 0\text{–}51.2\ \mu\text{s}$; $n=2 \to 0\text{–}153.6\ \mu\text{s}$; $n=3 \to 0\text{–}358.4\ \mu\text{s}$; $n=10 \to 0\text{–}52.38\text{ ms}$).
- **Condizione di rilevabilità della collisione:**
  - Sia $\tau$ il massimo ritardo di propagazione unidirezionale ($A$ trasmette a $t=0$; nel caso peggiore $B$ trasmette a $t = \tau - \varepsilon$, $B$ collide a $\tau$, il segnale torna ad $A$ a **$2\tau$**).
  - Se $T_{\text{frame}} < 2\tau$, $A$ termina prima che arrivi il segnale di collisione e crede che il frame sia salvo! Serve dunque:
$$T_{\text{frame}} = \frac{L}{R} \ge 2\tau \implies L_{\min} \ge 2\tau R$$
  - Nella classica **10BASE5** ($2500\text{ m}$, max 4 ripetitori, $2\tau \approx 50\ \mu\text{s}$, $R=10\text{ Mbps}$): $L_{\min} \ge 500\text{ bit} \implies$ standard **Ethernet `512 bit` = `64 byte`** (con *padding* se più corto — mantenuto per retrocompatibilità anche in Ethernet switched full-duplex!).

---

## Efficienza di CSMA/CD ed Ethernet Moderna

- Indicando con $d_{\text{prop}}$ il massimo ritardo di propagazione e $d_{\text{trans}}$ il tempo di trasmissione di un frame di taglia massima ($T_{\text{contention}} \approx 5.436\, d_{\text{prop}}$):
$$\text{Efficienza CSMA/CD} \approx \frac{1}{1 + 5\, \dfrac{d_{\text{prop}}}{d_{\text{trans}}}}$$
- L'efficienza cresce al diminuire del rapporto $d_{\text{prop}} / d_{\text{trans}}$ ($d_{\text{prop}} \to 0$ o frame molto grandi $d_{\text{trans}} \to \infty$).
- **Da Ethernet tradizionale a Ethernet moderna:** oggi ogni host è collegato a uno **switch** tramite un link **point-to-point full-duplex** (invio e ricezione simultanei senza mezzo condiviso). Le collisioni spariscono e **CSMA/CD non è più necessario**.

---

## Protocolli a Turno (*Taking-Turns*) e Reti Via Cavo (DOCSIS)

| Protocollo | Meccanismo | Vantaggi | Svantaggi |
| :--- | :--- | :--- | :--- |
| **Polling** *(es. Bluetooth Classic BR/EDR)* | Un nodo **master** interpella a turno gli altri invitandoli a inviare fino a un limite di frame. | Zero collisioni; banda non sprecata su nodi inattivi. | Overhead di polling; ritardo d'attesa; **single point of failure** sul master. |
| **Token Passing** *(anello logico)* | Un frame speciale (**token**) circola ordinatamente: trasmette solo chi lo detiene. | Zero collisioni; **decentralizzato**; ritardo massimo limitato. | Overhead e ritardo del token; **perdita del token** / guasto nodo blocca l'anello. |

- **DOCSIS (Cable Access Networks):** combina **tutte e tre** le famiglie MAC tra modem via cavo e *CMTS*:
  - **FDM** (*Channel Partitioning*) per separare canali *downstream* (solo CMTS) e *upstream*.
  - **Random Access** nella fase di *richiesta* slot (in *contention mini-slot* con backoff esponenziale).
  - **Taking-Turns** per la *trasmissione dati* effettiva in mini-slot schedulati senza collisioni dal CMTS.

---

## Wireless LAN: Limiti del Carrier Sensing e MACA

- Nel wireless il **Carrier Sensing vede il canale al mittente**, ma le **collisioni accadono al ricevente**:
  - **Terminale nascosto (*Hidden Terminal*):** $A$ e $C$ sono nel raggio di $B$, ma non si sentono tra loro. Entrambi vedono il canale libero e trasmettono a $B \implies$ **collisione non rilevata presso $B$**.
  - **Terminale esposto (*Exposed Terminal*):** $B$ trasmette ad $A$; $C$ vuole trasmettere a $D$ (fuori interferenza da $A$), ma sente $B$ e **attende inutilmente** riducendo l'utilizzo del canale.
- **MACA (*Multiple Access with Collision Avoidance*) — Handshake RTS/CTS:**
  1. Il mittente invia **RTS (*Request to Send*)** con durata prevista del frame; chi lo ascolta attende solo il completamento dell'handshake (sbloccando poi il terminale esposto!).
  2. Il destinatario risponde **CTS (*Clear to Send*)**; chi sente il CTS resta silenzioso per tutta la durata della trasmissione dati (protegge dai terminali nascosti!).
  - *Limite:* RTS/CTS possono comunque collidere tra loro, ma essendo cortissimi riducono drasticamente il costo della collisione.

---

## IEEE 802.11 Wi-Fi: CSMA/CA

- Poiché in radiofrequenza le schede non possono trasmettere e rilevare collisioni sullo stesso canale contemporaneamente, **Wi-Fi (IEEE 802.11)** adotta **CSMA/CA (*Collision Avoidance*)**:
  - **Carrier Sensing:** ascolta il mezzo prima di trasmettere (fisico + virtuale).
  - **Random Backoff:** riduce la probabilità che due stazioni trasmettano nello stesso istante appena il canale si libera.
  - **RTS/CTS opzionale:** ispirato a MACA, prenota il canale mitigando il problema del *hidden terminal* per frame grandi.
  - **ACK espliciti:** ogni frame unicast ricevuto correttamente richiede un ACK; l'assenza di ACK fa scattare la ritrasmissione locale.

> *In breve:* CSMA/CD (Ethernet cablata condivisa) rileva e **interrompe** collisioni in corso; CSMA/CA (Wi-Fi) tenta di **evitarle** a priori e conferma tramite ACK.

---

## Sintesi della Lezione 30

- **Mezzo condiviso (MAC):** evitare collisioni, garantire equità ($R/M$) e massima efficienza ($R$ con 1 nodo attivo).
- **Partizionamento:** TDMA (slot orari), FDMA (bande), CDMA (codici ortogonali).
- **Accesso casuale:** Pure ALOHA ($2T \implies 18.4\%$), Slotted ALOHA ($T \implies 36.8\%$), CSMA (limiti dovuti a $\tau_{\text{prop}}$; *1-persistent / non-persistent / p-persistent*), **CSMA/CD** (BEB con $\min(n, 10)$, $L_{\min} \ge 2\tau R \implies 64\text{ B}$ Ethernet, efficienza $1/(1+5\, d_{\text{prop}}/d_{\text{trans}})$).
- **A turno & Ibridi:** Polling, Token Passing, **DOCSIS** (FDM + Contesa + Schedulazione).
- **Wireless:** problemi di *Hidden/Exposed Terminal*, handshake **RTS/CTS (MACA)** e **CSMA/CA con ACK** in IEEE 802.11.
