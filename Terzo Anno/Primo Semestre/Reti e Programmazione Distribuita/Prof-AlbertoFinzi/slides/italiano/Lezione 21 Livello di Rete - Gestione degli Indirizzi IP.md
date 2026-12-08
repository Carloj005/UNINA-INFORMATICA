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
## Lezione 21: Il Livello di Rete — Gestione degli Indirizzi IP
### IPv4, Subnetting, CIDR, Aggregazione, Datagramma IPv4, Frammentazione e PMTU Discovery

**Prof. Alberto Finzi**  
Corso di Laurea in Informatica  
Scuola Politecnica e delle Scienze di Base  
Università degli Studi di Napoli Federico II

---

## Riepilogo del Livello di Rete e Protocollo IP

- Il compito principale del livello di rete è la **consegna host-to-host**:
  - Incapsulare i segmenti di trasporto in **datagrammi** (e decapsularli a destinazione).
  - Identificare gli host (**indirizzamento**) e inoltrare i messaggi fino alla destinazione tramite i **router** (porte in/out, modulo di switching, processore di controllo che costruisce le tabelle di inoltro).
- **Internet Protocol (IP):** protocollo di livello di rete per la consegna host-to-host; esistono due versioni in uso:
  - **IPv4:** la versione più diffusa e storicamente dominante.
  - **IPv6:** la versione più recente, progettata per sostituire IPv4.
- **IP Addressing:** processo di assegnazione degli indirizzi IP ai dispositivi; è cruciale e complesso su scala Internet (miliardi di dispositivi).

---

## Indirizzi IPv4 e Concetto di Interfaccia

- Un **indirizzo IPv4** è lungo **32 bit (4 byte)** → $2^{32} \approx 4$ miliardi di indirizzi possibili.
- Si scrive normalmente in **notazione decimale puntata (*dotted-decimal*)**: ogni byte in decimale separato da un punto.

| Indirizzo IP | Decimale puntato | Binario |
| :--- | :--- | :--- |
| Esempio | `193.32.216.9` | `11000001 00100000 11011000 00001001` |

- **Interfaccia:** confine tra un host (o router) e il collegamento fisico (*link*, cablato o wireless):
  - Un host ha tipicamente una sola interfaccia di rete; un router ne ha **multiple**.
  - **Regola fondamentale:** tecnicamente un indirizzo IP è associato a una **singola interfaccia**, non all'host o al router nel suo complesso.

---

## Subnetting e Struttura Gerarchica

- Assegnare gli IP in modo casuale sarebbe impraticabile:
  - Gli indirizzi non darebbero alcuna indicazione sulla posizione dei nodi.
  - I router avrebbero bisogno di tabelle di inoltro gigantesche (una riga per ogni host su Internet).
- Come nella rete telefonica, le reti sono suddivise gerarchicamente in **sottoreti (*subnet*)** con prefissi distinti.
- Ogni indirizzo IPv4 è diviso in **due parti** di lunghezza **non fissa**:
  1. **Parte di rete / sottorete** *(bit più a sinistra)*: identifica la sottorete.
  2. **Parte di host / interfaccia** *(bit più a destra)*: identifica la singola interfaccia nella sottorete.

---

## Subnet Mask e Notazione CIDR (`/x`)

- La **subnet mask** indica quali bit appartengono alla parte di sottorete (`1` contigui a sinistra) e quali alla parte host (`0` a destra):

| Campo | Decimale puntato | Binario |
| :--- | :--- | :--- |
| **Indirizzo IP** | `193.32.216.9` | `11000001 00100000 11011000 00001001` |
| **Subnet Mask** | `255.255.255.0` | `11111111 11111111 11111111 00000000` |
| **Indirizzo minimo** | `193.32.216.0` | `11000001 00100000 11011000 00000000` |
| **Indirizzo massimo** | `193.32.216.255` | `11000001 00100000 11011000 11111111` |

- **Notazione con slash:** `193.32.216.0/24` indica che i primi `24` bit identificano la sottorete.
- Con $32 - x$ bit liberi per gli host, un blocco `/x` contiene esattamente **$2^{32-x}$ indirizzi** (es. `/24` → $256$, `/23` → $512$, `/16` → $65\,536$): ogni blocco è sempre una **potenza di due**.

---

## Validità di una Subnet Mask — Esempi

In una subnet mask valida tutti gli `1` devono essere **contigui a partire da sinistra**:

| Decimale puntato | Binario | Esito |
| :--- | :--- | :--- |
| `255.255.255.0` | `11111111 11111111 11111111 00000000` | **Valida (`/24`)** |
| `255.255.128.0` | `11111111 11111111 10000000 00000000` | **Valida (`/17`)** |
| `255.224.0.0` | `11111111 11100000 00000000 00000000` | **Valida (`/11`)** |
| `255.255.10.0` | `11111111 11111111 00001010 00000000` | **Non valida** (`1` non contigui) |
| `63.255.255.0` | `00111111 11111111 11111111 00000000` | **Non valida** (inizia con `00`) |

---

## Verificare se Due Host Sono sulla Stessa Sottorete

Due interfacce appartengono alla stessa sottorete se e solo se **condividono i bit coperti dalla subnet mask** (AND bit-a-bit uguale; le cifre decimali da sole possono ingannare):

| IP 1 | Subnet Mask | IP 2 | Esito |
| :--- | :--- | :--- | :--- |
| `231.23.11.117` | `255.255.255.0` (`/24`) | `231.23.11.9` | **Stessa subnet** |
| `10.54.32.1` | `255.255.128.0` (`/17`) | `10.54.60.203` | **Stessa subnet** |
| `110.32.100.10` | `255.224.0.0` (`/11`) | `110.64.100.11` | **Subnet diverse** |
| `121.50.79.4` | `255.0.0.0` (`/8`) | `121.10.36.240` | **Stessa subnet** |
| `121.50.79.4` | `255.0.0.0` (`/8`) | `120.50.79.5` | **Subnet diverse** |

- **3ª riga:** `224 = 11100000`, `32 = 00100000`, `64 = 01000000` → differiscono già nei 3 bit della maschera `/11`.
- Host su sottoreti diverse comunicano attraversando un **router** (punto in cui un amministratore può anche filtrare o bloccare il traffico).

---

## Router, Gateway, Sottoreti e Home Router

- **Sottorete (*subnet*):** insieme di interfacce con lo stesso prefisso di rete, raggiungibili tra loro **senza attraversare un router** (inclusi i collegamenti punto-punto tra due router!).
- **Esempio classico (3 router a triangolo + 3 LAN):** **6 sottoreti totali** — 3 LAN (`223.1.1.0/24`, `223.1.2.0/24`, `223.1.3.0/24`) + 3 link punto-punto tra router (`223.1.7.0/24`, `223.1.8.0/24`, `223.1.9.0/24`).
- **Gateway:** router che fornisce agli host di una sottorete l'accesso verso altre reti IP (i router interni che inoltrano solo tra router sono *transit router*).
- **Servizi aggiuntivi dei gateway domestici/aziendali:** **NAT**, **DHCP**, **Firewall**.
- **Home Router:** collega due reti IP tramite due interfacce logiche:
  - Lato **LAN**: rete privata (es. `192.168.0.0/16`, riutilizzabile in ogni abitazione).
  - Lato **WAN**: indirizzo pubblico IPv4 assegnato dall'ISP (condiviso dai dispositivi locali via **NAT**).

---

## Ispezionare le Interfacce (`ip`, `ifconfig`, `ipconfig`) e Indirizzi Riservati

- Su Linux: `ip addr show` (o `ip -4 addr show eth0`; comando legacy `ifconfig`). Su Windows: `ipconfig`.
- Lettura di una configurazione tipica (`eth0`):
  - `inet 217.149.127.10/26` → IPv4 e prefisso (maschera `255.255.255.192`).
  - `brd 217.149.127.63` → indirizzo di **broadcast** della sottorete.
  - `mtu 1500` → *Maximum Transmission Unit* (dimensione massima pacchetto IP in byte).
  - `qdisc fq_codel` → disciplina di accodamento in uscita; `valid_lft forever` → nessuna scadenza.
- **Indirizzi speciali in ogni blocco CIDR:**
  - **Indirizzo più basso** (tutti i bit host a `0`): identifica la **sottorete stessa** (non assegnabile).
  - **Indirizzo più alto** (tutti i bit host a `1`): **broadcast di sottorete** (consegnato a tutte le interfacce della subnet).
  - Esempio: un `/26` ha $64$ indirizzi ma **$62$ utilizzabili**; un `/24` ne ha **$254$** (non $256$).
  - `255.255.255.255`: **limited broadcast** (solo sottorete locale; i router non lo inoltrano).

---

## Indirizzamento Classful vs Classless (CIDR)

Per evitare tabelle enormi, conflitti e spreco di indirizzi si sono evoluti due schemi:

### 1. Classful Addressing *(obsoleto)*
| Classe | Formato | Esempio | IP per rete |
| :--- | :--- | :--- | :--- |
| **Classe A** | `a.b.c.d/8` | `10.X.X.X` | $> 16$ milioni |
| **Classe B** | `a.b.c.d/16` | `10.10.X.X` | `65 535` |
| **Classe C** | `a.b.c.d/24` | `10.10.10.X` | `254` |

- **Problema:** rigidità e spreco enorme (per 300 host serviva una Classe B, sprecando oltre 65.000 IP!).

### 2. Classless Inter-Domain Routing — **CIDR** *(attuale)*
- Prefisso di **lunghezza arbitraria** `a.b.c.d/x` (*prefix* = parte di rete, *block* = insieme di IP assegnati).
- Per 300 host basta un `/23` (512 indirizzi totali, solo ~212 inutilizzati).
- Un blocco può essere ulteriormente suddiviso in **sottoreti interne** (es. `241.115.0.0/16` diviso in `/24`).

---

## Prefissi Sovrapposti, Aggregazione e Longest Prefix Matching

- **Prefissi annidati/sovrapposti:** un IP come `10.10.10.14` appartiene simultaneamente a `10.10.0.0/16`, `10.10.10.0/24` e `10.10.10.0/28` → i router applicano sempre il **Longest Prefix Matching**.
- **Aggregazione degli indirizzi (*Route Summarization*):** più blocchi contigui e allineati raggiungibili dallo stesso next hop sono annunciati con un **unico prefisso più corto**, riducendo le tabelle di routing globali:
  - Esempio: 8 blocchi `/23` (`200.23.16.0/23` .. `200.23.30.0/23`) sono aggregati da ISP1 in **`200.23.16.0/20`**.
- **Eccezione (cambio di provider mantenendo gli IP):**
  - Se l'Organizzazione 2 (`200.23.18.0/23`) passa a ISP2, ISP1 continua ad annunciare `/20` mentre ISP2 annuncia il prefisso più specifico **`200.23.18.0/23`**.
  - Grazie al *Longest Prefix Matching*, il traffico per `/23` va a ISP2 senza rompere l'aggregazione degli altri 7 blocchi.

---

## Come Ottenere un Blocco IP (ISP, ICANN, IANA, RIR)

Due modalità per ottenere un blocco di indirizzi IPv4:
1. **Tramite un ISP:** assegna un sotto-blocco di dimensione variabile dal proprio blocco aggregato (es. sotto-blocchi `/23` da un `/20`).
2. **Tramite la gerarchia globale ICANN / IANA / RIR:**
   - **ICANN** (*Internet Corporation for Assigned Names and Numbers*): autorità globale no-profit che coordina spazio IP e radice DNS (tramite le funzioni **IANA**).
   - **5 RIR (*Regional Internet Registries*):** **RIPE NCC** (Europa), **ARIN**, **APNIC**, **LACNIC**, **AFRINIC**, che distribuiscono i blocchi agli ISP e alle grandi organizzazioni.
- All'interno del blocco assegnato, le interfacce dei router sono spesso configurate **staticamente**, mentre gli host ottengono gli IP automaticamente tramite **DHCP**.

---

## Formato del Datagramma IPv4

Header di **20 byte** (senza opzioni) + payload (tipicamente un segmento TCP o UDP):

| Campo | Bit | Funzione |
| :--- | :---: | :--- |
| **Version** | `4` | Versione IP (`4` per IPv4, `6` per IPv6) |
| **Header Length (IHL)** | `4` | Lunghezza dell'header (in parole da 32 bit; `5` = 20 byte senza opzioni) |
| **Type of Service (TOS)** | `8` | Priorità/classificazione del traffico + 2 bit per **ECN** |
| **Datagram Length** | `16` | Lunghezza totale (header + dati), max `65 535` B (in pratica $\le 1500$ B) |
| **Identifier / Flags / Offset** | `16 + 3 + 13` | Gestione della **frammentazione** e del riassemblaggio |
| **Time-to-Live (TTL)** | `8` | Decrementato a ogni hop; se raggiunge `0`, il router scarta il datagramma |
| **Upper-layer Protocol** | `8` | Protocollo del payload (es. `1` = ICMP, `6` = TCP, `17` = UDP) |
| **Header Checksum** | `16` | Rilevamento errori **solo sull'header** (ricalcolato a ogni router per via del TTL) |
| **Source & Dest IP** | `32 + 32` | Indirizzi IPv4 mittente e destinatario |
| **Options** *(variabile)* | — | Estensioni opzionali (complessità elevata → rimosse dall'header base IPv6) |

---

## Perché Servono Anche i Checksum di Trasporto?

Se IPv4 ha già un checksum nell'header, perché TCP e UDP ne calcolano un altro?
- **Copertura diversa:** il checksum IPv4 protegge **solo l'header IP**, non il payload trasportato; TCP e UDP proteggono anche i dati applicativi (e uno pseudo-header IP).
- **Ambito diverso:** il checksum IPv4 verifica l'integrità hop-by-hop durante il forwarding (e va ricalcolato a ogni router perché cambia il TTL); i checksum di trasporto verificano l'integrità **end-to-end**.
- **Principio End-to-End:** i controlli ai livelli inferiori (incluso il **CRC Ethernet** sul singolo link) non possono sostituire il controllo agli estremi comunicanti.
- **Scelta di IPv6:** **nessun header checksum** per velocizzare il forwarding nei router, delegando il rilevamento errori ai livelli di collegamento e di trasporto.

---

## Frammentazione IPv4 e MTU

- Ogni protocollo di livello di collegamento impone una dimensione massima di payload per frame detta **MTU (*Maximum Transmission Unit*)** — es. **1500 byte** in Ethernet.
- Se un router deve inoltrare un datagramma IP più grande della MTU del link di uscita (con flag `DF = 0`), lo **divide in frammenti** più piccoli, ciascuno con un proprio header IP (20 byte).
- **Campi usati nella frammentazione:**
  - Stessi **Identifier**, **Source IP** e **Destination IP** copiati in tutti i frammenti.
  - **Fragment Offset (13 bit):** posizione iniziale dei dati nel payload originale in **unità da 8 byte** ($\text{offset} = \text{byte\_inizio} / 8$).
  - **Flag MF (*More Fragments*):** `1` per tutti i frammenti tranne l'ultimo, che ha `MF = 0`.
- **Riassemblaggio solo a destinazione:** i router non riassemblano (evitando buffering, timeout e vincoli di percorso); i frammenti viaggiano come datagrammi indipendenti e l'host destinatario ricompone il datagramma quando possiede `offset = 0`, `MF = 0` e nessun "buco".

---

## Esempio di Frammentazione IPv4 e Costo delle Perdite

**Esempio:** datagramma da `4000` byte (`20` B header + `3980` B dati) su link con **MTU = 1500 byte** (max `1480` B di dati per frammento, multiplo di 8: $1480 = 8 \times 185$):

| Frammento | Lunghezza totale | Dati (byte) | Byte di partenza | Offset ($\div 8$) | Flag `MF` |
| :---: | :---: | :---: | :---: | :---: | :---: |
| **1** | `1500` B | `1480` B | `0` | `0` | `1` |
| **2** | `1500` B | `1480` B | `1480` | `185` | `1` |
| **3** | `1040` B | `1020` B | `2960` | `370` | `0` |

- **Cosa accade se si perde 1 frammento su 3?**
  - **Nulla arriva al livello di trasporto:** i 2 frammenti ricevuti vengono scartati allo scadere del timer di riassemblaggio.
  - Con perdite indipendenti dell'1% per frammento, la perdita dell'intero datagramma triplica (~3%); TCP dovrà ritrasmettere l'intero segmento (che verrà nuovamente frammentato!).
  - Aggiunge overhead di header e lavoro di riassemblaggio → **meccanismo da evitare quando possibile**.

---

## Evitare la Frammentazione: Path MTU Discovery (PMTUD)

- **In IPv4:**
  1. Il mittente imposta il flag **DF (*Don't Fragment*) = 1** nell'header IP.
  2. Se un datagramma supera la MTU del link successivo, il router lo **scarta** e risponde con un errore **ICMP *Fragmentation Needed*** indicando la MTU supportata.
  3. Il mittente riduce la dimensione dei pacchetti fino a scoprire la **Path MTU (PMTU)** — la MTU più piccola lungo l'intero percorso (che può cambiare se muta la rotta).
- **In IPv6:** i router **non frammentano mai**; scartano i pacchetti troppo grandi e inviano **ICMPv6 *Packet Too Big*** al mittente.
- **Limiti di PMTUD:** possibili perdite e ritardi iniziali durante la scoperta; firewall che bloccano i messaggi ICMP possono causare blocchi di connettività (*PMTUD black hole*).

---

## Sintesi della Lezione 21

1. **IPv4 e Subnet Mask:** indirizzo a 32 bit associato all'**interfaccia**; la subnet mask separa prefisso di rete e parte host; indirizzo minimo = rete, indirizzo massimo = broadcast.
2. **CIDR e Aggregazione:** prefissi di lunghezza arbitraria (`a.b.c.d/x`) superano gli sprechi del *classful*; l'aggregazione comprime le tabelle globali e il **Longest Prefix Matching** gestisce prefissi annidati ed eccezioni.
3. **Gerarchia globale:** ICANN/IANA → 5 RIR (RIPE NCC, ARIN, APNIC, LACNIC, AFRINIC) → ISP → organizzazioni.
4. **Datagramma IPv4:** header minimo 20 byte (TTL, Protocol, Checksum solo su header, campi di frammentazione); i checksum di trasporto restano essenziali per il principio end-to-end.
5. **Frammentazione e PMTUD:** frammentazione sui router solo in IPv4 (`DF = 0`), riassemblaggio solo a destinazione; **Path MTU Discovery** evita la frammentazione sfruttando il flag `DF` e i feedback ICMP.
