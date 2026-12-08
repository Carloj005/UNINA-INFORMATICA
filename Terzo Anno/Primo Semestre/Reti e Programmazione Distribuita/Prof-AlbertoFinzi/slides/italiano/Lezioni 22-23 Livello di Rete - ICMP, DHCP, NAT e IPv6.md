---
marp: true
theme: default
paginate: true
header: "Reti e Programmazione Distribuita - Prof. Alberto Finzi"
footer: "Università degli Studi di Napoli Federico II"
style: |
  section {
    font-size: 21px;
    line-height: 1.38;
    padding: 48px 54px 52px 54px;
  }
  h1 { font-size: 1.9em; }
  h2 { font-size: 1.35em; margin-top: 0; margin-bottom: 0.45em; }
  h3 { font-size: 1.08em; margin: 0.4em 0 0.25em 0; }
  p, ul, ol { margin: 0.3em 0; }
  li { margin: 0.18em 0; }
  pre { font-size: 0.72em; line-height: 1.25; padding: 0.55em 0.8em; margin: 0.4em 0; }
  table { font-size: 0.86em; margin: 0.4em 0; }
  th, td { padding: 0.3em 0.55em; }
---

# Reti e Programmazione Distribuita
## Lezioni 22-23: Il Livello di Rete — ICMP, DHCP, NAT e IPv6
### Diagnostica (`ping`, `traceroute`, `tcpdump`), Assegnazione Dinamica, NAPT/CGNAT e Transizione a IPv6

**Prof. Alberto Finzi**  
Corso di Laurea in Informatica  
Scuola Politecnica e delle Scienze di Base  
Università degli Studi di Napoli Federico II

---

## Parte I — ICMP: Quando IP Ha Bisogno di Comunicare

- IP consegna i datagrammi in modalità **best-effort** e può scartarli silenziosamente.
- **ICMP (*Internet Control Message Protocol*):** protocollo di controllo del livello di rete usato da host e router per segnalare errori e scambiare informazioni diagnostiche (es. *Destination Unreachable*, *Time Exceeded*, *Echo Request/Reply*).
- **Incapsulamento in IP:** i messaggi ICMP viaggiano come payload di normali datagrammi IP (`Protocol = 1` in IPv4; `6` = TCP, `17` = UDP).
- **Struttura:** ogni messaggio inizia con **Type**, **Code** e **Checksum** — **nessuna porta** sorgente/destinazione.
- **Identificazione del pacchetto fallito:** i messaggi di errore ICMP includono l'**header IP originale + i primi 8 byte del suo payload** (per TCP/UDP contengono le porte sorgente/destinazione; per `ping` contengono Identifier e Sequence Number).

---

## Tipi ICMP Principali e Perché il Silenzio Non Prova Nulla

- **4 codici fondamentali:** `Type 8` e `Type 0` → `ping`; `Type 11` (*Time Exceeded*) e `Type 3 / Code 3` (*Port Unreachable*) → `traceroute`.
- **Quando gli errori ICMP NON devono mai essere generati:**
  - In risposta a un altro errore ICMP (evita loop infiniti di errori).
  - Per pacchetti **broadcast o multicast** (evita tempeste di risposte).
  - Per frammenti IP diversi dal **primo frammento**.
- **Altri motivi di silenzio:**
  - I router applicano **rate-limiting** sugli errori ICMP per proteggere le risorse.
  - I **firewall** spesso filtrano il traffico ICMP.
- **Regola chiave:** **nessun errore ICMP $\neq$ consegna riuscita**.

---

## Come Funziona `ping` e Cosa Dimostra Davvero

- `ping` verifica la **raggiungibilità a livello IP** scambiando due messaggi ICMP:
  - **Echo Request (`Type 8`):** contiene *Identifier*, *Sequence Number* e payload.
  - **Echo Reply (`Type 0`):** lo stack di rete del sistema operativo (senza alcun server applicativo in ascolto) risponde copiando Identifier, Sequence Number e dati.
- **Esempio diagnostico:** un server risponde al `ping` ma il suo web server è crashato →
  - Il server è raggiungibile a livello IP? **Sì.** Il sito web è disponibile? **No.**
  - Se un host **non** risponde al `ping`, è irraggiungibile? **Non necessariamente** (perdita pacchetto, firewall che blocca ICMP, host configurato per ignorare Echo Request).
- **Lettura dell'output di `ping`:**
  - `56(84) bytes`: `56` B dati ICMP + `8` B header ICMP + `20` B header IPv4 (nessun header TCP/UDP).
  - `icmp_seq=1`: numero di sequenza per associare risposte e rilevare perdite.
  - `ttl=51`: TTL residuo del pacchetto di ritorno (stima approssimativa degli hop se si ipotizza TTL iniziale, es. `64 - 51 = 13`).
  - `time=98.2 ms`: **RTT** (*Round-Trip Time*: elaborazione + accodamento + trasmissione + propagazione, andata e ritorno; `min RTT` riflette la propagazione, `mdev` la variabilità/congestione).

---

## `ping`: Un'Applicazione Senza Livello di Trasporto

- `ping` non usa né TCP né UDP: invia ICMP direttamente sopra IP.
- **Demultiplexing senza porte:** con due processi `ping` simultanei, l'**Identifier (16 bit)** distingue la sessione/processo (ruolo analogo a una porta) e il **Sequence Number (16 bit)** distingue la singola sonda; entrambi vengono copiati nell'Echo Reply.
- **Due tipi di socket su Linux:**
  - **Raw socket (`SOCK_RAW`):** l'applicazione costruisce manualmente il pacchetto ICMP; richiede privilegi elevati (`CAP_NET_RAW` o `root`).
  - **Ping socket (`SOCK_DGRAM` con `IPPROTO_ICMP`):** interfaccia ristretta gestita dal kernel (identifier/checksum automatici), utilizzabile senza root se consentito da `ping_group_range`.

```c
int fd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
// Costruzione Echo Request -> sendto(fd, ...) -> recvfrom(fd, ...)
// Permessi senza root: sudo setcap cap_net_raw+ep ./raw_ping
```

---

## Da TTL a `traceroute`: Scoprire il Percorso Hop-by-Hop

- Il **TTL** nacque per prevenire loop di routing; `traceroute` lo sfrutta per scoprire i router intermedi:
  1. Invia sonde con **TTL crescente** (`1, 2, 3, ...`, tipicamente 3 sonde per TTL).
  2. Al router dove il TTL scende a `0`, il pacchetto è scartato e il router risponde con **ICMP Time Exceeded (`Type 11, Code 0`)**, rivelando il proprio indirizzo IP e l'RTT.
  3. Quando la sonda raggiunge la **destinazione**:
     - **Sonde UDP** *(default Linux, porte alte)*: la destinazione risponde **ICMP Port Unreachable (`Type 3, Code 3`)**.
     - **Sonde ICMP Echo** *(`traceroute -I`, `tracert` Windows)*: la destinazione risponde **ICMP Echo Reply (`Type 0, Code 0`)**.
- **Accesso agli errori ICMP in user space (Linux):** una normale socket UDP (`SOCK_DGRAM`) con `setsockopt(..., IP_RECVERR, ...)` + `IP_TTL` legge gli errori ICMP tramite `recvmsg(fd, &msg, MSG_ERRQUEUE)` — e il kernel può tradurre errori ICMP anche in `errno`:
  - `3/3` Port Unreachable → `ECONNREFUSED` · `3/1` Host → `EHOSTUNREACH` · `3/0` Net → `ENETUNREACH` · `3/4` Frag Needed → `EMSGSIZE`.

---

## Leggere `traceroute`, Opzioni, DNS e Altre Funzioni ICMP

- **Interpretazione dell'output:**
  - Più IP sullo stesso hop → percorsi multipli / *load balancing*.
  - RTT non necessariamente crescenti → percorsi di ritorno diversi o variabilità di coda.
  - `* * *` → timeout (filtro/rate-limit ICMP); asterischi seguiti da hop validi indicano un router intermedio silenzioso, non un percorso interrotto.
- **DNS e opzioni utili:** `traceroute -n -q 1 -m 5 -w 3 143.225.161.30`
  - `-n`: disabilita il reverse DNS (PTR) velocizzando l'output; `-q 1`: 1 sonda/TTL; `-m 5`: max TTL 5; `-w 3`: timeout 3 s.
- **Altre funzioni ICMP / ICMPv6:**
  - **IPv4 `3/4` (*Fragmentation Needed*)** e **IPv6 `Type 2` (*Packet Too Big*)**: base di Path MTU Discovery.
  - *Source Quench (`Type 4`)*: deprecato (congestione gestita dal trasporto/ECN); *Redirect (`Type 5`)*: spesso disabilitato per sicurezza; *Router Discovery (`9/10`)*: rimpiazzato da DHCP.
  - **ICMPv6** gestisce anche *Neighbor Discovery* (al posto di ARP) e *Router Discovery*.

---

## Troubleshooting Bottom-Up e `tcpdump`

- **Approccio Bottom-Up:** verificare prima interfaccia fisica/IP/subnet mask e default gateway (`ip addr`, `ip route`), poi raggiungibilità (`ping`), percorso (`traceroute`) e solo infine i servizi applicativi.
- **`tcpdump`:** analizzatore di pacchetti da riga di comando (cattura, filtri BPF, ispezione header, salvataggio `.pcap` per Wireshark; richiede privilegi elevati):

| Comando | Effetto |
| :--- | :--- |
| `tcpdump -D` / `tcpdump -i any` | Elenca interfacce / cattura su tutte le interfacce |
| `tcpdump -nn -v icmp` | Cattura ICMP senza risoluzione nomi/porte con header dettagliati |
| `tcpdump -w cap.pcap` / `-r cap.pcap` | Salva / rilegge una cattura su file PCAP |
| `tcpdump 'icmp[0] == 8'` / `== 0` | Filtra solo Echo Request (`8`) o Echo Reply (`0`) |
| `tcpdump 'icmp[0] == 11'` / `== 3` | Filtra Time Exceeded (`11`) o Destination Unreachable (`3`) |

---

## Parte II — DHCP: Configurazione Dinamica degli Host

- Un amministratore può configurare gli indirizzi **manualmente** (statici) oppure **automaticamente** tramite **DHCP (*Dynamic Host Configuration Protocol*)** — formalmente protocollo di **livello applicativo** (client-server su UDP).
- Oltre all'IPv4 dell'host, DHCP fornisce in modo *plug-and-play*: **subnet mask**, **default gateway** e **server DNS locale**.
- **Scambio DORA in 4 passi** *(client senza IP usa sorgente `0.0.0.0:68` → destinazione broadcast `255.255.255.255:67`)*:
  1. **DHCP Discover:** broadcast del client con *Transaction ID* casuale per scoprire i server DHCP.
  2. **DHCP Offer:** i server rispondono (porta `68`, broadcast o unicast) proponendo un IP (`yiaddr`) e un tempo di *lease*.
  3. **DHCP Request:** il client seleziona un'offerta in broadcast (informando anche eventuali altri server).
  4. **DHCP ACK:** il server scelto conferma l'assegnazione.
- **DHCP Relay Agent:** i broadcast DHCP restano confinati nella sottorete locale; per servire più sottoreti da un unico server centralizzato si configura il router come **relay agent**.

---

## Ispezione DHCP, Rinnovo del Lease e Mobilità

- **Comandi di verifica:**
  - Linux: `ip addr show <iface>` (`dynamic`, `valid_lft`, `preferred_lft`) e `ip route` (`proto dhcp` per il default gateway).
  - Windows: `ipconfig /all` (mostra *DHCP Enabled*, *DHCP Server*, *Lease Obtained* e *Lease Expires*).
- **Ciclo di vita del Lease:**
  - **T1 (tipicamente 50% del lease):** il client tenta il rinnovo tramite **DHCP Request unicast** al proprio server.
  - **T2 (tipicamente 87,5% del lease):** se T1 fallisce, invia **DHCP Request broadcast** verso qualunque server disponibile.
  - **Scadenza:** senza rinnovo, il client deve smettere di usare l'indirizzo.
- **Cambio di sottorete e impatto su TCP:** spostandosi su un'altra subnet l'host ottiene un nuovo IP → poiché una connessione TCP è identificata dalla quadrupla `(IP_src, port_src, IP_dst, port_dst)`, **cambiare IP interrompe le connessioni TCP attive**.

---

## Visibilità, Indirizzi Privati (RFC 1918) e NAT / NAPT

- Non è né possibile (scarsità di IPv4) né desiderabile (sicurezza, es. stampanti domestiche) rendere ogni dispositivo locale direttamente indirizzabile da tutta Internet.
- **Spazio di indirizzi privati IPv4 (RFC 1918)** — riutilizzabili liberamente nelle LAN, **non instradabili** su Internet pubblica *(nota: `127.0.0.0/8` è loopback, non rete privata)*:

| Blocco CIDR | Intervallo di indirizzi |
| :--- | :--- |
| `10.0.0.0/8` | `10.0.0.0 – 10.255.255.255` |
| `172.16.0.0/12` | `172.16.0.0 – 172.31.255.255` |
| `192.168.0.0/16` | `192.168.0.0 – 192.168.255.255` |

- **Basic NAT:** traduce solo indirizzi IP (serve un IP esterno per ogni host interno attivo).
- **NAPT (*Network Address and Port Translation*, detto comunemente NAT):** traduce sia **indirizzi IP** sia **porte TCP/UDP** tramite una **NAT Translation Table**, permettendo a migliaia di host privati (fino a $> 60\,000$ connessioni simultanee grazie ai 16 bit di porta) di condividere **un unico IP pubblico**.

---

## Funzionamento di NAPT, Violazione dei Livelli e CGNAT

- **Esempio di traduzione (`LAN 10.0.0.0/24` → `WAN 138.76.29.7`):**
  - *Uscita:* `(10.0.0.1, 3345)` riscritto in `(138.76.29.7, 5001)` + aggiornamento checksum IP e TCP/UDP.
  - *Ingresso:* il pacchetto verso `(138.76.29.7, 5001)` viene cercato in tabella e riscritto in `(10.0.0.1, 3345)`.
- **A quale livello appartiene NAT/NAPT?**
  - Non è un protocollo applicativo, ma una funzione di elaborazione pacchetti sui router/firewall: **Layer 3** per il Basic NAT, ma **NAPT sconfina nel Layer 4** ispezionando e modificando porte TCP/UDP (o l'Identifier per ICMP Echo).
- **Carrier-Grade NAT (CGNAT) e spazio condiviso `100.64.0.0/10`:**
  - L'ISP esegue un secondo livello di NAT condividendo pochi IPv4 pubblici tra molti clienti (**Double NAT**) → il solo *port forwarding* sul router domestico non basta per connessioni in ingresso.
- **Costo di NAPT:** router **stateful** (perdita stato = caduta connessioni), elaborazione cross-layer e violazione del **principio end-to-end** (host interni non raggiungibili dall'esterno senza mapping espliciti).

---

## Esempio Pratico di Configurazione di una LAN con NAT e DHCP

Scenario: l'ISP/WAN (`150.100.0.0/16`) fornisce gateway `150.100.50.1` e IP libero `150.100.50.10`; creiamo la LAN `192.168.1.0/24`:

1. **Interfaccia WAN del router locale:**
   - IP: `150.100.50.10`, Mask: `255.255.0.0`, Gateway: `150.100.50.1`, DNS (oppure DHCP lato WAN).
2. **Interfaccia LAN del router locale + servizio DHCP:**
   - IP LAN del router: `192.168.1.1/24` (convenzionalmente `.1`).
   - Pool DHCP: es. `192.168.1.100 – 192.168.1.250`, lease time, gateway `192.168.1.1` e DNS.
3. **Configurazione degli host nella LAN:**
   - **Automatica (DHCP):** ricevono un IP nel pool (`192.168.1.100–250`).
   - **Manuale (statica):** si imposta un IP **fuori dal pool DHCP** (es. `192.168.1.10`), maschera `255.255.255.0`, gateway `192.168.1.1` e DNS.
   - Gli host inviano tutto il traffico esterno al router locale, che applica NAT e inoltra verso la WAN.

---

## Parte III — IPv6: Motivazioni e Notazione degli Indirizzi

- Sviluppato dall'**IETF** dai primi anni '90 per risolvere l'esaurimento degli indirizzi IPv4 a 32 bit (**3 febbraio 2011:** IANA ha esaurito il pool centrale assegnando gli ultimi cinque blocchi `/8` ai RIR). *(IPv5, basato sull'esperimento Internet Stream Protocol ST del 1979, usava ancora 32 bit e fu abbandonato).*
- **Innovazioni chiave di IPv6:**
  - **Indirizzi a 128 bit** ($\approx 3{,}4 \times 10^{38}$ indirizzi).
  - **Header base fisso da 40 byte** per velocizzare il forwarding nei router.
  - **Flow Labeling** (identificazione di flussi es. audio/video) e indirizzamento **Anycast** (consegna al nodo più vicino di un gruppo, es. mirror o resolver).
- **Notazione esadecimale (8 gruppi da 4 cifre separati da `:`):**
  - `8000:0000:0000:0000:0123:4567:89AB:CDEF` → **`8000::123:4567:89AB:CDEF`**
  - Gli zeri iniziali di ciascun gruppo si possono omettere (`0123` → `123`).
  - Una sequenza contigua di gruppi di zeri si comprime con `::` **al massimo una volta** per indirizzo.
  - Indirizzi IPv4 mappati: `::ffff:192.31.20.46`; link-local automatici: prefisso `fe80::`.

---

## Formato del Datagramma IPv6 e Confronto con IPv4

| Campo IPv6 | Bit | Ruolo / Confronto con IPv4 |
| :--- | :---: | :--- |
| **Version** | `4` | Valore fisso `6` |
| **Traffic Class** | `8` | Analogo al campo TOS di IPv4 (priorità / ECN) |
| **Flow Label** | `20` | Identifica un flusso di datagrammi correlati |
| **Payload Length** | `16` | Lunghezza del **solo payload** (esclusi i 40 B di header → fino a 65.535 B di dati) |
| **Next Header** | `8` | Protocollo di trasporto (TCP/UDP) **oppure** primo header di estensione opzionale |
| **Hop Limit** | `8` | Equivale al TTL IPv4 (nome più fedele al conteggio degli hop) |
| **Source & Dest IP** | `128 + 128` | Indirizzi IPv6 mittente e destinatario |

- **Cosa è stato RIMOSSO dall'header base rispetto a IPv4:**
  1. **Frammentazione sui router:** i router IPv6 non frammentano mai (scartano e inviano *ICMPv6 Packet Too Big*; frammentazione solo sugli host).
  2. **Header Checksum:** rimosso per velocizzare il forwarding (ci si affida a link layer e trasporto).
  3. **Opzioni nell'header fisso:** spostate nella catena degli *Extension Header* tramite `Next Header`.

---

## Transizione da IPv4 a IPv6: Dual Stack e Tunneling

- IPv6 **non è retrocompatibile** con IPv4 e un *flag day* planetario è impensabile. La migrazione è quindi **graduale** (traffico IPv6 su Google passato da ~30% nel 2020 a quasi ~50% nel 2026, spinto soprattutto dalle reti mobili).
- **Strategie di coesistenza:**
  1. **Dual Stack:** host e router implementano entrambi gli stack (IPv4 e IPv6), scegliendo il protocollo appropriato per ogni destinazione.
  2. **Tunneling (incapsulamento IPv6-in-IPv4):** per attraversare isole solo-IPv4 tra due router IPv6 (`B` ed `E`):
     - `B` incapsula l'intero datagramma IPv6 come payload di un datagramma IPv4 destinato a `E` con **`Protocol = 41`**.
     - I router IPv4 intermedi (`C`, `D`) inoltrano normalmente guardando solo l'header IPv4 esterno.
     - `E` riconosce `Protocol = 41`, rimuove l'header IPv4 e inoltra il datagramma IPv6 originale verso destinazione.

---

## Sintesi delle Lezioni 22-23

1. **ICMP:** protocollo di controllo incapsulato in IP (`Protocol = 1`, nessuna porta); gli errori includono l'header IP + i primi 8 byte del pacchetto originale. Base di **`ping`** (Echo `8`/`0`, `SOCK_RAW` o `SOCK_DGRAM`) e **`traceroute`** (TTL crescente + Time Exceeded `11/0` + Port Unreachable `3/3` o Echo Reply).
2. **Troubleshooting & `tcpdump`:** diagnosi bottom-up e cattura/filtro pacchetti da CLI; l'assenza di errori ICMP non garantisce la consegna.
3. **DHCP:** assegnazione automatica IPv4 + mask + gateway + DNS tramite **DORA** (Discover, Offer, Request, ACK), relay agent tra sottoreti e rinnovo lease (`T1` 50% unicast, `T2` 87,5% broadcast).
4. **NAT / NAPT / CGNAT:** indirizzi privati RFC 1918 + traduzione IP/porte (cross-layer L3/L4, stateful) per risparmiare IPv4 pubblici; CGNAT (`100.64.0.0/10`) introduce Double NAT.
5. **IPv6:** indirizzi a 128 bit, header fisso 40 byte senza checksum né frammentazione sui router; transizione graduale tramite **Dual Stack** e **Tunneling (`Protocol = 41`)**.
