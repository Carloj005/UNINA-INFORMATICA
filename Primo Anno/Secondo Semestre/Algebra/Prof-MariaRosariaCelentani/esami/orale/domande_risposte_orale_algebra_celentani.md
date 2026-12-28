# Algebra — Guida Rapida all'Esame Orale (Prof.ssa M. R. Celentani)

**Totale domande:** **64** — Copre l'intero programma (incluse lezioni bonus su Grafi e Polinomi) usando **solo** le fonti in `Prof-MariaRosariaCelentani/`. Pensata per studiare e **ripetere a memoria** partendo da zero.

**Simboli base:** $\forall$ (*per ogni*), $\exists$ (*esiste*), $\exists!$ (*esiste unico*), $\in$ (*appartiene*), $\subseteq$ (*sottoinsieme*), $\emptyset$ (*vuoto*), $\implies$ (*implica*), $\iff$ (*se e solo se*), $\neg$ (*non*), $\wedge$ (*e / inf*), $\vee$ (*o / sup*), $b \mid a$ (*$b$ divide $a$*), $\mathcal{P}(S)$ (*insieme delle parti*), $\mathbb{N}^* = \mathbb{N} \setminus \{0\}$, $X^* = X \setminus \{0\}$.

# PARTE I — Logica e Insiemi

## 1) Proposizioni logiche e connettivi fondamentali
Una **proposizione** è una frase che può essere solo **Vera (V)** o **Falsa (F)**. I **5 connettivi fondamentali** sono: **NOT ($\neg P$)** inverte V/F; **AND ($P \wedge Q$)** vera solo se entrambe V; **OR inclusivo ($P \vee Q$)** vera se almeno una è V; **Implicazione ($P \implies Q$)** falsa **solo** se $P$ è V e $Q$ è F; **Bicondizionale ($P \iff Q$)** vera se hanno lo stesso valore di verità.

| $P$ | $Q$ | $\neg P$ | $P \wedge Q$ | $P \vee Q$ | $P \implies Q$ | $P \iff Q$ |
| :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| V | V | F | V | V | V | V |
| V | F | F | F | V | **F** | F |
| F | V | V | F | V | V | F |
| F | F | V | F | F | V | V |

*Derivati:* **XOR** ($a \oplus b$: vera se *esattamente una* è V, equivale a $(\neg a \wedge b) \vee (a \wedge \neg b)$); **NAND** ($P \uparrow Q \iff \neg(P \wedge Q)$) e **NOR** ($P \downarrow Q \iff \neg(P \vee Q)$), ciascuno *funzionalmente completo*.

## 2) Tautologie, contraddizioni e principali leggi logiche
- **Tautologia:** formula **sempre vera** (es. $P \vee \neg P$ *terzo escluso*, $P \implies P$, $((P \implies Q) \wedge P) \implies Q$ *Modus Ponens*).
- **Contraddizione:** formula **sempre falsa** (es. $P \wedge \neg P$ *non contraddizione*).
- **Equivalenze fondamentali da sapere a memoria:**
  - *Implicazione come OR:* $(P \implies Q) \iff (\neg P \vee Q)$.
  - *Negazione dell'implicazione:* $\neg(P \implies Q) \iff (P \wedge \neg Q)$.
  - *Doppia negazione:* $\neg(\neg P) \iff P$.
  - *Contrapposizione:* $(P \implies Q) \iff (\neg Q \implies \neg P)$.
  - *Bicondizionale:* $(a \iff b) \iff ((a \implies b) \wedge (b \implies a))$.
  - *De Morgan:* $\neg(a \wedge b) \iff (\neg a \vee \neg b)$ e $\neg(a \vee b) \iff (\neg a \wedge \neg b)$.
  - *Transitività (Sillogismo ipotetico):* $((a \implies b) \wedge (b \implies c)) \implies (a \implies c)$.
  - *Idempotenza, commutatività, distributività* valgono per $\wedge$ e $\vee$; l'**associatività** vale per $\wedge, \vee, \iff$ ma **NON vale per $\implies$** (controesempio: per $a=b=c=\text{F}$, $a \implies (b \implies c) = \text{V}$ mentre $(a \implies b) \implies c = \text{F}$).

## 3) Predicati, quantificatori ($\forall, \exists, \exists!$), variabili e negazione
- **Predicato:** proprietà con una o più variabili (es. $x > 10$); diventa V o F fissando i valori in un universo.
- **Quantificatori:** $\forall x P(x)$ (*per ogni $x$*), $\exists x P(x)$ (*esiste almeno un $x$*), $\exists! x P(x)$ (*esiste un unico $x$*, definito da $\exists x (P(x) \wedge \forall y (P(y) \implies x = y))$).
- **Variabile vincolata** (controllata da $\forall/\exists$) vs **libera** (non controllata). **Formula aperta** (ha variabili libere) vs **chiusa/enunciato** (nessuna variabile libera, ha valore V/F definito).
- **Negazione dei quantificatori:** $\neg(\forall x P(x)) \iff \exists x (\neg P(x))$ e $\neg(\exists x P(x)) \iff \forall x (\neg P(x))$.
- **Ordine dei quantificatori:** vale sempre $\exists y \forall x \, \varphi(x, y) \implies \forall x \exists y \, \varphi(x, y)$, ma **non il viceversa**! (Es. su $\mathbb{R}$: $\forall x \exists y (y > x)$ è VERA, ma $\exists y \forall x (y > x)$ è FALSA.)

## 4) Insiemi, insieme delle parti $\mathcal{P}(S)$, operazioni e prodotto cartesiano
- Un **insieme** è una collezione di elementi distinti senza ordine né ripetizioni. $A \subseteq B \iff \forall x (x \in A \implies x \in B)$.
- **Insieme delle parti:** $\mathcal{P}(S) = \{X \mid X \subseteq S\}$ (tutti i sottoinsiemi di $S$). Quindi $X \in \mathcal{P}(S) \iff X \subseteq S$. Se $|S| = n$, allora $|\mathcal{P}(S)| = 2^n$. *Attenzione:* se $a \in S$, allora $\{a\} \in \mathcal{P}(S)$ ma $a \notin \mathcal{P}(S)$.
- **Operazioni:** unione $A \cup B$, intersezione $A \cap B$, differenza $A \setminus B$ (nota: $X \setminus Y = \emptyset \iff X \subseteq Y$), complemento $A^c = U \setminus A$, **differenza simmetrica**:
  $$A \Delta B = (A \setminus B) \cup (B \setminus A) = (A \cup B) \setminus (A \cap B)$$
  ($\Delta$ è associativa, commutativa, ha neutro $\emptyset$, e $A \Delta A = \emptyset$).
- **Prodotto cartesiano:** $A \times B = \{(a, b) \mid a \in A \wedge b \in B\}$ (coppie *ordinate*, quindi $A \times B \neq B \times A$). Cardinalità: $|A \times B| = |A| \cdot |B|$. Proprietà: $A \times B = \emptyset \iff A = \emptyset \vee B = \emptyset$.

## 5) Definizione di Partizione di un insieme $S$
Sia $S \neq \emptyset$. Una famiglia di sottoinsiemi $\mathcal{F} \subseteq \mathcal{P}(S)$ è una **partizione** di $S$ se soddisfa tre condizioni (come rompere un piatto in pezzi):
1. **Nessun blocco è vuoto:** $\forall X \in \mathcal{F}, \; X \neq \emptyset$.
2. **Blocchi a due a due disgiunti:** $\forall X, Y \in \mathcal{F}, \; X \neq Y \implies X \cap Y = \emptyset$.
3. **Ricoprimento totale:** $\bigcup_{X \in \mathcal{F}} X = S$.

*Esempio:* per $S = \{a, b, c\}$, partizioni banali $\{S\}$ e $\{\{a\},\{b\},\{c\}\}$; altra partizione $\{\{a, b\}, \{c\}\}$. *Controesempi:* $\{\{a\}, \{a, b\}, \{c\}\}$ (non disgiunti), $\{\{a, b\}\}$ (manca $c$), $\emptyset$ (non ricopre $S$).

# PARTE II — Relazioni Binarie e Funzioni

## 6) Relazioni binarie e le 6 proprietà fondamentali
Una **relazione** tra $A$ e $B$ è un sottoinsieme (grafo) $G \subseteq A \times B$; si scrive $a \mathcal{R} b \iff (a, b) \in G$. Una **relazione binaria su $A$** ha $G \subseteq A \times A$ (*totale:* $G = A \times A$; *identità:* $G = \operatorname{Diag}(A) = \{(a,a)\}$). Le **6 proprietà** di $\mathcal{R}$ su $A$ sono:
1. **Riflessiva:** $\forall x \in A, \; x \mathcal{R} x$ ($\operatorname{Diag}(A) \subseteq G$).
2. **Antiriflessiva:** $\forall x \in A, \; \neg(x \mathcal{R} x)$ ($\operatorname{Diag}(A) \cap G = \emptyset$).
3. **Simmetrica:** $\forall x, y \in A, \; x \mathcal{R} y \implies y \mathcal{R} x$.
4. **Asimmetrica:** $\forall x, y \in A, \; x \mathcal{R} y \implies \neg(y \mathcal{R} x)$ *(implica sempre antiriflessiva!)*.
5. **Antisimmetrica:** $\forall x, y \in A, \; (x \mathcal{R} y \wedge y \mathcal{R} x) \implies x = y$.
6. **Transitiva:** $\forall x, y, z \in A, \; (x \mathcal{R} y \wedge y \mathcal{R} z) \implies x \mathcal{R} z$.

*Legami utili:* simmetrica + asimmetrica $\iff G = \emptyset$; simmetrica + antisimmetrica $\iff G \subseteq \operatorname{Diag}(A)$.

## 7) Funzioni, uguaglianza, immagine, controimmagine, restrizione, identità e funzione caratteristica
- **Funzione ($f: A \to B$):** relazione di grafo $G \subseteq A \times B$ in cui ogni elemento di $A$ è collegato a **esattamente un** elemento di $B$: $\forall a \in A, \; \exists! b \in B : (a, b) \in G$ (si scrive $f(a) = b$).
- **Uguaglianza ($f = g$):** stesso dominio, stesso codominio e stessa legge ($f(x) = g(x) \; \forall x$).
- **Immagine** di $X \subseteq A$: $\vec{f}(X) = \{f(x) \mid x \in X\} \subseteq B$ ($\vec{f}(\emptyset) = \emptyset$; $\vec{f}(A) = \operatorname{Im}(f)$).
- **Controimmagine** di $Y \subseteq B$: $\overleftarrow{f}(Y) = \{x \in A \mid f(x) \in Y\} \subseteq A$ ($\overleftarrow{f}(\emptyset) = \emptyset$; $\overleftarrow{f}(B) = A$; può essere vuota anche se $Y \neq \emptyset$).
- **Restrizione ($f|_C$):** restringe il dominio a $\emptyset \neq C \subseteq A$ con stessa legge ($f$ iniettiva $\implies f|_C$ iniettiva; viceversa falso; esiste sempre una restrizione iniettiva prendendo $C = \{a\}$). **Prolungamento:** l'inverso della restrizione.
- **Funzione identità:** $\operatorname{id}_A: A \to A$, $\operatorname{id}_A(a) = a$ (sempre biettiva).
- **Funzione caratteristica ($\chi_A$):** per $A \subseteq S$, $\chi_A: S \to \{0, 1\}$ vale $1$ se $x \in A$ e $0$ se $x \notin A$ (suriettiva $\iff A \neq \emptyset, S$).

## 8) Funzioni iniettive, suriettive, biettive; equipotenza e cardinalità
Sia $f: A \to B$:
- **Iniettiva:** $\forall x_1, x_2 \in A, \; f(x_1) = f(x_2) \implies x_1 = x_2$ *(equivalente a: $\forall b \in B, \; |\overleftarrow{f}(\{b\})| \le 1$)*. Per negarla: basta trovare $x_1 \neq x_2$ con $f(x_1) = f(x_2)$.
- **Suriettiva:** $\forall b \in B, \; \exists a \in A : f(a) = b$ *(equivalente a: $\vec{f}(A) = B$, oppure $\forall b \in B, \; |\overleftarrow{f}(\{b\})| \ge 1$, oppure $\forall \emptyset \neq C \subseteq B, \; \overleftarrow{f}(C) \neq \emptyset$)*.
- **Biettiva (biunivoca):** sia iniettiva sia suriettiva *(equivalente a: $\forall b \in B, \; |\overleftarrow{f}(\{b\})| = 1$)*.
- **Equipotenza ($|A| = |B|$):** esiste una funzione biettiva $f: A \to B$.
- **Finiti vs Infiniti:** per insiemi **finiti**, $A \subseteq B$ e $|A| = |B| \implies A = B$. Per insiemi **infiniti** **NO**: possono essere equipotenti a un loro sottoinsieme proprio (es. $\mathbb{N} \subset \mathbb{Z}$ ma $|\mathbb{N}| = |\mathbb{Z}|$ tramite $f(n) = n/2$ se $n$ pari, $-(n+1)/2$ se $n$ dispari).

## 9) Composizione di funzioni $g \circ f$ e dimostrazione dell'associatività
Date $f: A \to B$ e $g: C \to D$ con $\vec{f}(A) \subseteq C$ (es. $B \subseteq C$), la **composta** è $(g \circ f): A \to D$ definita da $(g \circ f)(x) = g(f(x))$ (*prima $f$, poi $g$*).
- **Non commutativa:** in generale $g \circ f \neq f \circ g$ (es. $f(x)=x+1, g(x)=x^2$: $(x+1)^2 \neq x^2+1$).
- **Identità:** $f \circ \operatorname{id}_A = f$ e $\operatorname{id}_B \circ f = f$.
- **Associatività:** per $f: A \to B, g: B \to C, h: C \to D$, vale $(h \circ g) \circ f = h \circ (g \circ f)$.
  - **Dimostrazione:** (1) Entrambe hanno dominio $A$ e codominio $D$; (2) per ogni $x \in A$, $((h \circ g) \circ f)(x) = (h \circ g)(f(x)) = h(g(f(x))) = h((g \circ f)(x)) = (h \circ (g \circ f))(x)$. Stesso dominio, codominio e legge $\implies$ funzioni uguali. $\blacksquare$

## 10) Funzioni invertibili, Teorema di invertibilità e unicità dell'inversa (con dimostrazione)
Una funzione $f: A \to B$ è **invertibile** se esiste $f^{-1}: B \to A$ tale che $f^{-1} \circ f = \operatorname{id}_A$ e $f \circ f^{-1} = \operatorname{id}_B$.
- **Teorema di invertibilità:** $f: A \to B$ è invertibile **se e solo se** è **biettiva**.
- **Unicità dell'inversa (dimostrazione):** siano $g, h: B \to A$ due inverse di $f$ ($g \circ f = h \circ f = \operatorname{id}_A$ e $f \circ g = f \circ h = \operatorname{id}_B$). Allora:
  $$h = h \circ \operatorname{id}_B = h \circ (f \circ g) = (h \circ f) \circ g = \operatorname{id}_A \circ g = g \quad \blacksquare$$
- **Inversa sinistra/destra:** $g$ è *inversa sinistra* ($g \circ f = \operatorname{id}_A$) $\iff f$ **iniettiva**; $h$ è *inversa destra* ($f \circ h = \operatorname{id}_B$) $\iff f$ **suriettiva** (non necessariamente uniche).
- **Inversa della composizione:** $(f \circ g)^{-1} = g^{-1} \circ f^{-1}$ *(ordine invertito!)*.

# PARTE III — Strutture Algebriche

## 11) Operazioni, strutture algebriche, parti stabili e matrici
- **Operazione interna $n$-aria** su $A$: $f: A^n \to A$ (*binaria:* $A \times A \to A$, es. $+, \cdot, \cap, \Delta$; *unaria:* $A \to A$, es. $-a, A^c$). **Operazione esterna:** $S \times T \to T$ (es. prodotto per scalare).
- **Struttura algebrica:** coppia $(S, \mathcal{O})$ con sostegno $S \neq \emptyset$ e una o più operazioni.
- **Parte stabile (chiusa):** $\emptyset \neq H \subseteq S$ tale che $\forall h, k \in H, \; h * k \in H$ (es. i pari in $(\mathbb{Z}, +)$ sì; i dispari no). Una parte stabile di un semigruppo è un semigruppo (di un monoide è un monoide se contiene il neutro).
- **Matrici $M_{m,n}(K)$:** tabelle $m \times n$; trasposta $(A^T)_{ij} = a_{ji}$; somma componente per componente; prodotto righe per colonne $c_{ij} = \sum_{k=1}^n a_{ik} b_{kj}$ (associativo, **non commutativo** per $n \ge 2$, neutro $I_n$ su $M_n(\mathbb{R})$). Inversa $2 \times 2$ se $\det(A) = ad - bc \neq 0$: $A^{-1} = \frac{1}{ad-bc}\begin{pmatrix} d & -b \\ -c & a \end{pmatrix}$.

## 12) Gruppoide, semigruppo, elemento neutro (dim. unicità), monoide e Tavole di Cayley
Sia $(S, *)$ con operazione binaria interna:
- **Gruppoide:** struttura $(S, *)$ con operazione binaria interna.
- **Semigruppo:** $*$ è **associativa**: $\forall a, b, c \in S, \; (a * b) * c = a * (b * c)$ *(es. $(\mathbb{N}, +), (\mathcal{P}(S), \cap)$; controesempio $(\mathbb{Z}, -)$ e $a^b$)*.
- **Elemento neutro:** $u_L$ *a sinistra* ($u_L * a = a$), $u_R$ *a destra* ($a * u_R = a$), **neutro (bilatero)** $u$ se $\forall a \in S, \; a * u = u * a = a$.
  - **Dimostrazione unicità del neutro:** se $u_1, u_2$ sono neutri, allora $u_1 = u_1 * u_2$ (perché $u_2$ è neutro a destra) e $u_1 * u_2 = u_2$ (perché $u_1$ è neutro a sinistra), quindi $u_1 = u_2$. $\blacksquare$
- **Monoide $(S, *, u)$:** semigruppo con elemento neutro $u$. È **commutativo (abeliano)** se $a * b = b * a \; \forall a, b$ *(es. $(\mathbb{Z}, \cdot, 1), (\mathcal{P}(S), \cap, S)$; non commutativi: $(M_n(\mathbb{R}), \cdot, I_n)$ e $(A^A, \circ, \operatorname{id}_A)$)*.
- **Tavola di Cayley** (per strutture finite): tabella $n \times n$ con $s_i * s_j$ in cella $(i, j)$. Si leggono subito: **commutatività** (simmetrica rispetto alla diagonale), **neutro** (riga e colonna identiche all'intestazione), **inversi** (celle col neutro), **cancellabilità** (nessuna ripetizione nella riga/colonna dell'elemento).

## 13) Elementi simmetrizzabili (invertibili), unicità dell'inverso e gruppo $U(S)$ (con dimostrazioni)
In un monoide $(S, *, u)$, un elemento $a \in S$ è **simmetrizzabile (o invertibile)** se esiste $a' \in S$ (*inverso/simmetrico*) tale che $a * a' = a' * a = u$ *(solo $a * a' = u$: destro; solo $a' * a = u$: sinistro)*. Indichiamo con $U(S) = \{a \in S \mid \exists a' \in S : a * a' = a' * a = u\}$ l'insieme degli invertibili (sempre non vuoto perché $u \in U(S)$).
- **Dimostrazione unicità dell'inverso:** siano $a', a''$ due inversi di $a$. Allora:
  $$a' = a' * u = a' * (a * a'') = (a' * a) * a'' = u * a'' = a'' \quad \blacksquare$$
- **Teorema: $(U(S), *)$ è un gruppo (dimostrazione):**
  1. *Chiusura:* se $a, b \in U(S)$ con inversi $a', b'$, allora $(a * b) * (b' * a') = a * (b * b') * a' = a * u * a' = u$ e $(b' * a') * (a * b) = b' * (a' * a) * b = b' * u * b = u$. Dunque $a * b \in U(S)$ con inverso $b' * a'$.
  2. *Associatività* ereditata da $S$; *neutro* $u \in U(S)$; *inverso* di $a \in U(S)$ è $a' \in U(S)$ per simmetria della definizione. $\blacksquare$
- *Esempi:* $U(\mathbb{Z}, \cdot) = \{1, -1\}$, $U(\mathbb{Q}, \cdot) = \mathbb{Q}^*$, $U(\mathcal{P}(S), \cap) = \{S\}$, $U(\mathcal{P}(S), \Delta) = \mathcal{P}(S)$, $U(M_n(\mathbb{R}), \cdot) = GL_n(\mathbb{R})$.

## 14) Elementi cancellabili, teorema "simmetrizzabile $\implies$ cancellabile" e strutture finite (con dimostrazioni)
In $(S, *)$, $a \in S$ è **cancellabile a sinistra** se $\forall b, c, \; a * b = a * c \implies b = c$; **a destra** se $b * a = c * a \implies b = c$; **cancellabile** se lo è da entrambi i lati.
- **Teorema: in un monoide $(S, *, u)$, se $a$ è simmetrizzabile (invertibile) allora $a$ è cancellabile.**
  - **Dimostrazione (sx):** da $a * b = a * c$, moltiplico a sinistra per l'inverso $a'$: $a' * (a * b) = a' * (a * c) \stackrel{\text{assoc.}}{\implies} (a' * a) * b = (a' * a) * c \implies u * b = u * c \implies b = c$. *(Analogo a destra.)* $\blacksquare$
  - **Viceversa FALSO!** In $(\mathbb{Z}, \cdot, 1)$, $2$ è cancellabile ($2b = 2c \implies b = c$) ma **non** è invertibile ($1/2 \notin \mathbb{Z}$).
- **Strutture finite (teorema e dimostrazione):** in una struttura **finita** $(S, *)$, $a$ è cancellabile a destra $\iff$ la funzione $f_a(x) = x * a$ è **iniettiva** $\iff$ (essendo $S$ finito) $f_a$ è **biettiva**.
  - *Dim.:* $a$ canc. a dx $\iff (\forall x, y, \; x*a = y*a \implies x = y) \iff f_a$ iniettiva $\iff$ ($S$ finito) $f_a$ biettiva. $\blacksquare$

## 15) Gruppi, gruppi abeliani e Gruppo Simmetrico $S_n$
- **Gruppo $(G, *)$:** un monoide in cui **ogni** elemento è invertibile ($U(G) = G$), cioè: (1) associativa, (2) esiste neutro $u$, (3) ogni $a \in G$ ha inverso $a' \in G$. È **abeliano** se $*$ è anche commutativa.
  - *Abeliani:* $(\mathbb{Z}, +), (\mathbb{Q}^*, \cdot), (\mathcal{P}(S), \Delta)$. *Non abeliani:* $GL_n(\mathbb{R})$ ($n \ge 2$), $S_n$ ($n \ge 3$).
- **Gruppo Simmetrico $S_n$:** insieme $B(S)$ delle **permutazioni** (funzioni biettive $f: S \to S$ con $|S| = n$) rispetto alla composizione $\circ$. Cardinalità: $|S_n| = n!$.
  - **Teorema di decomposizione in cicli disgiunti:** ogni $\sigma \in S_n$ si scrive in modo unico (a meno dell'ordine) come composizione di cicli disgiunti (i punti fissi si omettono). Es.: $\sigma = (1\,2\,4)(3\,7)$.
  - **Inversa:** l'inversa del ciclo $(c_1 c_2 \dots c_k)$ si legge al contrario $(c_1 c_k \dots c_2)$; poiché cicli disgiunti commutano, $((1\,7\,4\,3)(2\,5))^{-1} = (1\,3\,4\,7)(2\,5)$.

## 16) Omomorfismo tra strutture algebriche
Date $(S, *)$ e $(T, \perp)$, una funzione $f: S \to T$ è un **omomorfismo** se preserva l'operazione:
$$\forall a, b \in S, \qquad f(a * b) = f(a) \perp f(b)$$
*Esempio:* $f: (\mathbb{N}, +) \to (\mathbb{N}, \cdot)$ con $f(a) = 2^a$ è omomorfismo ($2^{a+b} = 2^a \cdot 2^b$). *Controesempio:* $f: (\mathbb{N}, +) \to (\mathbb{N}, +)$ con $f(a) = 2^a$ non lo è ($2^{1+2} = 8 \neq 2+4$).

## 17) Anelli, tipi di anelli, sottoanelli e dimostrazione di $a \cdot 0_A = 0_A$
Una struttura $(A, +, \cdot)$ è un **anello** se:
1. $(A, +)$ è un **gruppo abeliano** (neutro $0_A$, opposto $-a$);
2. $(A, \cdot)$ è un **semigruppo** ($\cdot$ associativa);
3. valgono le **distributive** destra e sinistra: $a(b+c) = ab + ac$ e $(b+c)a = ba + ca$.
- **Commutativo** se $ab = ba$; **unitario** se esiste unità $1_A$ ($a \cdot 1_A = 1_A \cdot a = a$).
- **Sottoanello:** $\emptyset \neq B \subseteq A$ chiuso per sottrazione ($b_1 - b_2 \in B$) e prodotto ($b_1 b_2 \in B$), così $(B, +)$ è gruppo abeliano e $(B, \cdot)$ semigruppo. *(Nota: $1_B$ può essere diversa da $1_A$, es. $\begin{pmatrix} a & 0 \\ 0 & 0 \end{pmatrix}$ in $M_2(\mathbb{R})$.)*
- **Proprietà dello zero ($a \cdot 0_A = 0_A \cdot a = 0_A$) — Dimostrazione:**
  1. $a \cdot 0_A = a \cdot (0_A + 0_A) \stackrel{\text{distr.}}{=} a \cdot 0_A + a \cdot 0_A$.
  2. Scrivendo il lato sinistro come $0_A + a \cdot 0_A$ e cancellando $a \cdot 0_A$ nel gruppo $(A, +)$ si ottiene $0_A = a \cdot 0_A$. *(Analogo per $0_A \cdot a = 0_A$.)* $\blacksquare$

## 18) Definizione di Divisore dello Zero e legame con la cancellabilità (con dimostrazione)
In un anello $(A, +, \cdot)$, un elemento **$a \neq 0_A$** è **divisore dello zero** se esiste **$b \neq 0_A$** tale che $a \cdot b = 0_A$ *(sinistro)* oppure $b \cdot a = 0_A$ *(destro)*. *(Lo zero $0_A$ NON è divisore dello zero!)*
*Esempi:* in $(\mathcal{P}(S), \Delta, \cap)$ tutti i sottoinsiemi propri non vuoti ($A \cap (S \setminus A) = \emptyset$); in $M_2(\mathbb{R})$, $\begin{pmatrix} 1 & 0 \\ 0 & 0 \end{pmatrix}\begin{pmatrix} 0 & 0 \\ 0 & 1 \end{pmatrix} = O$.

**Teorema:** $a \neq 0_A$ è divisore dello zero $\iff a$ **non** è cancellabile rispetto a $\cdot$.
- **($\implies$):** se $ab = 0_A$ con $b \neq 0_A$, allora $ab = a \cdot 0_A$; se $a$ fosse cancellabile verrebbe $b = 0_A$, assurdo.
- **($\Longleftarrow$):** se $a \neq 0_A$ non è cancellabile (es. a sx), esistono $b \neq c$ con $ab = ac \implies ab - ac = 0_A \implies a(b - c) = 0_A$. Posto $d = b - c \neq 0_A$, si ha $ad = 0_A$, quindi $a$ è divisore dello zero. $\blacksquare$

## 19) Elementi nilpotenti e dimostrazione: nilpotente non nullo $\implies$ divisore dello zero
In un anello $A$, $a \in A$ è **nilpotente** se $\exists n \ge 1 : a^n = 0_A$ *(es. $\begin{pmatrix} 0 & 0 \\ 1 & 0 \end{pmatrix}^2 = O$; $0_A$ è sempre nilpotente)*.
- **Dimostrazione ($a \neq 0_A$ nilpotente $\implies$ divisore dello zero):** sia $n \ge 1$ il **minimo** intero positivo tale che $a^n = 0_A$. Poiché $a \neq 0_A$, deve essere $n \ge 2$, quindi per minimalità $a^{n-1} \neq 0_A$. Ma $a \cdot a^{n-1} = a^n = 0_A$: dunque $a$ è divisore dello zero. $\blacksquare$
- *Viceversa falso:* in $(\mathcal{P}(S), \Delta, \cap)$ con $|S| \ge 2$ ci sono divisori dello zero, ma $A^n = A$ quindi solo $\emptyset$ è nilpotente.

## 20) Definizione di Caratteristica di un anello unitario ($\operatorname{char}(A)$)
Sia $(A, +, \cdot)$ un anello unitario con unità $1_A$. La **caratteristica $\operatorname{char}(A)$** è:
- il **più piccolo intero positivo $m \ge 1$** tale che $m \cdot 1_A = \underbrace{1_A + \dots + 1_A}_{m \text{ volte}} = 0_A$;
- oppure **$0$** se $n \cdot 1_A \neq 0_A$ per ogni $n \ge 1$.

*Esempi:* $\operatorname{char}(\mathbb{Z}) = \operatorname{char}(\mathbb{Q}) = \operatorname{char}(\mathbb{R}) = \operatorname{char}(\mathbb{C}) = 0$; $\operatorname{char}(\mathbb{Z}_m) = m$; $\operatorname{char}(\mathbb{Z}_m \times \mathbb{Z}_n) = \operatorname{mcm}(m, n)$; negli **anelli booleani unitari** è **$1$** se banale ($1_A = 0_A$, es. $\mathcal{P}(\emptyset)$) oppure **$2$** se $|A| \ge 2$ ($1_A + 1_A = 0_A$, es. $\mathcal{P}(S)$ con $S \neq \emptyset$).

## 21) Domini di integrità, corpi, campi (dim. Campo $\implies$ Dominio), Wedderburn e spazi vettoriali
- **Dominio di integrità (anello integro):** anello commutativo, unitario ($1_A \neq 0_A$) e **privo di divisori dello zero** ($\forall a, b, \; ab = 0_A \implies a = 0_A \vee b = 0_A$). *Es.:* $\mathbb{Z}, \mathbb{Q}, \mathbb{R}, \mathbb{C}$.
- **Corpo:** anello unitario ($1_K \neq 0_K$) in cui $(K^*, \cdot)$ è un gruppo (ogni $a \neq 0_K$ è invertibile).
- **Campo:** corpo **commutativo** (cioè anello commutativo unitario $1_K \neq 0_K$ in cui ogni $a \neq 0_K$ è invertibile). *Es.:* $\mathbb{Q}, \mathbb{R}, \mathbb{C}, \mathbb{Z}_p$ ($p$ primo). *Controesempio:* $\mathbb{Z}$ è dominio ma non campo.
- **Dimostrazione (ogni Campo è Dominio di Integrità):** se $ab = 0_K$ con $a \neq 0_K$, esiste $a^{-1}$; moltiplicando a sinistra per $a^{-1}$ si ha $a^{-1}ab = a^{-1} \cdot 0_K \implies b = 0_K$. Quindi niente divisori dello zero. $\blacksquare$
- **Teorema di Wedderburn:** ogni corpo finito è un campo (commutativo).
- **$K$-spazio vettoriale $(V, +, \cdot)$:** $(V, +)$ gruppo abeliano + prodotto esterno $K \times V \to V$ che soddisfa associatività mista $\alpha(\beta v) = (\alpha\beta)v$, le due distributive $(\alpha+\beta)v = \alpha v + \beta v$ e $\alpha(u+v) = \alpha u + \alpha v$, e $1_K \cdot v = v$. *Es.:* $K^n, M_{m,n}(K)$.

<!-- DIAGRAM:GERARCHIA -->
```text
1 OP:  Gruppoide ─(assoc.)─> Semigruppo ─(neutro)─> Monoide ─(inversi)─> Gruppo ─(comm.)─> Gruppo Abeliano
2 OP:  Anello ─┬─(+ unità 1)──> Anello Unitario ─(a≠0 inv.)─> Corpo ─────────(· comm.)──┐
               └─(+ · comm.)──> Anello Commutativo ─(1≠0, no div.0)─> Dominio ─(a≠0 inv.)┴─> CAMPO
```

# PARTE IV — Induzione, Aritmetica in $\mathbb{Z}$, Bézout, FTA e Combinatoria

## 22) Insiemi ben ordinati e Principio del Buon Ordinamento
- **Insieme ben ordinato:** un poset $(S, \le)$ in cui **ogni sottoinsieme non vuoto** $X \subseteq S$ ha un **minimo**.
- **Principio del Buon Ordinamento:** $(\mathbb{N}, \le)$ è ben ordinato.
- **Ogni insieme ben ordinato è totalmente ordinato (dim.):** per ogni $a, b \in S$, l'insieme non vuoto $\{a, b\}$ ha un minimo; se è $a$ allora $a \le b$, se è $b$ allora $b \le a$. $\blacksquare$
- *Viceversa falso:* $(\mathbb{Z}, \le)$ e $(\mathbb{Q}^+, \le)$ sono totalmente ordinati ma **non** ben ordinati ($\mathbb{Z}$ e $\{1/n \mid n \ge 1\}$ non hanno minimo).

## 23) Principio di Induzione — Forma 1 (Debole/Standard) con dimostrazioni classiche
Sia $P(n)$ un predicato su $\mathbb{N}_b = \{n \in \mathbb{N} \mid n \ge b\}$. Se valgono:
1. **Base:** $P(b)$ è vera;
2. **Passo induttivo:** $\forall n \in \mathbb{N}_b, \; P(n) \implies P(n+1)$ *(assunta $P(n)$, provo $P(n+1)$)*;

allora $\forall n \in \mathbb{N}_b, \; P(n)$ è vera. *(Analogia del domino: cade la prima tessera, e ognuna fa cadere la successiva.)*

**Tre dimostrazioni classiche del corso:**
- **Somma $1 + 2 + \dots + n = \frac{n(n+1)}{2}$ ($n \ge 1$):** *Base ($n=1$):* $1 = \frac{1 \cdot 2}{2}$. *Passo:* $(1+\dots+n)+(n+1) \stackrel{\text{ip.}}{=} \frac{n(n+1)}{2} + (n+1) = \frac{(n+1)(n+2)}{2}$. $\blacksquare$
- **Cardinalità $|\mathcal{P}(S)| = 2^n$ per $|S| = n$:** *Base ($n=0$):* $|\mathcal{P}(\emptyset)| = |\{\emptyset\}| = 1 = 2^0$. *Passo:* se $|S|=n+1$ e $T = S \setminus \{a_{n+1}\}$, i sottoinsiemi di $S$ senza $a_{n+1}$ sono $\mathcal{P}(T)$ ($2^n$ per ipotesi); quelli con $a_{n+1}$ sono in biiezione con $\mathcal{P}(T)$ togliendo $a_{n+1}$ (altri $2^n$). Totale: $2^n + 2^n = 2^{n+1}$. $\blacksquare$
- **$n! \ge 2^n$ (vale per $n=0$ e $n \ge 4$):** *Base ($n=4$):* $24 \ge 16$. *Passo ($k \ge 4$):* $(k+1)! = (k+1)k! \ge (k+1)2^k > 2 \cdot 2^k = 2^{k+1}$ (perché $k+1 \ge 5 > 2$). $\blacksquare$

## 24) Principio di Induzione — Forma 2 (Forte) e confronto con la Forma 1
Sia $P(n)$ su $\mathbb{N}_b$. Se valgono: (1) **Base:** $P(b)$ vera; (2) **Passo induttivo forte:** per ogni $n > b$, se $P(i)$ è vera per **tutti** gli $i$ con $b \le i < n$, allora $P(n)$ è vera; **allora** $\forall n \in \mathbb{N}_b, \; P(n)$ è vera.
*(Forma compatta con $M_t = \{x \in \mathbb{N}_b \mid x < t\}$: $\forall t \in \mathbb{N}_b\big((\forall x \in M_t, P(x)) \implies P(t)\big) \implies \forall n \in \mathbb{N}_b, P(n)$.)*
- **Differenza:** nella Forma 1 per provare $P(n+1)$ usi **solo $P(n)$**; nella Forma 2 per provare $P(n)$ puoi usare **tutti i precedenti** $P(b), \dots, P(n-1)$ (fondamentale in Divisione Euclidea e FTA). **Le due forme sono logicamente equivalenti** (entrambe derivano dal Buon Ordinamento).

## 25) Divisibilità, elementi associati, divisori banali/propri, MCD, mcm e numeri primi
- **Divisibilità ($b \mid a$):** in un anello $A$, $\exists c \in A : a = b \cdot c$ *(nota: $0 \mid 0$, unico multiplo di $0$ è $0$)*. **Proprietà:** se $a \mid x$ e $a \mid y$, allora $a \mid (hx + ky)$ *(dim.: $hx+ky = h(x_1 a)+k(y_1 a) = (hx_1+ky_1)a$)*.
- **Associati ($x \sim y$):** in anello commutativo unitario, $\exists u \in U(A) : x = u \cdot y$. In $\mathbb{Z}$ ($U(\mathbb{Z}) = \{1, -1\}$): $x \sim y \iff x = \pm y \iff (x \mid y \wedge y \mid x)$ *(dim.: $b = b_1 a, a = a_1 b \implies a = (a_1 b_1)a$; per $a \neq 0$, cancellando, $a_1 b_1 = 1 \implies a_1, b_1 = \pm 1$)*.
- **Divisori banali** di $a$: gli associati di $a$ e gli invertibili ($\{1,-1,a,-a\}$ in $\mathbb{Z}$). Gli altri sono **propri**.
- **$\operatorname{MCD}(a, b)$:** $e \in \mathbb{Z}$ tale che (1) $e \mid a, e \mid b$ e (2) $\forall x, (x \mid a \wedge x \mid b) \implies x \mid e$. Convenzione: quello positivo.
- **$\operatorname{mcm}(a, b)$:** $m \in \mathbb{Z}$ tale che (1) $a \mid m, b \mid m$ e (2) $\forall x, (a \mid x \wedge b \mid x) \implies m \mid x$. Convenzione: quello positivo.
- **Numero primo:** $p \in \mathbb{Z} \setminus \{0, 1, -1\}$ i cui unici divisori sono quelli banali $\{1, -1, p, -p\}$.

## 26) Teorema della Divisione Euclidea in $\mathbb{Z}$ (con dimostrazione) e Algoritmo di Euclide
**Enunciato:** Per ogni $m, n \in \mathbb{Z}$ con $n \neq 0$, esistono **unici** $q, r \in \mathbb{Z}$ tali che:
$$m = n \cdot q + r \qquad \text{con } 0 \le r < |n|$$
*(Es. con negativo: $-17 = 5(-4) + 3$, resto $r = 3 \ge 0$, MAI negativo!)*

- **Dimostrazione Esistenza** ($m \ge 0, n > 0$, per **induzione forte** su $m$):
  1. *Base ($0 \le m < n$):* scelgo $q = 0, r = m$. Vale $m = n \cdot 0 + m$ con $0 \le r < n$.
  2. *Passo ($m \ge n$):* pongo $\bar{m} = m - n$, così $0 \le \bar{m} < m$. Per ipotesi induttiva forte, $\bar{m} = n\bar{q} + \bar{r}$ con $0 \le \bar{r} < n$. Sostituendo $m - n = n\bar{q} + \bar{r}$ ottengo $m = n(\bar{q}+1) + \bar{r}$. Posti $q = \bar{q}+1, r = \bar{r}$, fatto.
- **Dimostrazione Unicità** (per ogni $m, n \neq 0$):
  1. Se $m = n q_1 + r_1 = n q_2 + r_2$ con $0 \le r_1, r_2 < |n|$, sottraendo ottengo $n(q_1 - q_2) = r_2 - r_1$.
  2. Dalle disuguaglianze sui resti segue $-|n| < r_2 - r_1 < |n|$.
  3. L'unico multiplo di $n$ strettamente tra $-|n|$ e $|n|$ è $0$: dunque $r_2 - r_1 = 0 \implies r_1 = r_2$.
  4. Allora $n(q_1 - q_2) = 0$ e, poiché $n \neq 0$, segue $q_1 = q_2$. $\blacksquare$
- **Algoritmo di Euclide per $\operatorname{MCD}(a, b)$:** si divide $a$ per $b$ ($r_1$), poi $b$ per $r_1$ ($r_2$), poi $r_1$ per $r_2$... I resti $r_1 > r_2 > \dots \ge 0$ decrescono fino a $0$; **l'ultimo resto non nullo** è $\operatorname{MCD}(a, b)$.

## 27) Teorema di Bézout: i 4 enunciati, dimostrazione completa e Algoritmo Esteso di Euclide
Siano $a, b \in \mathbb{Z}$ non entrambi nulli e $d = \operatorname{MCD}(a, b)$. I **4 enunciati** sono:
1. **Identità di Bézout:** esistono $x, y \in \mathbb{Z}$ tali che $d = ax + by$.
2. **Combinazioni lineari:** $\{\alpha a + \beta b \mid \alpha, \beta \in \mathbb{Z}\} = d\mathbb{Z} = \{dk \mid k \in \mathbb{Z}\}$.
3. **Equazione diofantea:** $ax + by = c$ ha soluzioni intere $(x, y) \iff d \mid c$.
4. **Coprimalità:** $\operatorname{MCD}(a, b) = 1 \iff \exists x, y \in \mathbb{Z} : ax + by = 1$.

**Dimostrazione del punto 1 (Buon Ordinamento + Divisione Euclidea):**
1. Considero $S = \{as + bt \mid s, t \in \mathbb{Z}, \; as + bt > 0\}$.
2. **$S \neq \emptyset$:** siccome $a, b$ non sono entrambi nulli (diciamo $a \neq 0$), $|a| = a(\pm 1) + b \cdot 0 > 0$, quindi $|a| \in S$.
3. **Esiste il minimo $d \in S$:** per il *Principio del Buon Ordinamento*, $S \subseteq \mathbb{Z}^+$ ha un minimo $d = ax + by > 0$.
4. **$d \mid a$ e $d \mid b$:** divido $a$ per $d$ (Divisione Euclidea): $a = dq + r$ con $0 \le r < d$. Sostituendo $d = ax + by$:
   $$r = a - (ax + by)q = a(1 - xq) + b(-yq)$$
   Se fosse $r > 0$, allora $r \in S$ con $r < d$, **assurdo** contro la minimalità di $d$! Quindi $r = 0$, cioè $d \mid a$ *(identico per $d \mid b$)*.
5. **$d$ è il massimo comun divisore:** se $c \mid a$ e $c \mid b$ ($a = ck_1, b = ck_2$), allora $d = ck_1 x + ck_2 y = c(k_1 x + k_2 y)$, quindi $c \mid d$. Dunque $d = \operatorname{MCD}(a, b) = ax + by$. $\blacksquare$

**Dimostrazione rapida punti 2, 3, 4:** (2) Poiché $d \mid a, b$, ogni $\alpha a + \beta b \in d\mathbb{Z}$; viceversa da $d = ax + by$ moltiplicando per $k$ si ha $dk = (kx)a + (ky)b$. (3) $ax + by = c$ ha soluzioni $\iff c \in d\mathbb{Z} \iff d \mid c$. (4) Caso particolare del punto 3 con $c = 1$: $d \mid 1 \iff d = 1$. $\blacksquare$
- **Algoritmo Esteso di Euclide (cosa scrivere sul foglio):** prima dividi in discesa fino all'ultimo resto non nullo $d$, poi risali a ritroso sostituendo i resti.
  *Esempio lampo ($\operatorname{MCD}(19, 15) = 1$, da Lezione 16):*
  - *Discesa:* $19 = 1 \cdot 15 + 4 \implies 4 = 19 - 15$; $15 = 3 \cdot 4 + 3 \implies 3 = 15 - 3 \cdot 4$; $4 = 1 \cdot 3 + \mathbf{1} \implies 1 = 4 - 3$; $3 = 3 \cdot 1 + 0$.
  - *Risalita:* $1 = 4 - 3 = 4 - (15 - 3 \cdot 4) = 4 \cdot 4 - 15 = 4(19 - 15) - 15 = \mathbf{4} \cdot 19 + (\mathbf{-5}) \cdot 15$. Quindi $x = 4, y = -5$.

## 28) Conseguenze del Teorema di Bézout (inclusa conseguenza sul mcm) e Lemma di Euclide (con dimostrazione)
1. **Conseguenza sul mcm:** per ogni $a, b \in \mathbb{Z}$ vale $|a \cdot b| = \operatorname{MCD}(a, b) \cdot \operatorname{mcm}(a, b)$ *(quindi $\operatorname{mcm}(a, b) = \frac{|a \cdot b|}{\operatorname{MCD}(a, b)}$, e se $a, b$ sono coprimi $\operatorname{mcm}(a, b) = |a \cdot b|$)*.
2. **Equazioni diofantee lineari $ax + by = c$:** risolubile $\iff d = \operatorname{MCD}(a, b) \mid c$.
3. **Coprimalità:** $\operatorname{MCD}(a, b) = 1 \iff \exists x, y : ax + by = 1$; se $p$ è primo, $\operatorname{MCD}(a, p) = 1 \iff p \nmid a$.
4. **Lemma di Euclide:** *se $p$ è primo e $p \mid (a \cdot b)$, allora $p \mid a$ oppure $p \mid b$.*
   - **Dimostrazione (con Bézout):**
     1. Se $p \mid a$ la tesi è già vera.
     2. Se $p \nmid a$, poiché $p$ è primo i suoi unici divisori positivi sono $1$ e $p$, quindi $\operatorname{MCD}(p, a) = 1$.
     3. Per Bézout esistono $x, y \in \mathbb{Z}$ tali che $px + ay = 1$.
     4. Moltiplicando per $b$: $pxb + aby = b$.
     5. $p$ divide $pxb$ (contiene $p$) e divide $aby$ (perché per ipotesi $p \mid ab$); dunque $p$ divide la loro somma, cioè $p \mid b$. $\blacksquare$
   - *(Controesempio con numero non primo: $6 \mid 3 \cdot 4 = 12$ ma $6 \nmid 3$ e $6 \nmid 4$.)*

## 29) Teorema Fondamentale dell'Aritmetica (FTA) con dimostrazione completa
**Enunciato:** Ogni intero $a \in \mathbb{Z} \setminus \{0, 1, -1\}$ (in particolare ogni $n \ge 2$) è primo oppure si scrive in modo **unico** (a meno dell'ordine dei fattori e dei segni $\pm$) come prodotto di numeri primi: $a = (\pm 1) p_1^{e_1} \cdots p_k^{e_k}$.

**Dimostrazione (per $n \ge 2$):**
- **1. Esistenza (Induzione Forte):**
  1. *Base ($n=2$):* $2$ è primo, vero.
  2. *Passo ($n > 2$):* assumo la tesi per tutti i $k$ con $2 \le k < n$. Se $n$ è primo ho finito; se $n$ è composto, $n = a \cdot b$ con $2 \le a, b < n$. Per ipotesi induttiva forte sia $a$ sia $b$ sono prodotti di primi, quindi lo è anche $n = a \cdot b$.
- **2. Unicità (per assurdo con Buon Ordinamento e Lemma di Euclide):**
  1. Supponiamo per assurdo che l'insieme $X$ degli interi $\ge 2$ con due fattorizzazioni distinte (a meno dell'ordine) sia non vuoto.
  2. Per il *Buon Ordinamento*, $X$ ha un minimo $m = p_1 p_2 \cdots p_r = q_1 q_2 \cdots q_s$.
  3. Poiché $p_1 \mid m = q_1 \cdots q_s$, per il *Lemma di Euclide* $p_1$ divide un qualche $q_j$ (riordinando, $p_1 \mid q_1$).
  4. Essendo $p_1, q_1$ entrambi primi positivi, segue $p_1 = q_1$.
  5. Dividendo per $p_1$, il numero $m' = m/p_1 = p_2 \cdots p_r = q_2 \cdots q_s$ è strettamente minore di $m$ (e $\ge 2$, altrimenti $m = p_1 = q_1$ e le fattorizzazioni coinciderebbero) ma ha ancora due fattorizzazioni distinte: $m' \in X$, **assurdo** contro la minimalità di $m$! Dunque $X = \emptyset$. $\blacksquare$

## 30) Dimostrazione che l'insieme dei numeri primi è infinito *(Nota sulle fonti)*
> **Nota trasparente:** Questa dimostrazione (Teorema di Euclide) compare nelle segnalazioni orali degli studenti ma **non è presente in nessun file** dentro `Prof-MariaRosariaCelentani/`. Per rispettare il vincolo di non aggiungere contenuto esterno alle dispense, non viene inventata qui: recuperala dagli appunti/libro di testo della docente.

## 31) Funzione toziente di Eulero $\varphi(n)$, Teorema di Fermat-Eulero e Piccolo Teorema di Fermat
- **Funzione $\varphi(n)$:** conta gli interi $1 \le k \le n$ coprimi con $n$, cioè $\varphi(n) = |U(\mathbb{Z}_n)|$.
  - **Formule:** $\varphi(p) = p - 1$ ($p$ primo); $\varphi(p^k) = p^k - p^{k-1} = p^{k-1}(p-1)$; se $\operatorname{MCD}(a, b) = 1$, $\varphi(ab) = \varphi(a)\varphi(b)$ *(es. $\varphi(24) = \varphi(2^3)\varphi(3) = 4 \cdot 2 = 8$)*.
- **Teorema di Fermat-Eulero:** se $\operatorname{MCD}(a, n) = 1$ ($n \ge 1$), allora $a^{\varphi(n)} \equiv 1 \pmod n$.
- **Piccolo Teorema di Fermat:** se $p$ è primo e $p \nmid a$, allora $a^{p-1} \equiv 1 \pmod p$. **Corollario:** $\forall a \in \mathbb{Z}$, $a^p \equiv a \pmod p$.

## 32) Coefficiente binomiale $\binom{n}{k}$, uso con gli insiemi e identità combinatorie (con dimostrazioni)
- **Definizione:** per $0 \le k \le n$ (con $0! = 1$), $\binom{n}{k} = \frac{n!}{k!(n-k)!}$. Proprietà: $\binom{n}{0} = \binom{n}{n} = 1$; $\binom{n}{1} = \binom{n}{n-1} = n$; simmetria $\binom{n}{k} = \binom{n}{n-k}$.
- **A cosa serve con gli insiemi:** **conta esattamente quanti sottoinsiemi di cardinalità $k$** possiede un insieme $S$ di $n$ elementi!
- **1. Identità di Pascal ($\binom{n}{k} + \binom{n}{k-1} = \binom{n+1}{k}$ per $1 \le k \le n$) — Dim.:**
  $$\frac{n!}{k!(n-k)!} + \frac{n!}{(k-1)!(n-k+1)!} = \frac{n!(n-k+1) + n!\,k}{k!(n-k+1)!} = \frac{n!(n+1)}{k!(n+1-k)!} = \binom{n+1}{k} \quad \blacksquare$$
- **2. Numero di sottoinsiemi di cardinalità $k$ di $|S| = n$ è $\binom{n}{k}$ — Dim. (induzione su $n$):**
  *Base ($n=0$):* solo $\emptyset$ di cardinalità $0$, $\binom{0}{0}=1$. *Passo ($|T| = n+1$, fisso $a \in T$, $S' = T \setminus \{a\}$):* per $1 \le k \le n$, i sottoinsiemi di $T$ di taglia $k$ sono o senza $a$ (sottoinsiemi di $S'$ di taglia $k$: $\binom{n}{k}$ per ipotesi) oppure con $a$ (unione di $\{a\}$ con sottoinsieme di $S'$ di taglia $k-1$: $\binom{n}{k-1}$). Totale: $\binom{n}{k} + \binom{n}{k-1} \stackrel{\text{Pascal}}{=} \binom{n+1}{k}$. $\blacksquare$
- **3. Corollario (somma dei binomiali):** $\sum_{k=0}^n \binom{n}{k} = |\mathcal{P}(S)| = 2^n$.
- **4. Applicazioni iniettive** $f: S \to T$ ($|S|=n \le |T|=m$): sono $\frac{m!}{(m-n)!} = m(m-1)\cdots(m-n+1)$ *(dim. per induzione su $n$: per l'$(n+1)$-esimo elemento ci sono $m$ scelte, poi per gli altri $n$ verso $T \setminus \{b_i\}$ ci sono $(m-1)\cdots(m-n)$ modi)*. Se $n = m$, le **biettive** sono $n!$.
- **5. Binomio di Newton:** $(a+b)^n = \sum_{k=0}^n \binom{n}{k} a^{n-k} b^k$ *(si dimostra per induzione su $n$ moltiplicando $(a+b)^n$ per $(a+b)$ e applicando l'Identità di Pascal)*.

# PARTE V — Relazioni di Equivalenza, Congruenze e $\mathbb{Z}_m$

## 33) Definizione di Relazione di Equivalenza (con esempi e costruzione di $\mathbb{Q}$)
Una relazione binaria $\mathcal{R}$ (o $\sim$) su $S \neq \emptyset$ è di **equivalenza** se è:
1. **Riflessiva:** $\forall x \in S, \; x \mathcal{R} x$;
2. **Simmetrica:** $\forall x, y \in S, \; x \mathcal{R} y \implies y \mathcal{R} x$;
3. **Transitiva:** $\forall x, y, z \in S, \; (x \mathcal{R} y \wedge y \mathcal{R} z) \implies x \mathcal{R} z$.

*Esempi:* totale ($S \times S$), identità ($=$), stessa parità su $\mathbb{Z}$ ($x+y$ pari), stesso valore assoluto $|a|=|b|$, e **costruzione di $\mathbb{Q}$** su $\mathbb{Z} \times \mathbb{Z}^*$: $(a, b)\mathcal{R}(c, d) \iff ad = bc$ (verifica R, S, T usando cancellatività di $d \neq 0$ in $\mathbb{Z}$).

## 34) Definizione di Classe di Equivalenza (3 proprietà) e Insieme Quoziente $S/\mathcal{R}$
- **Classe di equivalenza di $a \in S$:** $[a]_{\mathcal{R}} = \{x \in S \mid x \mathcal{R} a\}$ (*$a$ è detto rappresentante*).
  - **Le 3 proprietà fondamentali:** (1) $[a]_{\mathcal{R}} \neq \emptyset$ (perché $a \in [a]_{\mathcal{R}}$ per riflessività); (2) due classi o **coincidono** ($[a] = [b] \iff a \mathcal{R} b$) o sono **disgiunte** ($[a] \cap [b] = \emptyset$); (3) l'unione di tutte le classi dà $S$: $\bigcup_{a \in S} [a]_{\mathcal{R}} = S$.
- **Insieme quoziente:** l'insieme di tutte le classi di equivalenza distinte: $S/\mathcal{R} = \{[a]_{\mathcal{R}} \mid a \in S\} \subseteq \mathcal{P}(S)$.
  - *Es.:* su $\{1,2,3,4,5,6\}$ con stessa parità, $[1] = \{1,3,5\}$, $[2] = \{2,4,6\}$, quoziente $A/\sim \, = \{[1], [2]\}$.

## 35) Teorema Fondamentale sulle Relazioni di Equivalenza e Partizioni (con dimostrazione completa)
**Enunciato:** Sia $S \neq \emptyset$. Esiste una **corrispondenza biunivoca** tra le relazioni di equivalenza su $S$ e le partizioni di $S$:
- *(i)* Ogni relazione di equivalenza $\mathcal{R}$ induce la partizione $S/\mathcal{R} = \{[a]_{\mathcal{R}} \mid a \in S\}$.
- *(ii)* Ogni partizione $\mathcal{F}$ induce la relazione di equivalenza $x \mathcal{R}_{\mathcal{F}} y \iff \exists A \in \mathcal{F} : x \in A \wedge y \in A$ *(stesso blocco)*.
- *(iii)* Le due costruzioni sono l'una l'inversa dell'altra ($S/\mathcal{R}_{\mathcal{F}} = \mathcal{F}$ e $\mathcal{R}_{S/\mathcal{R}} = \mathcal{R}$).

**Dimostrazione:**
- **(i) $\mathcal{R} \implies S/\mathcal{R}$ è partizione:** (1) ogni $[a]_{\mathcal{R}} \neq \emptyset$ perché $a \in [a]_{\mathcal{R}}$ (riflessività); (2) se $z \in [a]_{\mathcal{R}} \cap [b]_{\mathcal{R}}$, allora $z \mathcal{R} a \wedge z \mathcal{R} b \implies a \mathcal{R} b$ (simmetria e transitività) $\implies [a]_{\mathcal{R}} = [b]_{\mathcal{R}}$, quindi classi diverse sono disgiunte; (3) $\bigcup_{a \in S} [a]_{\mathcal{R}} = S$ perché ogni $x \in [x]_{\mathcal{R}}$.
- **(ii) $\mathcal{F} \implies \mathcal{R}_{\mathcal{F}}$ è equivalenza:**
  1. *Riflessiva:* $\forall x \in S$, poiché $\bigcup \mathcal{F} = S$, $\exists A \in \mathcal{F} : x \in A \implies x \mathcal{R}_{\mathcal{F}} x$.
  2. *Simmetrica:* $\exists A \in \mathcal{F} : x, y \in A \implies y, x \in A \implies y \mathcal{R}_{\mathcal{F}} x$.
  3. *Transitiva:* se $x, y \in A$ e $y, z \in B$ ($A, B \in \mathcal{F}$), allora $y \in A \cap B \neq \emptyset \implies A = B$ (blocchi disgiunti o coincidenti) $\implies x, z \in A \implies x \mathcal{R}_{\mathcal{F}} z$.
- **(iii) Corrispondenza inversa:** per ogni $a \in S$ esiste un unico $A_a \in \mathcal{F}$ con $a \in A_a$; quindi $[a]_{\mathcal{R}_{\mathcal{F}}} = \{x \mid \exists A \in \mathcal{F} : x, a \in A\} = A_a$, ossia $S/\mathcal{R}_{\mathcal{F}} = \mathcal{F}$. Viceversa $x \mathcal{R}_{S/\mathcal{R}} y \iff [x]_{\mathcal{R}} = [y]_{\mathcal{R}} \iff x \mathcal{R} y$. $\blacksquare$

## 36) Relazione indotta da una funzione $\mathcal{R}_f$ e Teorema di Fattorizzazione (con dimostrazione)
Data $f: S \to T$, la relazione $x \mathcal{R}_f y \iff f(x) = f(y)$ è di **equivalenza** *(R: $f(x)=f(x)$; S: $f(x)=f(y) \implies f(y)=f(x)$; T: $f(x)=f(y)=f(z) \implies f(x)=f(z)$)*, e le sue classi sono le controimmagini $[a]_{\mathcal{R}_f} = \overleftarrow{f}(\{f(a)\})$.
- **Teorema di Fattorizzazione (Applicazione Quoziente):** esiste un'**unica funzione iniettiva** $\bar{f}: S/\mathcal{R}_f \to T$ definita da $\bar{f}([a]_{\mathcal{R}_f}) = f(a)$ tale che **$f = \bar{f} \circ \pi$** (dove $\pi(a) = [a]_{\mathcal{R}_f}$ è la proiezione canonica).
  - **Dim.:** *Ben definita:* $[a]=[b] \implies a \mathcal{R}_f b \implies f(a) = f(b) \implies \bar{f}([a]) = \bar{f}([b])$. *Iniettiva:* $\bar{f}([a]) = \bar{f}([b]) \implies f(a) = f(b) \implies a \mathcal{R}_f b \implies [a] = [b]$. *Fattorizzazione:* $(\bar{f} \circ \pi)(a) = \bar{f}([a]) = f(a)$. $\blacksquare$

<!-- DIAGRAM:FATTORIZZAZIONE -->
```text
       f
  S ───────> T
   \       ^
  π \     / f̄ (iniettiva)
     v   /
     S/Rf       con  f = f̄ ∘ π
```

## 37) Definizione di Relazione di Congruenza e operazione quoziente
Sia $(S, \perp)$ una struttura con operazione binaria $\perp$. Una relazione di equivalenza $\mathcal{R}$ su $S$ si dice **congruenza (o compatibile)** rispetto a $\perp$ se:
$$\forall a, b, c, d \in S, \qquad (a \mathcal{R} c \wedge b \mathcal{R} d) \implies (a \perp b) \mathcal{R} (c \perp d)$$
- **Perché è fondamentale:** permette di definire in modo **ben definito** l'**operazione quoziente** su $S/\mathcal{R}$ ponendo $[a]_{\mathcal{R}} \perp_{\mathcal{R}} [b]_{\mathcal{R}} = [a \perp b]_{\mathcal{R}}$ (il risultato non dipende dai rappresentanti scelti).
- *Controesempio:* su $(\mathbb{Z}, +)$, "stesso segno" **non** è congruenza ($-1 \mathcal{R} -5$ e $3 \mathcal{R} 2$, ma $-1+3 = 2$ è positivo mentre $-5+2 = -3$ è negativo).

## 38) Relazione di congruenza modulo $m$: equivalenza, casi $m = 0, 1$ e dimostrazione resti uguali ($m \ge 2$)
Fissato $m \in \mathbb{Z}$, diciamo che $a$ è **congruo a $b$ modulo $m$** ($a \equiv b \pmod m$ o $a \equiv_m b$) se $m \mid (a - b)$, cioè $\exists k \in \mathbb{Z} : a - b = m k$.
- **È una relazione di equivalenza su $\mathbb{Z}$ (dim.):**
  1. *Riflessiva:* $a - a = 0 = m \cdot 0 \implies m \mid (a - a)$.
  2. *Simmetrica:* $a - b = mh \implies b - a = m(-h) \implies m \mid (b - a)$.
  3. *Transitiva:* $a - b = mh$ e $b - c = mk \implies a - c = (a-b)+(b-c) = m(h+k) \implies m \mid (a-c)$. $\blacksquare$
- **Casi particolari:**
  - **$m = 0$:** $0 \mid (a - b) \iff a - b = 0 \iff a = b$ (**relazione di uguaglianza**; classi $[a]_0 = \{a\}$).
  - **$m = 1$:** $1 \mid (a - b)$ è sempre vero (**relazione totale**; unica classe $[0]_1 = \mathbb{Z}$).
  - **$m < 0$:** $m \mid (a-b) \iff (-m) \mid (a-b)$, quindi basta considerare $m \ge 0$.
- **Teorema dei resti uguali (per $m \ge 2$):** $a \equiv b \pmod m \iff \operatorname{rest}(a, m) = \operatorname{rest}(b, m)$.
  - **Dimostrazione ($\implies$):** da $a \equiv_m b$ ho $a - b = mh$. Per Divisione Euclidea, $a = mq_1 + r_1$ e $b = mq_2 + r_2$ ($0 \le r_1, r_2 < m$). Sostituendo: $m(q_1 - q_2) + (r_1 - r_2) = mh \implies r_1 - r_2 = m(h - q_1 + q_2)$, cioè $r_1 - r_2$ è multiplo di $m$. Ma da $0 \le r_1, r_2 < m$ segue $-m < r_1 - r_2 < m$. L'unico multiplo di $m$ in tale intervallo è $0$: quindi $r_1 - r_2 = 0 \implies r_1 = r_2$.
  - **Dimostrazione ($\Longleftarrow$):** se $a = mq_1 + r$ e $b = mq_2 + r$ (stesso resto $r$), allora $a - b = m(q_1 - q_2) \implies m \mid (a - b) \implies a \equiv_m b$. $\blacksquare$

## 39) Dimostrazione che la congruenza modulo $m$ è una congruenza in $(\mathbb{Z}, +, \cdot)$
Avendo già provato che $\equiv_m$ è equivalenza, dimostriamo che se $a \equiv_m c$ (cioè $a - c = k_1 m$) e $b \equiv_m d$ (cioè $b - d = k_2 m$), valgono:
1. **Compatibilità con $+$:** $(a + b) - (c + d) = (a - c) + (b - d) = k_1 m + k_2 m = m(k_1 + k_2) \implies m \mid ((a+b)-(c+d)) \implies a + b \equiv_m c + d$.
2. **Compatibilità con $\cdot$:** aggiungo e tolgo $bc$:
   $$ab - cd = ab - bc + bc - cd = b(a - c) + c(b - d) = b(k_1 m) + c(k_2 m) = m(bk_1 + ck_2)$$
   Poiché $bk_1 + ck_2 \in \mathbb{Z}$, $m \mid (ab - cd)$, cioè $a \cdot b \equiv_m c \cdot d$. $\blacksquare$

## 40) Classi di resto $[a]_m$ sulla congruenza modulo $m$ e definizione di $\mathbb{Z}_m$
- **Classe di resto (o congruenza) di $a$ modulo $m$ ($m \ge 1$):** $[a]_m = \{b \in \mathbb{Z} \mid b \equiv_m a\} = \{a + mk \mid k \in \mathbb{Z}\}$ *(in particolare $[0]_m = m\mathbb{Z}$, multipli di $m$; $[a]_m = [b]_m \iff a \equiv_m b$)*.
- **Insieme quoziente $\mathbb{Z}_m = \mathbb{Z}/\!\equiv_m$:** per il teorema dei resti uguali ci sono esattamente $m$ classi distinte:
  $$\mathbb{Z}_m = \{[0]_m, [1]_m, \dots, [m-1]_m\}, \qquad |\mathbb{Z}_m| = m$$
- **Operazioni ben definite (grazie alla Domanda 39):** $[a]_m + [b]_m = [a + b]_m$ e $[a]_m \cdot [b]_m = [a \cdot b]_m$. Zero $[0]_m$, opposto $-[a]_m = [-a]_m = [m-a]_m$, unità $[1]_m$ (per $m \ge 2$).

## 41) Proprietà di $(\mathbb{Z}_m, +, \cdot)$: campo $\iff m$ primo, $\operatorname{char}(\mathbb{Z}_m) = m$ (dim.) e anello prodotto
1. **Struttura:** $(\mathbb{Z}_m, +, \cdot)$ è sempre un **anello commutativo unitario** di cardinalità $m$ (proprietà ereditate da $\mathbb{Z}$).
2. **Legge dell'annullamento del prodotto e Campo:** per $m \ge 2$, sono equivalenti: (a) $\mathbb{Z}_m$ è un **campo**; (b) $\mathbb{Z}_m$ è un **dominio di integrità** (vale $[a]_m[b]_m = [0]_m \implies [a]_m = [0]_m \vee [b]_m = [0]_m$); (c) **$m$ è un numero primo**. *(Infatti ogni $\bar{a} \neq \bar{0}$ è invertibile $\iff \forall a \in \{1,\dots,m-1\}, \operatorname{MCD}(a,m)=1 \iff m$ è primo.)*
3. **Caratteristica: $\operatorname{char}(\mathbb{Z}_m) = m$ ($m \ge 1$) — Dimostrazione:**
   Cerchiamo il minimo $k \ge 1$ tale che $\underbrace{[1]_m + \dots + [1]_m}_{k \text{ volte}} = [0]_m$, cioè $[k]_m = [0]_m \iff m \mid k$. Il minimo intero positivo divisibile per $m$ è proprio $m$. Quindi $\operatorname{char}(\mathbb{Z}_m) = m$. $\blacksquare$
4. **Anello prodotto $R = \mathbb{Z}_m \times \mathbb{Z}_n$** (operazioni per componenti): $|R| = mn$; $0_R = (\bar{0}, \bar{0})$, $1_R = (\bar{1}, \bar{1})$; non è mai dominio per $m, n \ge 2$ (perché $(\bar{1}, \bar{0}) \cdot (\bar{0}, \bar{1}) = (\bar{0}, \bar{0})$); invertibili/nilpotenti/idempotenti si studiano componente per componente; $\operatorname{char}(R) = \operatorname{mcm}(m, n)$.

## 42) Definizione di Divisore dello Zero in $\mathbb{Z}_m$ (con dimostrazione completa)
**Proposizione:** Sia $m \ge 2$ e $\bar{a} \in \mathbb{Z}_m$ con $\bar{a} \neq \bar{0}$. Allora:
$$\bar{a} \text{ è divisore dello zero in } \mathbb{Z}_m \iff \operatorname{MCD}(a, m) > 1$$
**Dimostrazione:**
- **($\Longleftarrow$) Se $d = \operatorname{MCD}(a, m) > 1$:** scrivo $a = d a_1$ e $m = d m_1$ con $1 \le m_1 < m$. Posto $\bar{b} = \bar{m}_1$, poiché $0 < m_1 < m$ si ha $\bar{b} \neq \bar{0}$. Calcoliamo il prodotto:
  $$\bar{a} \cdot \bar{b} = \overline{a m_1} = \overline{(d a_1) m_1} = \overline{a_1 (d m_1)} = \overline{a_1 m} = \bar{0}$$
  Dunque $\bar{a}$ è divisore dello zero.
- **($\implies$) Se $\bar{a}$ è divisore dello zero:** esiste $\bar{b} \neq \bar{0}$ tale che $\bar{a}\bar{b} = \bar{0}$, ossia $m \mid ab$. Se per assurdo fosse $\operatorname{MCD}(a, m) = 1$, per Bézout $ah + mk = 1 \implies abh + mkb = b$, da cui $m \mid b$, cioè $\bar{b} = \bar{0}$, **assurdo**! Dunque $\operatorname{MCD}(a, m) > 1$. $\blacksquare$

*(Es.: in $\mathbb{Z}_{15}$, $\operatorname{MCD}(6, 15)=3>1 \implies m_1=5$ e $\bar{6} \cdot \bar{5} = \bar{0}$. Numero divisori dello zero: $m - \varphi(m) - 1$.)*

## 43) Elementi invertibili (con dimostrazione), nilpotenti e idempotenti in $\mathbb{Z}_m$
1. **Invertibili in $\mathbb{Z}_m$ ($m \ge 2$): $\bar{a}$ è invertibile $\iff \operatorname{MCD}(a, m) = 1$.**
   - **Dim. ($\Longleftarrow$):** se $\operatorname{MCD}(a, m) = 1$, per Bézout $\exists h, k \in \mathbb{Z} : ah + mk = 1$. Modulo $m$: $ah \equiv 1 \pmod m \implies \bar{a}\bar{h} = \bar{1}$, quindi $\bar{h}$ è l'inverso di $\bar{a}$.
   - **Dim. ($\implies$):** se $\exists \bar{b} : \bar{a}\bar{b} = \bar{1}$, allora $ab - 1 = mk \implies ab + m(-k) = 1$; per Bézout $\operatorname{MCD}(a, m) = 1$. $\blacksquare$
   - *(Dicotomia: ogni $\bar{a} \neq \bar{0}$ in $\mathbb{Z}_m$ è **o invertibile o divisore dello zero**! $|U(\mathbb{Z}_m)| = \varphi(m)$.)*
2. **Nilpotenti in $\mathbb{Z}_m$:** se $m = p_1^{\alpha_1} \cdots p_k^{\alpha_k}$, allora $\bar{a}$ è nilpotente $\iff$ ogni fattore primo $p_i$ di $m$ divide $a$, cioè $\operatorname{rad}(m) = p_1 \cdots p_k \mid a$. *(Es. in $\mathbb{Z}_{40}$ ($2^3 \cdot 5$), multipli di $10$: $\bar{0}, \overline{10}, \overline{20}, \overline{30}$.)*
3. **Idempotenti in $\mathbb{Z}_m$:** $\bar{a}^2 = \bar{a} \iff m \mid a(a - 1)$ *(es. $\bar{0}, \bar{1}$ sempre; in $\mathbb{Z}_{10}$ anche $\bar{5}, \bar{6}$)*.

## 44) Criteri di divisibilità tramite aritmetica modulare
Scrivendo $n = c_k 10^k + \dots + c_1 10 + c_0$, si riducono le potenze di $10$ modulo $m$:
- **$m \in \{2, 5, 10\}$:** $10 \equiv 0 \pmod m \implies n \equiv c_0$ (**ultima cifra** divisibile per $m$).
- **$m \in \{4, 25, 100\}$:** $10^2 \equiv 0 \pmod m \implies n \equiv 10c_1 + c_0$ (**ultime due cifre** divisibili per $m$).
- **$m \in \{3, 9\}$:** $10 \equiv 1 \pmod m \implies 10^i \equiv 1 \implies n \equiv c_k + \dots + c_0$ (**somma delle cifre** divisibile per $m$).
- **$m = 11$:** $10 \equiv -1 \pmod{11} \implies 10^i \equiv (-1)^i \implies n \equiv c_0 - c_1 + c_2 - \dots + (-1)^k c_k$ (**somma a segni alterni** divisibile per $11$).

## 45) Equazioni congruenziali lineari $ax \equiv b \pmod m$: teorema e risoluzione
**Teorema di risolubilità:** Data $ax \equiv b \pmod m$ ($m > 1$) e posto $d = \operatorname{MCD}(a, m)$:
1. ammette soluzioni $\iff d \mid b$;
2. se $d \mid b$, ha **esattamente $d$ soluzioni distinte modulo $m$** (unica se $d = 1$: $x \equiv a^{-1} b \pmod m$).

**Procedimento in 4 passi:** (1) Calcola $d = \operatorname{MCD}(a, m)$; se $d \nmid b$ nessuna soluzione. (2) Se $d \mid b$, dividi tutto per $d$ ottenendo $a_1 x \equiv b_1 \pmod{m_1}$ con $\operatorname{MCD}(a_1, m_1) = 1$. (3) Trova l'inverso $c_1$ di $a_1 \bmod m_1$ con Euclide Esteso e calcola $x_0 \equiv c_1 b_1 \pmod{m_1}$. (4) Le $d$ soluzioni modulo $m$ sono $x_h = x_0 + h \cdot m_1$ per $h = 0, 1, \dots, d-1$.
*(Es.: $10x \equiv 8 \pmod{14} \implies d = 2 \mid 8 \implies 5x \equiv 4 \pmod 7$; inverso di $5$ mod $7$ è $3$, quindi $x_0 \equiv 12 \equiv 5 \pmod 7$; le 2 soluzioni mod $14$ sono $[5]_{14}$ e $[5+7]_{14} = [12]_{14}$.)*

# PARTE VI — Relazioni d'Ordine e Insiemi Ordinati

## 46) Relazioni d'ordine largo e stretto (dim. corrispondenza), ordine totale/parziale e ordine indotto
- **Ordine largo ($\le$):** relazione binaria su $S \neq \emptyset$ **riflessiva**, **antisimmetrica** ($(x \le y \wedge y \le x) \implies x = y$) e **transitiva**. La coppia $(S, \le)$ è un **insieme (parzialmente) ordinato (poset)**.
- **Ordine stretto ($<$):** relazione **antiriflessiva** ($\neg(x < x)$) e **transitiva** *(da cui segue automaticamente l'asimmetria: $x < y \implies \neg(y < x)$)*.
- **Corrispondenza biunivoca:** da largo a stretto: $x < y \iff (x \le y \wedge x \neq y)$; da stretto a largo: $x \le y \iff (x < y \vee x = y)$.
  - **Dimostrazione (da $<$ stretto a $\le$ largo):** *Riflessiva:* $x = x \implies x \le x$. *Antisimmetrica:* se $x \le y \wedge y \le x$ e per assurdo $x \neq y$, avremmo $x < y \wedge y < x$, contro l'asimmetria di $<$, quindi $x = y$. *Transitiva:* da $x \le y \wedge y \le z$, nei 4 casi possibili ($x=y=z$, $x=y<z$, $x<y=z$, $x<y<z$) segue sempre $x \le z$ (usando la transitività di $<$ nel 4° caso). $\blacksquare$
- **Ordine totale (catena)** se $\forall x, y \in S, \; x \le y \vee y \le x$ (es. $(\mathbb{N}, \le), (\mathbb{R}, \le)$); **parziale** altrimenti (es. $(\mathcal{P}(S), \subseteq)$ per $|S| \ge 2$, $(\mathbb{N}^*, \mid)$). *Attenzione:* $(\mathbb{Z}, \mid)$ **non** è ordine perché manca l'antisimmetria ($2 \mid -2$ e $-2 \mid 2$, ma $2 \neq -2$).
- **Ordine indotto da funzione $f: S \to (T, \le_T)$:** $a \le_f b \iff (a = b) \vee (f(a) <_T f(b))$ è sempre un ordine largo su $S$.

## 47) Relazione di copertura e Diagrammi di Hasse
- **Copertura:** in $(S, \le)$, **$b$ copre $a$** se $b$ è "immediatamente sopra" $a$: $a < b \wedge \neg(\exists c \in S : a < c \wedge c < b)$.
- **Diagramma di Hasse** (per poset finiti): vertici = elementi di $S$; si disegna un segmento da $a$ a $b$ (con $b$ più in alto) **solo se $b$ copre $a$**. **Non si disegnano** cappi (riflessività implicita), archi transitivi, né frecce (direzione sempre dal basso verso l'alto).
  - *Es. $(\mathcal{P}(\{a, b\}), \subseteq)$ e $(\mathcal{P}(\{a, b, c\}), \subseteq)$ (da disegnare sul foglio):*

<!-- DIAGRAM:HASSE_PS -->
```text
     {a,b}                 {a,b,c}
     /   \                /   |   \
   {a}   {b}          {a,b} {a,c} {b,c}
     \   /             |  \ /   \ /  |
       ∅              {a}   {b}   {c}
                        \    |    /
                             ∅
```

## 48) Minimo, massimo (dim. unicità), elementi minimali e massimali
Sia $(S, \le)$ un insieme ordinato:
- **Minimo:** $a \in S$ tale che $\forall x \in S, \; a \le x$. **Massimo:** $a \in S$ tale che $\forall x \in S, \; x \le a$.
  - **Dimostrazione unicità:** se $m_1, m_2$ sono minimi, $m_1 \le m_2$ e $m_2 \le m_1 \stackrel{\text{antisimm.}}{\implies} m_1 = m_2$ *(identico per il massimo)*. $\blacksquare$
- **Minimale:** $a \in S$ tale che $\neg \exists x \in S : x < a$ (nessuno sotto di lui). **Massimale:** $\neg \exists x \in S : a < x$ (nessuno sopra di lui).
- **Legami:** minimo $\implies$ **unico** minimale (se ci sono più minimali, il minimo non esiste; lo stesso per massimo/massimale). **Teorema:** ogni poset **finito non vuoto** ha almeno un minimale e un massimale *(controesempio infinito: $(\mathbb{Z}, \le)$ non ha né minimali né massimali; in $(\mathbb{N}^*\setminus\{1\}, \mid)$ i minimali sono i primi e non esiste minimo)*.

## 49) Minoranti, maggioranti, estremo inferiore ($\inf$) ed estremo superiore ($\sup$)
Dato $X \subseteq S$ in un poset $(S, \le)$:
- **Minorante di $X$:** $m \in S$ tale che $\forall x \in X, \; m \le x$. **Maggiorante di $X$:** $M \in S$ tale che $\forall x \in X, \; x \le M$.
- **Estremo inferiore:** $\inf(X) = \max(\text{Minoranti}(X))$ (il più grande dei minoranti, se esiste; unico).
- **Estremo superiore:** $\sup(X) = \min(\text{Maggioranti}(X))$ (il più piccolo dei maggioranti, se esiste; unico).
- Se $\min(X)$ esiste allora $\inf(X) = \min(X)$ (analogo per $\max$/$\sup$). Non sempre esistono!
- *Esempio chiave:* in $(\mathbb{N}^*, \mid)$, $\inf\{a, b\} = \operatorname{MCD}(a, b)$ e $\sup\{a, b\} = \operatorname{mcm}(a, b)$.

# PARTE VII — Reticoli, Birkhoff, Algebre e Anelli Booleani

## 50) Definizione di Reticolo (ordine e algebrica), dim. idempotenza, dim. equivalenza e dualità
- **Definizione 1 (Poset):** un poset $(L, \le)$ è un **reticolo** se per **ogni coppia** $a, b \in L$ esistono (in $L$) sia $a \wedge b = \inf\{a, b\}$ (*meet*) sia $a \vee b = \sup\{a, b\}$ (*join*).
- **Definizione 2 (Algebrica):** una struttura $(L, \wedge, \vee)$ è un **reticolo** se per tutti $a, b, c \in L$ valgono:
  1. **Associatività:** $(a \wedge b) \wedge c = a \wedge (b \wedge c)$ e $(a \vee b) \vee c = a \vee (b \vee c)$;
  2. **Commutatività:** $a \wedge b = b \wedge a$ e $a \vee b = b \vee a$;
  3. **Assorbimento:** $a \wedge (a \vee b) = a$ e $a \vee (a \wedge b) = a$.
- **Dimostrazione Idempotenza ($a \wedge a = a$):** sostituisco $a = a \vee (a \wedge a)$ (assorbimento) nel secondo fattore: $a \wedge a = a \wedge (a \vee (a \wedge a)) = a$ (per assorbimento $x \wedge (x \vee y) = x$ con $x=a, y=a \wedge a$). *(Duale per $a \vee a = a$.)* $\blacksquare$
- **Equivalenza tra le due definizioni (ponte: $a \le b \iff a \wedge b = a \iff a \vee b = b$) — Dim. (algebrico $\implies$ ordine):**
  1. *Riflessiva:* $a \wedge a = a$ (idempotenza).
  2. *Antisimmetrica:* $a \wedge b = a$ e $b \wedge a = b \stackrel{\text{comm.}}{\implies} a = b$.
  3. *Transitiva:* $a \wedge b = a$ e $b \wedge c = b \implies a \wedge c = (a \wedge b) \wedge c = a \wedge (b \wedge c) = a \wedge b = a \implies a \le c$.
  4. *$\inf\{a,b\} = a \wedge b$:* $(a \wedge b) \wedge a = a \wedge b \implies a \wedge b \le a$ (e $\le b$); se $c \le a, b$ ($c \wedge a = c, c \wedge b = c$) allora $c \wedge (a \wedge b) = (c \wedge a) \wedge b = c \wedge b = c \implies c \le a \wedge b$. *(Duale per $\sup = \vee$.)* $\blacksquare$
- **Principio di Dualità:** ogni teorema valido per tutti i reticoli resta valido scambiando $\le \leftrightarrow \ge$, $\wedge \leftrightarrow \vee$ (e $0_L \leftrightarrow 1_L$).
- *Esempi:* ogni catena ($\min, \max$), $(\mathcal{P}(S), \subseteq)$ ($\cap, \cup$), $(\mathbb{N}^*, \mid)$ e $(D_n, \mid)$ ($\operatorname{MCD}, \operatorname{mcm}$). *Controesempio classico sul foglio (poset che NON è reticolo):* $\{0, a, b, c, d, 1\}$ con $0 < a,b < c,d < 1$: i maggioranti di $\{a, b\}$ sono $\{c, d, 1\}$, ma $c$ e $d$ sono incomparabili $\implies \sup\{a, b\}$ **non esiste**.

<!-- DIAGRAM:NON_RETICOLO -->
```text
       1
      / \
     c   d      Maggioranti({a,b}) = {c, d, 1}
     |\ /|      c e d incomparabili => sup{a,b} NON esiste!
     |/ \|
     a   b
      \ /
       0
```

## 51) Sottoreticolo, isomorfismi di poset e di reticoli, reticolo prodotto
- **Sottoreticolo:** $\emptyset \neq A \subseteq L$ chiuso rispetto a $\wedge_L$ e $\vee_L$ ($\forall x, y \in A, \; x \wedge_L y \in A \wedge x \vee_L y \in A$). *Es. in $D_{36}$:* $\{1,2,3,6,36\}$ sì; $\{1,2,3,36\}$ no perché $\operatorname{mcm}(2,3) = 6 \notin M$.
- **Isomorfismo di poset:** biiezione $f: S \to T$ tale che $a \le_S b \iff f(a) \le_T f(b)$. **Isomorfismo di reticoli:** biiezione che preserva $\wedge$ e $\vee$ ($f(a \wedge b) = f(a) \wedge f(b)$ e $f(a \vee b) = f(a) \vee f(b)$). Tra due **reticoli**, le due nozioni **coincidono**!
- **Reticolo prodotto $L_1 \times L_2$:** ordine, $\wedge$ e $\vee$ definiti componente per componente.

## 52) Definizione di Reticolo Limitato e Reticolo Completo
- **Reticolo limitato:** reticolo $(L, \le)$ che possiede un **minimo assoluto $0_L$** ($\forall x, \; 0_L \le x$) e un **massimo assoluto $1_L$** ($\forall x, \; x \le 1_L$). Algebricamente: $x \vee 0_L = x$ ($0_L$ neutro per $\vee$), $x \wedge 1_L = x$ ($1_L$ neutro per $\wedge$).
  - **Ogni reticolo FINITO è sempre limitato.** *Es.:* $\mathcal{P}(S)$ ($0=\emptyset, 1=S$), $(D_n, \mid)$ ($0=1, 1=n$). *Controesempio:* $(\mathbb{N}^*, \mid)$ ha minimo $1$ ma non ha massimo.
- **Reticolo completo:** ogni sottoinsieme $X \subseteq L$ (inclusi $L$ e $\emptyset$) ha $\inf(X)$ e $\sup(X)$ in $L$. Vale **Completo $\implies$ Limitato**, con $\inf(\emptyset) = 1_L$ e $\sup(\emptyset) = 0_L$.

## 53) Definizione di Reticolo Complementato
Un reticolo **limitato** $(L, \le, 0_L, 1_L)$ è **complementato** se per ogni $a \in L$ esiste **almeno un complemento** $\bar{a} \in L$ tale che:
$$a \wedge \bar{a} = 0_L \qquad \text{e} \qquad a \vee \bar{a} = 1_L$$
- $0_L$ e $1_L$ sono sempre complementi unici l'uno dell'altro. *Esempio:* $(\mathcal{P}(S), \subseteq)$ con $A^c = S \setminus A$.
- *Controesempi (limitati ma NON complementati):* catena $0 < x < 1$ ($x$ non ha complemento); $(D_{12}, \mid)$ ($2$ non ha complemento perché $\operatorname{MCD}(2,\bar{a})=1 \implies \bar{a} \in \{1, 3\}$, ma $\operatorname{mcm}(2,1)=2 \neq 12$ e $\operatorname{mcm}(2,3)=6 \neq 12$).
- *Attenzione:* senza distributività, il complemento **può non essere unico** (es. in $M_3$, $a$ ha come complementi sia $b$ sia $c$; in $N_5$, $c$ ha sia $a$ sia $b$).

<!-- DIAGRAM:CATENA_NON_COMPL -->
```text
   1
   |   x non ha complemento:
   x   x ∧ 0 = 0 ma x ∨ 0 = x ≠ 1
   |   x ∧ 1 = x ≠ 0
   0
```

## 54) Definizione di Reticolo Distributivo e Criterio di Birkhoff ($N_5$ e $M_3$)
- **Reticolo distributivo:** un reticolo $(L, \wedge, \vee)$ in cui per tutti $a, b, c \in L$ valgono le leggi distributive *(basta verificarne una, l'altra segue per dualità)*:
  $$a \wedge (b \vee c) = (a \wedge b) \vee (a \wedge c), \qquad a \vee (b \wedge c) = (a \vee b) \wedge (a \vee c)$$
  *Esempi:* $(\mathcal{P}(S), \cap, \cup)$ e ogni insieme totalmente ordinato (catena).
- **I due reticoli non distributivi minimi (5 elementi):**
  - **Pentagonale ($N_5$):** $0 < a < b < 1$ e $0 < c < 1$ ($c$ incomparabile con $a, b$). Non distributivo: $a \vee (b \wedge c) = a \vee 0 = a$, mentre $(a \vee b) \wedge (a \vee c) = b \wedge 1 = b \neq a$.
  - **Trirettangolo / Diamante ($M_3$):** $0 < a, b, c < 1$ ($a, b, c$ a due a due incomparabili). Non distributivo: $a \wedge (b \vee c) = a \wedge 1 = a$, mentre $(a \wedge b) \vee (a \wedge c) = 0 \vee 0 = 0 \neq a$.
- **Criterio di Birkhoff:** Un reticolo $(L, \le)$ è **distributivo se e soltanto se** nessun suo sottoreticolo è isomorfo al reticolo pentagonale ($N_5$) o al reticolo trirettangolo ($M_3$).
  - *Corollario:* $N_5$ e $M_3$ hanno $5$ elementi, quindi **ogni reticolo con meno di $5$ elementi è distributivo**.

<!-- DIAGRAM:N5_M3 -->
```text
     Pentagonale (N5)                Trirettangolo / Diamante (M3)
           1                                      1
          / \                                   / | \
         b   \                                 a  b  c
         |    c                                 \ | /
         a   /                                    0
          \ /
           0
```

## 55) Dimostrazione dell'unicità del complemento (reticolo distributivo limitato / booleano / anello booleano)
**Proposizione:** In un reticolo **distributivo e limitato** $(L, \wedge, \vee, 0_L, 1_L)$ (quindi in ogni reticolo booleano, algebra di Boole e anello booleano), se $a \in L$ ha un complemento, tale complemento è **unico**.

**Dimostrazione (5 passaggi da imparare a memoria!):**
1. Siano $\bar{a}$ e $\hat{a}$ due complementi di $a$ (quindi $a \wedge \bar{a} = a \wedge \hat{a} = 0_L$ e $a \vee \bar{a} = a \vee \hat{a} = 1_L$).
2. Calcoliamo $\bar{a}$ usando $1_L$, la **distributività** e $0_L$:
   $$\bar{a} = \bar{a} \wedge 1_L = \bar{a} \wedge (a \vee \hat{a}) \stackrel{\text{distr.}}{=} (\bar{a} \wedge a) \vee (\bar{a} \wedge \hat{a}) = 0_L \vee (\bar{a} \wedge \hat{a}) = \bar{a} \wedge \hat{a} \qquad (*)$$
3. Scambiando i ruoli di $\bar{a}$ e $\hat{a}$, otteniamo allo stesso modo:
   $$\hat{a} = \hat{a} \wedge 1_L = \hat{a} \wedge (a \vee \bar{a}) = (\hat{a} \wedge a) \vee (\hat{a} \wedge \bar{a}) = 0_L \vee (\hat{a} \wedge \bar{a}) = \hat{a} \wedge \bar{a} \qquad (**)$$
4. Per commutatività di $\wedge$ ($\bar{a} \wedge \hat{a} = \hat{a} \wedge \bar{a}$), da $(*)$ e $(**)$ segue **$\bar{a} = \hat{a}$**. $\blacksquare$

*(Nell'anello booleano associato, l'unicità segue dalla corrispondenza col reticolo booleano, e inoltre $a' = a + 1_A$, che è unico in quanto somma di elementi unici nell'anello.)*

## 56) Definizione di Reticolo Booleano e Teorema di Rappresentazione
- **Definizione:** un reticolo $(L, \le)$ si dice **booleano** se è **distributivo** e **complementato** *(quindi anche limitato, con complemento unico per ogni elemento)*. Modello fondamentale: $(\mathcal{P}(S), \subseteq)$.
- **Teorema di Rappresentazione (caso finito):** ogni reticolo booleano **finito** $(L, \le)$ è isomorfo a $(\mathcal{P}(S), \subseteq)$ per qualche insieme finito $S$; quindi la sua cardinalità è sempre una **potenza di $2$**: $|L| = 2^n$ (con $n = |S| \ge 0$).
- *Domanda trabocchetto d'esame:* **"Tutti i reticoli di cardinalità 8 sono booleani?"** — **NO!** Es. una catena di 8 elementi $\{1,\dots,8\}$ con $\le$ (oppure $(D_{24}, \mid)$) ha 8 elementi ma **non è complementato**, quindi non è booleano.

## 57) Algebra di Boole e Anello Booleano (con dimostrazioni delle proprietà)
- **Algebra di Boole $(A, \wedge, \vee, ', 0, 1)$:** insieme non vuoto con $\wedge, \vee$ binarie, $'$ unaria (complemento) e costanti $0, 1$ soddisfacenti **6 assiomi**: (1) associatività, (2) commutatività, (3) assorbimento, (4) distributività, (5) neutri ($a \wedge 1 = a$, $a \vee 0 = a$), (6) complemento ($a \wedge a' = 0$, $a \vee a' = 1$). **Teorema di Stone (finito):** ogni algebra di Boole finita è isomorfa a $(\mathcal{P}(S), \cap, \cup, ^c, \emptyset, S)$.
- **Anello Booleano $(A, +, \cdot)$:** anello (unitario, con $1_A$) in cui ogni elemento è **idempotente**: $\forall a \in A, \; a^2 = a \cdot a = a$.
  - **Proprietà 1 ($a + a = 0_A$, cioè $a = -a$) — Dim.:** per idempotenza su $(a + b)$: $a + b = (a + b)^2 = a^2 + ab + ba + b^2 = a + ab + ba + b$. Cancellando $a$ e $b$ in $(A, +)$ ottengo **$ab + ba = 0_A$** $(\star)$. Ponendo $b = a$: $a^2 + a^2 = 0_A \implies a + a = 0_A$. *(Quindi $\operatorname{char}(A) = 1$ se $1_A = 0_A$, oppure $\operatorname{char}(A) = 2$ se $|A| \ge 2$.)*
  - **Proprietà 2 (commutatività: $ab = ba$) — Dim.:** da $(\star)$ ho $ab + ba = 0_A$; ma per la Proprietà 1 ogni elemento è opposto di se stesso ($ba = -ba$), quindi $ab - ba = 0_A \implies ab = ba$. $\blacksquare$
  - **Modello e Rappresentazione:** $(\mathcal{P}(S), \Delta, \cap)$ è un anello booleano *(attenzione: $(\mathcal{P}(S), \Delta, \cup)$ NON lo è perché $\cup$ non distribuisce su $\Delta$)*. Ogni anello booleano finito è isomorfo a $(\mathcal{P}(S), \Delta, \cap)$.

## 58) Come si passa da Reticolo Booleano ad Algebra di Boole e ad Anello Booleano (e viceversa)
Sono tre modi equivalenti di vedere la stessa struttura (pensa sempre al modello $\mathcal{P}(S)$ con $\subseteq$, $\cap/\cup/^c$, $\Delta/\cap$):
1. **Reticolo Booleano $(L, \le) \longleftrightarrow$ Algebra di Boole $(L, \wedge, \vee, ', 0_L, 1_L)$:**
   - *Reticolo $\to$ Algebra:* $a \wedge b = \inf\{a,b\}$, $a \vee b = \sup\{a,b\}$, $0_L = \min$, $1_L = \max$, $a' =$ unico complemento (garantito da Domanda 55).
   - *Algebra $\to$ Reticolo:* si definisce l'ordine $a \le b \iff a \wedge b = a$ (equivalentemente $a \vee b = b$).
2. **Reticolo / Algebra Booleana $\longrightarrow$ Anello Booleano $(L, +, \cdot)$:**
   - **Prodotto:** $a \cdot b = a \wedge b$ *(unità $1_L$; idempotente: $a \cdot a = a \wedge a = a$)*.
   - **Somma (differenza simmetrica):** $a + b = (a \wedge b') \vee (b \wedge a')$.
   - *Verifiche chiave:* zero è $0_L$ perché $a + 0_L = (a \wedge 1_L) \vee (0_L \wedge a') = a \vee 0_L = a$; opposto di sé stesso perché $a + a = (a \wedge a') \vee (a \wedge a') = 0_L \vee 0_L = 0_L$.
3. **Anello Booleano $(A, +, \cdot) \longrightarrow$ Reticolo Booleano $(A, \le)$:**
   - Si definisce l'ordine **$a \le b \iff a \cdot b = a$** *(e $a \wedge b = a \cdot b$; nel modello $\mathcal{P}(S)$, $a' = a + 1_A = a \Delta S = S \setminus a$)*.
   - **Dim. che $\le$ è ordine largo:** *Riflessiva:* $a \cdot a = a$ (idempotenza). *Antisimmetrica:* $ab = a \wedge ba = b \stackrel{\text{comm.}}{\implies} a = b$. *Transitiva:* $ab = a \wedge bc = b \implies ac = (ab)c = a(bc) = ab = a \implies a \le c$. $\blacksquare$

# PARTE VIII — Grafi e Polinomi (Lezioni Bonus)

## 59) Grafi semplici non orientati, grado, Somma dei Gradi e vertici dispari (con dimostrazioni)
- **Grafo semplice non orientato:** $G = (V, L)$ dove $V$ è finito non vuoto (*vertici*) e $L \subseteq \mathcal{P}_2(V)$ sono i *lati* $\{u, v\}$ con $u \neq v$ *(equivale a relazione antiriflessiva e simmetrica su $V$)*. Max lati con $|V|=n$: $\binom{n}{2} = \frac{n(n-1)}{2}$.
- **Grado $d(v)$:** numero di lati incidenti a $v$ (*isolato* se $d(v)=0$). **Grafo $k$-regolare:** $\forall v, d(v)=k$. **Completo $K_n$:** tutti gli $\binom{n}{2}$ lati, $(n-1)$-regolare. **Complementare $\bar{G}$:** stessi vertici, lati opposti ($\{u,v\} \in \bar{L} \iff \{u,v\} \notin L$).
- **Teorema della Somma dei Gradi (Handshaking Lemma):** $\sum_{v \in V} d(v) = 2|L|$.
  - *Dim.:* ogni lato $\{u, v\}$ contribuisce $+1$ a $d(u)$ e $+1$ a $d(v)$, quindi viene contato esattamente $2$ volte. $\blacksquare$
- **Corollario:** il numero di vertici di **grado dispari** in un grafo finito è **pari**.
  - *Dim.:* $\sum_{v \in V_1} d(v) + \sum_{v \in V_2} d(v) = 2|L|$ ($V_1$ dispari, $V_2$ pari). Poiché $2|L|$ e la somma su $V_2$ sono pari, anche $\sum_{v \in V_1} d(v)$ è pari; una somma di numeri dispari è pari solo se il numero di termini $|V_1|$ è pari. $\blacksquare$

## 60) Cammini, connessione, alberi e Teorema di Eulero (Ponti di Königsberg)
- **Cammino** di lunghezza $t$: sequenza di vertici $(v_0, \dots, v_t)$ con $\{v_{i-1}, v_i\} \in L$. **Circuito (ciclo):** cammino chiuso senza ripetere lati/vertici intermedi. **Connesso:** tra ogni coppia di vertici esiste un cammino (ha $1$ sola **componente connessa**, sottografo connesso massimale).
- **Albero:** grafo **connesso e privo di circuiti** *(foresta = grafo aciclico)*. Per $|V| = n$, sono **equivalenti**: (1) $G$ è un albero; (2) tra ogni coppia di vertici esiste un **unico cammino**; (3) $G$ è minimamente connesso; (4) $G$ è massimamente aciclico; (5) $G$ è aciclico con $|L| = n - 1$; (6) $G$ è connesso con $|L| = n - 1$.
- **Multigrafo:** ammette lati multipli e cappi (un cappio vale $+2$ sul grado). **Cammino/Circuito euleriano:** passa per ogni lato **esattamente una volta** (chiuso nel circuito).
- **Teorema di Eulero:** un multigrafo finito senza vertici isolati ha un **circuito euleriano** $\iff$ è **connesso** e **tutti i vertici hanno grado pari** *(Corollario: cammino euleriano aperto $\iff$ connesso con esattamente $2$ vertici di grado dispari)*. **Ponti di Königsberg:** i 4 vertici hanno gradi $5, 3, 3, 3$ (tutti dispari) $\implies$ nessun circuito né cammino euleriano!

<!-- DIAGRAM:KONIGSBERG -->
```text
         C (deg=3)
       //  \
      //    \
  A(5) ───── B(3)      7 ponti, 4 vertici tutti di grado dispari (5, 3, 3, 3)
      \\    /          => NÉ circuito NÉ cammino euleriano!
       \\  /
         D (deg=3)
```

## 61) Anello dei polinomi $A[x]$, Teorema dei Gradi (dim.), unità, associati e monici
- Dato un anello commutativo unitario $A$, **$A[x]$** è l'anello commutativo unitario dei polinomi $f(x) = a_0 + a_1 x + \dots + a_n x^n$ (con somma termine a termine e prodotto $c_k = \sum_{i+j=k} a_i b_j$). Il **grado $\operatorname{gr}(f)$** è il massimo $n$ con $a_n \neq 0$ (*coefficiente direttore*); $\operatorname{gr}(0) = -\infty$. Vale $\operatorname{gr}(f+g) \le \max\{\operatorname{gr}(f), \operatorname{gr}(g)\}$.
- **Teorema dei Gradi:** $\operatorname{gr}(f \cdot g) \le \operatorname{gr}(f) + \operatorname{gr}(g)$; se **$A$ è un dominio di integrità**, vale **$\operatorname{gr}(f \cdot g) = \operatorname{gr}(f) + \operatorname{gr}(g)$** (e $A[x]$ è dominio di integrità).
  - **Dim.:** se $f$ ha direttore $a_n \neq 0$ (grado $n$) e $g$ ha direttore $b_m \neq 0$ (grado $m$), il termine di grado massimo del prodotto ha coefficiente $a_n b_m$. Poiché $A$ è dominio di integrità, $a_n b_m \neq 0$, quindi $\operatorname{gr}(f \cdot g) = n + m$. $\blacksquare$
  - *Controesempio se $A$ non è dominio:* in $\mathbb{Z}_6[x]$, $(\bar{5} + \bar{2}x)(\bar{1} + \bar{3}x) = \bar{5} + \bar{5}x$ (grado $1 \neq 1+1$).
- **Unità** (se $A$ dominio): $\mathcal{U}(A[x]) = \mathcal{U}(A)$ (solo costanti invertibili). **Associati:** $f = c \cdot g$ con $c \in \mathcal{U}(A[x])$. **Monico:** coefficiente direttore $= 1_A$ (se $a_n \in \mathcal{U}(A)$, $f$ è associato all'unico monico $a_n^{-1} f$).

## 62) Divisione Euclidea tra polinomi (dim.), Lemma del Resto (dim.) e Teorema di Ruffini (dim.)
- **Teorema della Divisione Euclidea:** dati $f, g \in A[x]$ ($g \neq 0$) con **coefficiente direttore di $g$ invertibile in $A$**, esistono **unici** $q, r \in A[x]$ tali che $f(x) = g(x)q(x) + r(x)$ con $\operatorname{gr}(r) < \operatorname{gr}(g)$.
  - **Dim. Esistenza (induzione forte su $\operatorname{gr}(f)$):** *Base ($\operatorname{gr}(f) < \operatorname{gr}(g)$):* $q = 0, r = f$. *Passo ($n = \operatorname{gr}(f) \ge m = \operatorname{gr}(g)$):* posto $\tilde{f}(x) = f(x) - (a_n b_m^{-1} x^{n-m}) g(x)$, il termine $a_n x^n$ si cancella, quindi $\operatorname{gr}(\tilde{f}) < n$. Per ipotesi induttiva $\tilde{f} = g\tilde{q} + \tilde{r}$ ($\operatorname{gr}(\tilde{r}) < m$); sostituendo ottengo $f = g(\tilde{q} + a_n b_m^{-1} x^{n-m}) + \tilde{r}$. $\blacksquare$
- **Radice:** $c \in A$ tale che $\tilde{f}(c) = 0$.
- **Lemma del Resto:** $\operatorname{rest}(f(x), x - c) = \tilde{f}(c)$.
  - **Dim.:** dividendo per $(x - c)$ (grado $1$), $f(x) = (x - c)q(x) + r_0$ con $r_0 \in A$ costante ($\operatorname{gr}(r) < 1$). Valutando in $c$: $\tilde{f}(c) = 0 \cdot \tilde{q}(c) + r_0 = r_0$. $\blacksquare$
- **Teorema di Ruffini:** $\tilde{f}(c) = 0 \iff (x - c) \mid f(x)$ *(conseguenza diretta del Lemma del Resto: resto $= 0 \iff \tilde{f}(c) = 0$)*.
- **Ruffini Generalizzato:** se $A$ è dominio di integrità e $c_1, \dots, c_k$ sono radici distinte di $f$, allora $(x - c_1)\cdots(x - c_k) \mid f(x)$ *(quindi $f \neq 0$ ha al massimo $\operatorname{gr}(f)$ radici distinte)*.

## 63) Polinomi formali vs funzioni polinomiali e Teorema sull'Identità dei Polinomi (dim.)
Un **polinomio formale** $f(x)$ è la sequenza dei coefficienti; la **funzione polinomiale** $\tilde{f}: A \to A$ è la mappa $c \mapsto \tilde{f}(c)$.
- **Teorema sull'Identità dei Polinomi (su un campo $A$):**
  1. **Campo infinito** (es. $\mathbb{Q}, \mathbb{R}, \mathbb{C}$): $\tilde{f} = \tilde{g} \iff f = g$.
  2. **Campo finito** con $|A| = m$: $\tilde{f} = \tilde{g} \iff (x^m - x) \mid (f(x) - g(x))$.
- **Dimostrazione (idea chiave):** posto $h = f - g$, se $\tilde{f} = \tilde{g}$ allora ogni $c \in A$ è radice di $h$. Se $A$ è **infinito**, un polinomio non nullo ha al massimo $\operatorname{gr}(h)$ radici, quindi per averne infinite deve essere $h = 0$, cioè $f = g$. Se $A$ è **finito** ($|A|=m$), per Ruffini Generalizzato $(x-c_1)\cdots(x-c_m) = x^m - x$ divide $h$. $\blacksquare$
- *Controesempio su campo finito:* in $\mathbb{Z}_3[x]$, $f(x) = x^3$ e $g(x) = x$ sono diversi ($f \neq g$), ma $\tilde{f} = \tilde{g}$ su $\{\bar{0}, \bar{1}, \bar{2}\}$.

## 64) Polinomi irriducibili, criterio per gradi $2$ e $3$ (dim.) e Fattorizzazione Unica
- **Polinomio irriducibile:** polinomio non costante $f \in A[x]$ tale che $f = g \cdot h \implies g \in \mathcal{U}(A[x]) \vee h \in \mathcal{U}(A[x])$ *(es. $x^2+1$ è irriducibile in $\mathbb{R}[x]$ ma riducibile in $\mathbb{C}[x]$)*.
- **Criterio per gradi $2$ e $3$ su un campo $A$:** se $\operatorname{gr}(f) \in \{2, 3\}$, **$f$ è irriducibile $\iff f$ non ha radici in $A$**.
  - **Dim. ($\implies$):** per assurdo, se $f$ ha radice $c \in A$, per Ruffini $f(x) = (x - c)q(x)$ con $\operatorname{gr}(q) = \operatorname{gr}(f) - 1 \ge 1$: due fattori non costanti $\implies f$ riducibile, assurdo.
  - **Dim. ($\Longleftarrow$):** per assurdo, se $f = gh$ con $\operatorname{gr}(g), \operatorname{gr}(h) \ge 1$, poiché $\operatorname{gr}(g) + \operatorname{gr}(h) \in \{2, 3\}$, almeno uno (diciamo $g = ax + b$, $a \neq 0$) ha grado $1$ e quindi ha la radice $c = -ba^{-1} \in A$; ma allora $\tilde{f}(c) = \tilde{g}(c)\tilde{h}(c) = 0$, assurdo! $\blacksquare$
  - *Controesempio per grado $4$:* $(x^2 + 1)^2 \in \mathbb{R}[x]$ non ha radici reali ma è riducibile!
- **Teorema di Fattorizzazione Unica:** su un **campo $A$**, ogni polinomio non costante è irriducibile oppure si scompone in modo **unico** (a meno di ordine e associati) in prodotto di polinomi irriducibili *(esistenza per induzione forte sul grado; unicità tramite analogo polinomiale del Lemma di Euclide)*.
