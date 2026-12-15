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
## Lezioni 24–26: Il Livello di Rete — Il Piano di Controllo, Routing, OSPF, BGP e VPN

Università degli Studi di Napoli Federico II
*(Traduzione in italiano delle slide del Prof. Alberto Finzi)*

---

## Introduzione al Routing e al Piano di Controllo

- Alla ricezione di un pacchetto, un router può eseguire **3 azioni**:
  1. Inoltrare (*forwarding*) il pacchetto così com'è a un vicino idoneo.
  2. Inoltrare un pacchetto modificato/sostituito (frammentazione, NAT/*masquerading*, ecc.).
  3. Scartare (*drop*) il pacchetto (es. TTL scaduto).
- Le **tabelle di inoltro** (*forwarding table*) associano l'interfaccia d'uscita all'IP di destinazione tramite **longest prefix matching**.
- Il **piano di controllo** (*control plane*) costruisce e mantiene tali tabelle con due approcci:
  - **Piano di controllo distribuito:** gli algoritmi di routing girano sui singoli router, che scambiano informazioni per calcolare le tabelle locali.
  - **Piano di controllo centralizzato:** un controller logicamente centralizzato calcola e distribuisce le regole ai router.
- **Obiettivo del routing:** trovare "buoni" cammini (costo minimo + vincoli di policy) tra mittenti e destinatari.

---

## Flooding (Inondazione)

- Approccio più semplice: ogni router inoltra ogni pacchetto in ingresso su **tutti i collegamenti** eccetto quello da cui è arrivato.
- **Caratteristiche:**
  - Esplora **tutti i cammini** (incluso quello ottimo): se esiste un percorso, il pacchetto viene consegnato.
  - I pacchetti senza meta vengono scartati al raggiungimento dell'*hop limit* (TTL).
  - Estremamente **robusto** grazie alla ridondanza (se alcuni router sono offline, i cammini alternativi vengono comunque percorsi).
- **Applicazioni e limiti:**
  - Utile quando serve ridondanza (broadcast, scenari militari, diffusione LSA nel Link-State).
  - Impraticabile per inoltro dati ad alte prestazioni su grandi reti come Internet per l'esplosione del traffico.

---

## Formulazione del Problema di Routing

- La rete è modellata come un grafo non orientato pesato $G = (N, E)$:
  - $N$: insieme dei nodi (router).
  - $E$: insieme degli archi (collegamenti fisici).
- Funzione di costo $c(x, y)$ (lunghezza fisica, inverso della banda, costo economico):
  - Se $(x,y) \in E$: $c(x,y) = c(y,x)$ rappresenta il costo del collegamento.
  - Se $(x,y) \notin E$: $c(x,y) = \infty$.
- Un **cammino** è una sequenza $\pi = (x_1, x_2, \dots, x_p)$ con $(x_i, x_{i+1}) \in E$ e costo totale:
$$c(\pi) = \sum_{i=1}^{p-1} c(x_i, x_{i+1})$$
- **Cammino a costo minimo (*least-cost path*):** cammino tra $u$ e $z$ che minimizza $c(\pi)$ (coincide con *shortest path* se tutti i costi sono uguali).

---

## Grafo di Esempio e Tassonomia degli Algoritmi

```
       v ---3--- w
      /|         |\ 5
   2 / |         | \
    u  |2  /3--  |1 z
   1 \ |  /      | /
      \| /       |/ 2
       x ---1--- y      (arco curvo aggiuntivo u-w di costo 5)
```

- Un algoritmo di routing **converge** quando calcola i cammini ottimi per tutte le coppie di nodi.
- Due grandi famiglie su reti di calcolatori:
  - **Globali (*Link-State*):** ogni nodo dispone dell'intera topologia e dei costi di tutti i collegamenti prima di calcolare i percorsi (*globale* = mappa completa disponibile su ciascun router).
  - **Decentralizzati (*Distance-Vector*):** ogni nodo conosce inizialmente solo i costi dei propri collegamenti diretti e apprende il resto scambiando stime iterative con i vicini.

---

## Algoritmo Distance-Vector (DV)

- Approccio decentralizzato basato sull'algoritmo di **Bellman-Ford**.
- Ogni nodo mantiene un vettore delle stime di costo minimo verso tutte le destinazioni della rete.
- **Proprietà fondamentali:**
  - **Distribuito:** ogni nodo riceve stime dai soli vicini diretti, ricalcola e reinvia loro i risultati.
  - **Iterativo:** lo scambio prosegue finché non ci sono più aggiornamenti — **auto-terminante** (nessun segnale di fine esplicito).
  - **Asincrono:** i router non operano in modo sincrono; ciascuno agisce all'arrivo di messaggi o variazioni locali.

---

## L'Equazione di Bellman-Ford

- Sia $d_x(y)$ il costo del cammino minimo da $x$ a $y$ e $c(x, v)$ il costo del link diretto tra $x$ e il vicino $v \in N(x)$.
- Per ogni $x \neq y$ (con $d_x(x) = 0$):
$$d_x(y) = \min_{v \in N(x)} \{ c(x, v) + d_v(y) \}$$
- **Idea chiave:** qualunque cammino da $x$ a $y$ passa inizialmente da un vicino $v$. Scegliendo $v$, il costo migliore è $c(x, v) + d_v(y)$.
- **Prossimo salto (*next hop*):**
$$v^* = \arg\min_{v \in N(x)} \{ c(x, v) + d_v(y) \}$$
- **Esempio dal grafo** (da $u$ a $z$): vicini di $u$ sono $x$ ($c=1, d_x(z)=3$), $v$ ($c=2, d_v(z)=5$), $w$ ($c=5, d_w(z)=3$):
  $$d_u(z) = \min\{1+3,\, 2+5,\, 5+3\} = \min\{4, 7, 8\} = 4 \implies \text{next hop } x \quad (u \to x \to y \to z)$$

---

## Dalle Distanze Reali alle Stime (Vettore delle Distanze)

- Inizialmente un nodo **non conosce** le distanze minime effettive $d_v(y)$ dei vicini.
- Ogni nodo $x$ mantiene invece una stima corrente $D_x(y)$:
$$D_x = [D_x(y) : y \in V]$$
- Ogni nodo $x$ conserva localmente:
  - Il costo $c(x, v)$ di ciascun collegamento diretto verso $v \in N(x)$.
  - Il proprio vettore delle distanze $D_x$.
  - L'ultimo vettore $D_v$ ricevuto da ciascun vicino $v$.
- **All'avvio:** ogni nodo conosce solo i costi diretti ($D_x(v) = c(x, v)$ per $v \in N(x)$, $\infty$ altrove) e invia il proprio $D_x$ iniziale ai vicini.

---

## Aggiornamento delle Stime nel Distance-Vector

Quando un nodo $x$ riceve un nuovo vettore $D_v$ da un vicino $v$ (o cambia un costo locale $c(x, v)$):

1. **Memorizzazione:** sostituisce la copia locale $D_v$ con quella appena ricevuta.
2. **Ricalcolo locale:** per ogni destinazione $y \neq x$:
$$D_x(y) \leftarrow \min_{v \in N(x)} \{ c(x, v) + D_v(y) \}$$
3. **Propagazione:** se almeno una voce di $D_x$ è cambiata, invia il vettore aggiornato $D_x$ a tutti i vicini.

In condizioni stabili e con messaggi affidabili, le stime convergono alle distanze minime effettive ($D_x(y) \to d_x(y)$).

---

## Pseudocodice dell'Algoritmo Distance-Vector

```text
Inizializzazione al nodo x:
  Dx(x) = 0
  for each node v != x:
    if v is a neighbor of x: Dx(v) = c(x, v)
    else:                    Dx(v) = inf
  for each neighbor w and destination y: Dw(y) = inf
  send initial Dx(.) to all neighbors

Ciclo principale:
  repeat forever:
    wait until (cost c(x,v) changes) OR (Dv received from neighbor v)
    update local info
    for each destination y != x:
      Dx(y) = min_v { c(x, v) + Dv(y) }
    if Dx has changed for any destination y:
      send Dx(.) to all neighbors
```

- Complessità temporale al peggio per ricalcolo dei link: quadratica.
- **Pro:** asincrono; genera traffico ridotto e locale (solo ai vicini e solo se cambiano i percorsi minimi).
- **Contro:** convergenza lenta su peggioramenti dei costi; fenomeno del **count-to-infinity**.

---

## Il Problema del Count-to-Infinity

- Perché accade: $D_x(y)$ dipende direttamente da $D_v(y)$, ma il vettore non dice **quali nodi** compongano il cammino scelto dal vicino (*dipendenza circolare*).
- **Esempio:** triangolo $x$–$y$–$z$ con $c(x,y)=4$, $c(y,z)=1$, $c(x,z)=50$. Inizialmente: $D_y(x)=4$, $D_z(x)=5$.
- Se $c(x, y)$ sale improvvisamente da `4` a `60`:
  1. $y$ rileva il guasto/costo 60, legge il vecchio $D_z(x)=5$ e calcola $D_y(x) = \min\{60, 1+5\} = 6$ (sceglie $z$ come next hop!). Invia `6` a $z$.
  2. $z$ riceve `6` da $y$ e ricalcola $D_z(x) = \min\{50, 1+6\} = 7$; reinvia `7` a $y$.
  3. $y$ calcola $D_y(x) = \min\{60, 1+7\} = 8$; $z$ poi `9`, $y$ `10`, … (~44 iterazioni fino a superare `50`!).
- **Regola pratica:** *"Le buone notizie viaggiano veloci, le cattive notizie viaggiano lente."*
  - Se la destinazione diventa irraggiungibile ($c=\infty$), le stime possono crescere all'infinito (**routing loop**).

---

## Poisoned Reverse

- **Idea base:** se il nodo $z$ raggiunge $x$ passando per il vicino $y$, $z$ annuncia a $y$ una distanza **infinita** verso $x$, dicendo: *"Non passare da me per raggiungere $x$."*
- Per ogni destinazione $y$, il nodo $x$ mantiene sia $D_x(y)$ sia il next hop scelto $H_x(y) = \arg\min_{v \in N(x)} \{c(x, v) + D_v(y)\}$.
- Regola di annuncio verso il vicino $v$ (il vettore locale $D_x$ resta invariato):
$$D_x^{\text{adv} \to v}(y) = \begin{cases} \infty & \text{se } H_x(y) = v \\ D_x(y) & \text{altrimenti} \end{cases}$$
- **Sul triangolo precedente** ($c(x,y): 4 \to 60$, prima $D_z^{\text{adv}\to y}(x) = \infty$):
  1. $y$ ricalcola $D_y(x) = \min\{60, 1+\infty\} = 60$ e lo annuncia a $z$.
  2. $z$ ricalcola $D_z(x) = \min\{50, 1+60\} = 50$ (non usa più $y$, quindi annuncia $50$ a $y$).
  3. $y$ ricalcola $D_y(x) = \min\{60, 1+50\} = 51$ (e annuncia $\infty$ a $z$). Loop evitato in 3 passi!
- **Limite:** elimina i loop a **2 nodi**, ma **non previene** loop che coinvolgono **3 o più nodi**.

---

## Algoritmo Link-State (LS)

- **Idea base:** ogni nodo acquisisce una **visione globale** dell'intera topologia (tutti i nodi, i collegamenti e i rispettivi costi).
- Ogni router esegue **4 operazioni fondamentali**:
  1. **Neighbor discovery:** identifica i vicini diretti scambiando messaggi `HELLO` (verifica connettività bidirezionale e *liveness*).
  2. **Link cost determination:** associa un costo a ciascun collegamento locale (configurato manualmente, derivato dalla banda o misurato).
  3. **Link-state advertisement (LSA):** crea il proprio record $L_u = \{(v, c(u, v)) : v \in N(u)\}$ contenente i soli costi dei link diretti.
  4. **Link-state flooding:** diffonde il record in tutta la rete così che ogni router costruisca il **Link-State Database (LSDB)**.
- Ogni nodo esegue poi localmente l'algoritmo di **Dijkstra** con se stesso come sorgente → nessun calcolo dipende da stime altrui → **nessun count-to-infinity**.

---

## Link-State Flooding Controllato e Complessità

- Un messaggio LSA contiene 4 campi chiave:

| Campo | Scopo |
| --- | --- |
| **Originator ID** | Identifica il router che ha generato l'LSA |
| **Sequence Number** | Identifica la versione dell'annuncio |
| **Link-State Record** | Elenco dei vicini diretti e costi dei collegamenti |
| **Age** | Consente la scadenza delle informazioni obsolete |

- Alla ricezione di un LSA, il router confronta il *sequence number*:
  - **Più recente:** salva nell'LSDB e inoltra ai vicini appropriati.
  - **Duplicato / più vecchio:** ignora e non ripropaga (evita circolazione infinita).
- **Complessità di comunicazione:** un LSA attraversa al più $O(|E|)$ archi; con $|N|$ sorgenti si generano $O(|N|\cdot|E|)$ messaggi.
- **Tempo di convergenza:** proporzionale al diametro $D$ della rete ($D$ round di propagazione sincrona).

---

## Algoritmo di Dijkstra: Notazione e Pseudocodice

- Dato il grafo $G=(N, E, c)$ con costi non negativi e la sorgente $u$, si mantengono:
  - $N'$: insieme dei nodi di cui è già nota la distanza minima definitiva ($D(v) = d_u(v)$).
  - $D(v)$: stima corrente del costo minimo da $u$ a $v$; $p(v)$: predecessore lungo il cammino.

```text
LinkState(u):
  N' = {u}
  for each node v:
    if v is a neighbour of u: D(v) = c(u, v); p(v) = u
    else if v != u:           D(v) = inf
    else:                     D(v) = 0

  repeat:
    find w not in N' with minimum D(w)
    add w to N'
    for each neighbour v of w not in N':
      if D(w) + c(w, v) < D(v):
        D(v) = D(w) + c(w, v); p(v) = w
  until N' == N
```

---

## Traccia dell'Algoritmo di Dijkstra e Complessità

Sul grafo di esempio con sorgente $u$:

| Step | $N'$ | $D(v), p(v)$ | $D(w), p(w)$ | $D(x), p(x)$ | $D(y), p(y)$ | $D(z), p(z)$ |
| :---: | :--- | :---: | :---: | :---: | :---: | :---: |
| **0** | $u$ | $2, u$ | $5, u$ | **$1, u$** | $\infty$ | $\infty$ |
| **1** | $ux$ | **$2, u$** | $4, x$ | — | $2, x$ | $\infty$ |
| **2** | $uxy$ | $2, u$ | **$3, y$** | — | — | $4, y$ |
| **3** | $uxyv$ | — | $3, y$ | — | — | $4, y$ |
| **4** | $uxyvw$ | — | — | — | — | **$4, y$** |
| **5** | $uxyvwz$ | — | — | — | — | — |

- Risalendo i predecessori $p(\cdot)$ si costruisce lo **shortest-path tree** radicato in $u$ ($z \leftarrow y \leftarrow x \leftarrow u$).
- **Complessità computazionale:** ricerca lineare $O(|N|^2)$ ($n(n+1)/2$ confronti); con **heap binario** scende a $O((|N|+|E|)\log|N|)$.

---

## Costi Dipendenti dal Traffico e Confronto DV vs LS

- **Instabilità da traffico:** se $c(x,y)$ dipende dal carico istantaneo, tutto il traffico si sposta sul percorso meno carico, che diventa il più congestionato, innescando **oscillazioni persistenti** (sia in LS che in DV). I protocolli reali evitano metriche istantanee sul carico e usano smussamento/isteresi.

| Aspetto | Distance Vector (DV) | Link State (LS) |
| :--- | :--- | :--- |
| **Conoscenza nodo** | Link diretti + vettori dei vicini | Intera topologia del grafo |
| **Comunicazione** | Solo con i vicini diretti | Broadcast (flooding) a tutti i nodi |
| **Messaggio inviato** | Stime verso tutte le destinazioni | Solo costi dei propri link diretti |
| **Traffico messaggi** | Solo al variare di un percorso ottimo | $O(\|N\|\cdot\|E\|)$ ad ogni variazione |
| **Convergenza** | Lenta, possibili loop temporanei | $O(\|N\|^2)$ dopo aver ricevuto la mappa |
| **Robustezza** | Un errore di stima si diffonde ad altri | Errore confinato ai link del nodo guasto |

*Entrambi sono usati in Internet tramite il routing gerarchico.*

---

## Routing Gerarchico e Autonomous Systems (AS)

- Perché LS o DV puri non bastano per l'intera Internet?
  1. **Scala:** centinaia di milioni di nodi/router renderebbero tabelle, flooding o convergenza impossibili.
  2. **Autonomia amministrativa:** ogni ISP vuole scegliere liberamente il proprio algoritmo interno senza esporre la topologia privata.
- **Soluzione:** organizzare Internet in **Autonomous Systems (AS)**, ciascuno identificato da un **ASN** univoco globale assegnato dai registri regionali (es. `AS3269` TIM, `AS12874` Fastweb, `AS6762` Sparkle, `AS137` GARR, `AS15169` Google, `AS32934` Meta, `AS13335` Cloudflare).
  - Nel novembre 2026 (*BGPVerse* / dati RIPE NCC): ~88.000 AS nel mondo (~1.100 in Italia).
- **Routing a due livelli:**
  - **Intra-AS:** protocolli interni gestiti autonomamente (es. **OSPF**).
  - **Inter-AS:** protocollo comune tra sistemi autonomi (**BGP**).

---

## OSPF — Routing Intra-AS

- **OSPF (*Open Shortest Path First*):** protocollo intra-AS Link-State aperto basato su **Dijkstra**.
- **Caratteristiche tecniche:**
  - I costi dei link sono fissati dall'amministratore (unitari = *min-hop*; inverso della banda = preferenza link veloci).
  - **Discovery:** messaggi periodici `HELLO` monitorano i vicini.
  - **Flooding:** gli LSA sono propagati su variazione topologica e comunque **rinfrescati ogni 30 minuti**.
  - **Trasporto:** gira **direttamente sopra IP (`Protocol = 89`)**, implementando in proprio il flooding affidabile (senza TCP né UDP).
  - **ECMP (*Equal-Cost Multi-Path*):** può distribuire traffico su più percorsi di costo minimo equivalente.
  - **Autenticazione:** protegge gli scambi di routing da messaggi non autorizzati.

---

## OSPF Gerarchico (Aree e ABR)

- Anche un singolo AS può essere troppo grande per un'unica LSDB: OSPF introduce una **gerarchia in Aree**.
  - **Area 0 (Backbone):** connette le altre aree tramite **Area Border Router (ABR)**; il traffico inter-area attraversa il backbone.
  - **Scalabilità:** LSDB più piccole, meno flooding, grafi più piccoli per Dijkstra.
- **Scelta dell'ABR verso altre aree** (problema: l'ABR più vicino non è sempre l'ottimo totale):
  - *Esempio:* ABR 1 ha costo interno `3` e costo esterno annunciato `12` (**totale 15**); ABR 2 ha costo interno `7` e costo esterno `5` (**totale 12**, migliore!).
- **Meccanismo ibrido:**
  - *Intra-area (Link-State):* **Type 1 (Router LSA)** e **Type 2 (Network LSA)** descrivono la topologia locale dettagliata per Dijkstra.
  - *Inter-area (stile Distance-Vector):* gli ABR generano **Type 3 (Summary LSA)** con i prefissi remoti e le relative distanze aggregate.

---

## BGP — Routing Inter-AS e Path Vector

- **BGP (*Border Gateway Protocol*):** unico protocollo standard di routing inter-AS in Internet.
- Approccio **Path Vector:** anziché scambiare una sola metrica numerica globale (inesistente tra ISP diversi), annuncia la sequenza di AS attraversati (**AS-PATH**) insieme a prefisso e altri attributi.
- **Decisioni basate su policy:** l'obiettivo non è sempre il percorso più breve, ma quello conforme a politiche commerciali e amministrative.
- **Attributi fondamentali di una rotta BGP:**
  - `AS-PATH`: lista degli ASN verso il prefisso di destinazione (rileva loop scartando annunci che già contengono il proprio ASN, e supporta le policy).
  - `NEXT-HOP`: indirizzo IP del router di prossimo salto associato alla rotta (identifica dove inviare il traffico, distinto concettualmente dal percorso inter-AS).

---

## eBGP, iBGP e Attributo `NEXT-HOP`

- BGP è eseguito dai router tramite **sessioni TCP persistenti sulla porta 179** (peer configurati manualmente con IP e ASN del vicino, nessun discovery automatico):
  - **eBGP (*External BGP*):** scambia rotte tra router di **AS diversi**. Quando un router annuncia una rotta in eBGP, imposta `NEXT-HOP` al **proprio indirizzo IP** sulla sessione.
  - **iBGP (*Internal BGP*):** diffonde le rotte esterne tra router **dello stesso AS** (anche non direttamente connessi). In iBGP il valore `NEXT-HOP` **viene preservato** invariato.
- **Gestione sessione BGP:**
  - `OPEN` + `KEEPALIVE` periodici per instaurare e mantenere la connessione TCP sempre aperta.
  - Scambio iniziale delle rotte ammissibili secondo le policy, poi `UPDATE` **incrementali** solo su nuovi prefissi, revoche o modifiche di attributi (nessun flooding).

---

## Integrazione BGP + OSPF (Risoluzione Ricorsiva) e Scalabilità iBGP

- Un router interno (`R1` in `AS1`) apprende da **iBGP** che il prefisso `203.0.113.0/24` ha `NEXT-HOP = 192.0.2.2` (router di confine `G2` nell'`AS2`).
- Poiché `192.0.2.2` non è un vicino diretto di `R1`, **OSPF** fornisce il percorso interno verso `192.0.2.0/30` (es. via `R2`): **risoluzione ricorsiva del next-hop** (*BGP sceglie la rotta esterna, OSPF determina come raggiungerla internamente*).
- **Scalabilità di iBGP:**
  - Le rotte apprese da un peer iBGP **non** vengono ripropagate ad altri peer iBGP → servirebbe una **full mesh** da $N(N-1)/2$ connessioni TCP ($N-1$ per router).
  - **Soluzione:** **Route Reflector (RR)**, router designati che possono ri-annunciare rotte iBGP agli altri peer interni.

---

## BGP: Selezione delle Rotte e Politiche di Annuncio

- Se un router conosce più rotte per lo stesso prefisso, applica una sequenza ordinata di criteri (filtrando ad ogni passo le sopravvissute):
  1. **Local Preference:** preferenza amministrativa più alta (scelta puramente basata su policy).
  2. **Shortest `AS-PATH`:** minor numero di AS attraversati.
  3. **Hot Potato Routing:** rotta il cui `NEXT-HOP` ha il **costo OSPF intra-AS minore** ("liberarsi subito" del pacchetto dall'AS).
- **Politiche commerciali di annuncio (*no free transit*):**
  - Se un AS cliente $X$ è connesso a due provider $B$ e $C$, **non ri-annuncia** a $B$ le rotte apprese da $C$, altrimenti diventerebbe un **transito gratuito** tra i suoi due fornitori. Un cammino fisicamente esistente può dunque essere invisibile in BGP.

---

## IP Anycast e Collegare un'Azienda a Internet

- **IP Anycast:** lo stesso indirizzo/prefisso IP viene annunciato in BGP da più server geograficamente distribuiti.
  - Il routing BGP indirizza ogni client verso l'istanza topologicamente più vicina secondo i criteri BGP (es. i **13 Root DNS Server** `a..m`).
  - *Vantaggi:* bilanciamento geografico, alta disponibilità, minore latenza. *Limite:* cambi di rotta durante una connessione TCP attiva possono deviare pacchetti verso un server privo dello stato della connessione.
- **Mettere un'azienda su Internet (4 meccanismi complementari):**
  1. Connessione fisica a un ISP e blocco IP pubblico (es. `/24`) (**indirizzamento**).
  2. Registrazione dominio + server DNS autorevoli (**naming**).
  3. L'ISP annuncia il prefisso aziendale (o aggregato) via BGP (**routing**).
  4. I router popolano le tabelle per consegnare i pacchetti (**forwarding**).

---

## Virtual Private Networks (VPN) e Tunneling

- Una **VPN** crea una rete privata logica sopra una rete pubblica/condivisa (Internet), creando un'architettura **overlay network** (rete logica virtuale) su un'**underlay network** (infrastruttura fisica).
- **Meccanismo chiave — Tunneling:**
  1. Il datagramma IP originale (privato) viene incapsulato (*encapsulation*) — e tipicamente cifrato e autenticato — dentro un altro pacchetto IP pubblico.
  2. I router intermedi inoltrano guardando **solo l'header IP esterno** (non conoscono il tunnel).
  3. L'endpoint destinatario decapsula, verifica/decifra e inoltra il pacchetto interno originale.

| Tecnologia VPN | Campo `Protocol` IP esterno | Porta destinazione tipica |
| :--- | :--- | :--- |
| **IPsec (ESP)** | `50` (*Encapsulating Security Payload*) | — *(nessuna)* |
| **WireGuard** | `17` (UDP) | `51820` |
| **OpenVPN** | `17` (UDP) o `6` (TCP) | `1194` |

---

## VPN: Modalità di Endpoint e Privacy

- **Due principali scenari applicativi:**
  - **Host-to-gateway (accesso remoto):** l'host client esegue incapsulamento e cifratura; il gateway VPN remoto decapsula e decifra per accedere alla rete aziendale/universitaria.
  - **Gateway-to-gateway (site-to-site):** i due gateway gestiscono il tunnel in modo trasparente per gli host finali delle due sedi.
- **Aspetti di privacy (server VPN su Internet):**
  - La rete locale e l'ISP vedono la connessione verso il server VPN, ma non il contenuto cifrato nel tunnel.
  - I server di destinazione vedono l'IP pubblico del provider VPN, che diventa quindi un **intermediario fidato**.
  - **Attenzione:** una VPN migliora la riservatezza su reti non fidate, ma **non garantisce l'anonimato**.

---

## Sintesi delle Lezioni 24–26

- **Routing:** trasforma il grafo $(N, E)$ in tabelle di forwarding salvando il solo *next hop* ottimo.
- **Distance-Vector (Bellman-Ford):** scambi locali asincroni con i vicini; soffre di **count-to-infinity** (mitigato solo per loop a 2 nodi da **Poisoned Reverse**).
- **Link-State (OSPF/Dijkstra):** flooding controllato di record diretti in un LSDB + cammini minimi in $O(|N|^2)$ o $O((|N|+|E|)\log|N|)$; suddivisibile in Aree tramite **ABR** (`Area 0`).
- **BGP (Inter-AS):** Path Vector su TCP `179` (`eBGP`/`iBGP` + `Route Reflector`), risoluzione ricorsiva `NEXT-HOP` con OSPF, scelta e propagazione guidate da **policy** (*Local Pref*, *AS-PATH*, *Hot Potato*), **IP Anycast**.
- **VPN:** reti *overlay* realizzate tramite **tunneling** (`IP-in-IP` o su UDP/TCP) per estendere reti private sicure su Internet.
