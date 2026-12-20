# Domande con Risposte di Programmazione 1 — Prof. Daniel Riccio (ATTENZIONE: NON SONO TUTTE LE DOMANDE POSSIBILI, STUDIATE ANCHE DAL MATERIALE UFFICIALE)

> Raccolta consolidata e approfondita delle domande d'esame orale del **Prof. Daniel Riccio**, ricavata dai 18 resoconti reali dell'appello di Gennaio 2021 ([Domande Orale Riccio - Gennaio 2021.pdf](./Domande%20Orale%20Riccio%20-%20Gennaio%202021.pdf)) più 1 resoconto di Dicembre 2026 (**19 esami totali**), con risposte completate e verificate rispetto allo standard C. In fondo trovi la sezione **[Domande Più Quotate](#domande-piu-quotate)** con i numeri delle domande più frequenti.

**1. Ricorsione: cos'è, su quale principio si basa e differenza rispetto all'iterazione**
Una funzione ricorsiva è una funzione che, all'interno della propria definizione, richiama sé stessa su istanze progressivamente più piccole dello stesso problema fino a raggiungere un **caso base** risolvibile direttamente (condizione di terminazione). Una volta raggiunto il caso base, le chiamate terminano a ritroso ricomponendo la soluzione finale.
* **Iterazione:** costruisce la soluzione passo dopo passo mediante cicli (`for`, `while`, `do-while`) aggiornando variabili locali, senza accumulare chiamate sullo stack.
* **Ricorsione:** scompone il problema in sottoproblemi analoghi sfruttando implicitamente lo stack di sistema per salvare lo stato di ciascuna chiamata.

**2. Vantaggi, svantaggi e limiti della ricorsione: si può sempre trasformare in iterazione?**
La ricorsione rende il codice più conciso, leggibile e naturale per problemi o strutture dati definiti ricorsivamente (come alberi, liste o *divide et impera*). Tuttavia è generalmente meno efficiente in tempo e memoria, poiché ogni chiamata genera un nuovo *record di attivazione* sullo stack di sistema (con overhead di chiamata e rischio di *stack overflow*).
Dal punto di vista teorico **ogni funzione ricorsiva può sempre essere riscritta in forma iterativa** (nel caso più generale simulando lo stack manualmente), anche se in diversi problemi la versione iterativa risulta molto più verbosa e meno intuitiva.

**3. Gestione delle chiamate a funzione e record di attivazione sullo stack di sistema**
Ogni volta che una funzione viene invocata (incluso il `main` e ogni chiamata ricorsiva), il sistema riserva sullo **stack di sistema** un **record di attivazione** (*stack frame*), gestito in modalità LIFO. Il record contiene i parametri ricevuti, le variabili locali della chiamata e l'indirizzo di ritorno al chiamante.
* Nella ricorsione, ogni invocazione genera un frame distinto: per questo una ricorsione profonda consuma molta memoria di stack.
* Quando una chiamata termina (`return`), il relativo record di attivazione viene rimosso dallo stack e la memoria delle sue variabili locali viene liberata automaticamente, restituendo il controllo alla chiamata precedente.

**4. Come simulare la ricorsione evitando i record di attivazione ricorsivi (Stack esplicito)**
Per mantenere la logica di un algoritmo ricorsivo senza accumulare record di attivazione sullo stack di sistema, si trasforma la funzione in una versione iterativa utilizzando uno **stack esplicito** (allocato ad esempio sull'heap o in un array). Il programmatore effettua manualmente `push` dei parametri/stati da elaborare e `pop` in un ciclo `while` finché lo stack non è vuoto, simulando esplicitamente il comportamento dello stack delle chiamate.

**5. Come contare quante volte viene chiamata una funzione ricorsiva**
È possibile tenere traccia del numero di invocazioni incrementando un contatore a ogni ingresso nella funzione ricorsiva, in tre modi principali:
* passando un puntatore a un contatore come parametro (`int *count`, incrementando `(*count)++`) — soluzione più pulita e riutilizzabile;
* usando una variabile locale `static int count = 0;` (che conserva il valore tra le chiamate, ma va gestita con attenzione se si richiama la funzione più volte nel programma);
* usando una variabile globale (sconsigliata per scarsa modularità).

**6. Sequenza di Fibonacci: definizione, implementazione ricorsiva, complessità e come migliorarla**
La successione di Fibonacci è la sequenza di numeri interi in cui i primi due termini sono `1` e `1` (oppure `0` e `1`) e ogni termine successivo è la somma dei due precedenti ($F(n) = F(n - 1) + F(n - 2)$).
```c
long fib(long n) {
    if (n <= 1)
        return 1;
    else
        return fib(n - 1) + fib(n - 2);
}
```
* **Terminazione e complessità della ricorsione ingenua:** si ferma al caso base (`n <= 1`), ma ha complessità temporale esponenziale **$O(2^n)$** (più precisamente $\Theta(\varphi^n)$), perché ogni chiamata genera due chiamate ricorsive ricalcolando moltissime volte gli stessi sottoproblemi.
* **Come migliorarla (versione iterativa / cicli):** usare uno stack esplicito *non* abbatte il numero di chiamate ripetute. Per portare la complessità a tempo **$O(n)$** e spazio **$O(1)$** si usa un singolo ciclo `for` iterativo che mantiene solo i due valori precedenti (oppure la *memoizzazione* / programmazione dinamica in $O(n)$, o l'esponenziazione matriciale in $O(\log n)$).

**7. Torre di Hanoi: cos'è e qual è la sua complessità**
La Torre di Hanoi è un rompicapo matematico classico con tre paletti e $n$ dischi di diametro diverso impilati in ordine decrescente su un paletto iniziale. L'obiettivo è spostare l'intera pila su un paletto di destinazione muovendo un solo disco alla volta e senza mai poggiare un disco più grande sopra uno più piccolo.
* **Soluzione ricorsiva:** per spostare $n$ dischi si spostano $n - 1$ dischi sul paletto di appoggio, si sposta il disco più grande sulla destinazione e poi si spostano gli $n - 1$ dischi sopra di esso ($T(n) = 2T(n - 1) + 1$).
* **Complessità:** richiede esattamente **$2^n - 1$ mosse**, quindi complessità temporale **$O(2^n)$**.

**8. Complessità temporale di un algoritmo e complessità di un problema**
* **Complessità di tempo di un algoritmo:** misura il numero di operazioni elementari (ciascuna eseguibile in tempo costante) compiute dall'algoritmo in funzione della dimensione $n$ dell'input (tipicamente nel caso peggiore, medio o migliore).
* **Complessità di un problema:** è la complessità del **miglior algoritmo possibile** in grado di risolvere quel problema (cioè il limite inferiore intrinseco al problema stesso, indipendente dalla singola implementazione). Ad esempio, per Fibonacci l'algoritmo ricorsivo ingenuo è $O(2^n)$, mentre il problema ammette soluzioni in $O(n)$ o $O(\log n)$.

**9. Notazione O-grande e significato di complessità $O(n)$**
La notazione **$O$-grande** descrive un **limite asintotico superiore** al tasso di crescita di una funzione al tendere della dimensione dell'input $n \to \infty$, trascurando costanti moltiplicative e termini di ordine inferiore: $f(n) \in O(g(n))$ se esistono costanti $c > 0$ e $n_0 \ge 0$ tali che $f(n) \le c \cdot g(n)$ per ogni $n \ge n_0$.
Dire che un algoritmo ha complessità **$O(n)$** significa che il numero di operazioni cresce al più linearmente rispetto alla dimensione $n$ dell'input.

**10. Cosa sono i puntatori, come funzionano e quanto spazio occupano in memoria**
Un puntatore è una variabile che memorizza l'**indirizzo di memoria** di un'altra variabile o locazione. Quando si dichiara una variabile le viene associato un indirizzo (`&x`), che può essere salvato in un puntatore tipizzato (`int *p = &x;`).
* **Dimensione in memoria:** dipende dall'architettura (ampiezza degli indirizzi), non dal tipo puntato: tipicamente **4 byte** su sistemi a 32 bit e **8 byte** su sistemi a 64 bit (a differenza di `int`, che su architetture 64-bit LP64/LLP64 resta normalmente di 4 byte).

**11. Dereferenziazione di un puntatore e puntatore a `void` (`void *`)**
* **Dereferenziazione:** consiste nell'applicare l'operatore unario `*` a un puntatore (`*p`) per accedere in lettura o scrittura al valore memorizzato nell'indirizzo puntato.
* **Puntatore a `void` (`void *`):** è un puntatore generico privo di tipo associato; può contenere l'indirizzo di qualsiasi tipo di dato.
* **Perché non si può dereferenziare un `void *`:** poiché il compilatore non conosce il tipo del dato puntato, non sa quanti byte leggere né come interpretarli (es. `int` vs `double`). Per dereferenziarlo (o usarlo in aritmetica dei puntatori secondo lo standard C) occorre prima convertirlo tramite cast a un puntatore tipizzato.

**12. Casting implicito ed esplicito**
Il *casting* è la conversione di un valore (o di un puntatore, come `void *`) da un tipo a un altro:
* **Cast implicito:** effettuato automaticamente dal compilatore secondo le regole di conversione del linguaggio (es. promozione di `int` a `double` in un'espressione mista, oppure conversione di `void *` in `T *` in C).
* **Cast esplicito:** richiesto forzatamente dal programmatore tramite la sintassi `(nuovo_tipo) espressione`, ad esempio `(int *)malloc(sizeof(int))` oppure `(double)a / b` per evitare la divisione intera.

**13. Si può dichiarare una variabile di tipo `void`? Perché?**
**No**, una dichiarazione come `void x;` è un errore di compilazione. Il tipo `void` è un **tipo incompleto** ("assenza di tipo") privo di dimensione definita, quindi il compilatore non può sapere quanti byte riservare in memoria per `x`. Sono invece consentiti i *puntatori* a `void` (`void *`), perché la dimensione di un puntatore è fissa e nota all'architettura.

**14. Allocazione dinamica della memoria: perché si usa, come si scrive `malloc` e ruolo di `void *`**
L'allocazione dinamica si usa quando **non si conosce a tempo di compilazione** quanta memoria servirà (es. dimensione di un array inserita dall'utente a runtime, o nodi di liste/alberi creati dinamicamente). La memoria viene richiesta sull'**heap** con funzioni di `<stdlib.h>`:
```c
int *p = (int *)malloc(n * sizeof(int));
if (p == NULL) {
    /* gestione errore di allocazione */
}
```
* **Perché `malloc` restituisce `void *`:** per essere generica e utilizzabile per qualsiasi tipo di dato. Senza `void *` servirebbero funzioni di allocazione diverse per ogni tipo (oppure un puntatore generico a byte come `char *`, com'era nel C pre-ANSI).
* **Nota sul cast:** in C la conversione da `void *` a `int *` può essere anche implicita, ma il cast esplicito rende evidente il tipo atteso (ed è richiesto in C++).

**15. Differenza tra `malloc` e `calloc`**
Entrambe allocano memoria dinamicamente sull'heap e restituiscono `void *` (oppure `NULL` in caso di fallimento), ma con due differenze chiave:
* **Parametri:** `malloc(size_t bytes)` riceve il numero totale di byte; `calloc(size_t n, size_t elem_size)` riceve il numero di elementi e la dimensione del singolo elemento.
* **Inizializzazione:** `malloc` lascia la memoria **non inizializzata** (valori residui/indeterminati); `calloc` **azzera tutti i bit** della memoria allocata (tutti i byte a `0`).

**16. Deallocazione con `free`: vettori statici (`int v[10]`) e puntatori spostati (`free(*p + 5)` / `free(p + 5)`)**
* **Deallocare `int v[10]`:** **non è possibile** chiamare `free(v)`. Un vettore dichiarato staticamente come variabile locale risiede sullo **stack**, non sull'heap, e viene deallocato automaticamente all'uscita dal blocco/funzione quando il suo record di attivazione viene rimosso.
* **Errore in `free(*p + 5)` e `free(p + 5)`:** se `p` è ottenuto con `malloc`, scrivere `free(*p + 5)` è doppiamente errato perché `*p + 5` è un valore intero (non un puntatore). Ma anche spostare il puntatore (`q = p + 5; free(q);`) provoca **Undefined Behavior** (crash o corruzione dell'heap): a `free()` va sempre passato **esclusivamente l'indirizzo esatto restituito da `malloc`/`calloc`/`realloc`** (cioè `free(p)`), oppure `NULL`.

**17. Aree di memoria in C: dove risiedono variabili automatiche, statiche/globali e dinamiche**
Lo spazio di indirizzamento di un programma C è suddiviso in aree distinte:
* **Stack:** variabili locali automatiche, parametri delle funzioni e record di attivazione delle chiamate. Gestito automaticamente in modalità LIFO.
* **Heap:** memoria allocata dinamicamente a runtime tramite `malloc`, `calloc` e `realloc`; gestita manualmente dal programmatore fino alla chiamata a `free`.
* **Segmento Dati / BSS:** variabili globali e variabili `static` (nel segmento *Data* se inizializzate esplicitamente, in *BSS* se non inizializzate o inizializzate a `0`). Esistono per l'intera durata del programma.
* **Segmento Codice (Text):** le istruzioni macchina eseguibili del programma.

**18. Inizializzazione di un vettore statico senza ciclo `for` e comportamento delle celle non inizializzate**
In C è possibile inizializzare un array direttamente in dichiarazione tramite lista di inizializzazione, senza cicli `for`:
* `int a[5] = {1, 2, 3, 4, 5};` assegna tutti gli elementi a partire da `a[0]`.
* `int a[5] = {0};` azzera tutte le celle dell'array.
* **Celle non esplicitamente inizializzate:** se si fornisce un'inizializzazione *parziale* (es. `int a[5] = {1, 2};`), oppure se l'array è `static` o globale, tutte le celle rimanenti vengono poste automaticamente a **`0`**. Se invece l'array è locale automatico e completamente privo di inizializzatore (`int a[5];`), le celle contengono valori indeterminati (*garbage*).

**19. Aritmetica dei puntatori sui vettori e passaggio di array alle funzioni**
In C il nome di un vettore (nella maggior parte delle espressioni) decade al puntatore al suo primo elemento (`&v[0]`). Con l'aritmetica dei puntatori, `p + i` non aggiunge `i` byte, ma **`i * sizeof(*p)` byte**, puntando direttamente all'elemento `p[i]` (`*(p + i) == p[i]`).
* **Passaggio di un array a una funzione:** l'array **non viene copiato**; viene passato il puntatore al primo elemento (`int f(int a[], int n)` equivale a `int f(int *a, int n)`). Per questo la funzione può modificare direttamente gli elementi originali e occorre passare a parte la dimensione `n`.
* **Evitare modifiche:** per impedire alla funzione di modificare gli elementi si dichiara il parametro `const int a[]` (o `const int *a`); per impedire che la funzione riassegni il puntatore locale si usa `int * const a`.

**20. Matrici (array di array), tipo di `int M[4][3]` e distinzione tra `int (*p)[3]`, `int *p` e `int **v`**
Una matrice statica è un **array di array** memorizzato in modo contiguo per righe (*row-major order*).
* **Tipo di `int M[4][3]`:** `M` è un array di 4 array di 3 interi (`int[4][3]`). Quando viene usata in un'espressione o passata a una funzione, `M` decade a **puntatore a un array di 3 interi**, cioè **`int (*)[3]`** — **non** `int **`! Il tipo `int **` si ha invece solo quando si alloca dinamicamente un array di puntatori ciascuno diretto a una riga.
* **Distinzione tra le dichiarazioni:**
  * `int (*p)[3];` → puntatore a un vettore di 3 interi (`p + 1` avanza di `3 * sizeof(int)` byte).
  * `int *p = &vettore[0];` → puntatore a un singolo `int` (`p + 1` avanza di `sizeof(int)` byte).
  * `int **v;` → puntatore a un puntatore a `int` (`v + 1` avanza di `sizeof(int *)` byte).

**21. Strutture ricorsive (`struct`): cos'è un tipo ricorsivo e perché si usa un puntatore `next`**
Un tipo ricorsivo è una struttura dati la cui definizione fa riferimento a sé stessa (esempi tipici: nodi di liste concatenate e di alberi binari):
```c
struct Nodo {
    int valore;
    struct Nodo *next;
};
```
* **Perché `next` deve essere un puntatore (`struct Nodo *`) e non una variabile `struct Nodo`:** se una `struct Nodo` contenesse direttamente un'altra `struct Nodo` per valore, la sua dimensione sarebbe infinita e il compilatore non potrebbe calcolare `sizeof(struct Nodo)`. Un puntatore invece ha una dimensione fissa e nota (4 o 8 byte), permettendo la definizione ricorsiva.

**22. Operatore `sizeof` e occupazione di memoria di un record (`struct`)**
L'operatore `sizeof` (valutato a tempo di compilazione, salvo il caso dei VLA) restituisce la dimensione in byte di un tipo o di un'espressione.
Per un record (`struct`), la dimensione non è sempre pari alla semplice somma delle dimensioni dei singoli campi: il compilatore può inserire byte di **padding** (riempimento) tra un campo e l'altro o in coda affinché ogni membro sia allineato a un indirizzo multiplo della propria dimensione naturale, ottimizzando gli accessi in memoria da parte della CPU. Di conseguenza `sizeof(struct S) >= somma(sizeof(campi))`.

**23. Che cos'è una `union`**
Una `union` è una struttura composta che può dichiarare membri di tipi diversi, ma **tutti i membri condividono la stessa area di memoria** (con dimensione pari almeno a quella del membro più grande). Per questo motivo è possibile utilizzare validamente **un solo membro alla volta**: scrivere in un membro sovrascrive la memoria occupata dagli altri. È utile per risparmiare memoria quando una variabile deve rappresentare alternativamente tipi diversi.

**24. Stack (Pila): cos'è e come si implementa tramite array**
Lo stack è una struttura dati astratta (ADT) con disciplina di accesso **LIFO** (*Last In, First Out*, come una pila di libri): inserimento (`push`) ed estrazione (`pop`) avvengono esclusivamente dalla cima (*top*), entrambi in tempo $O(1)$.
* **Implementazione con array:** è possibile realizzarlo usando un array di capacità massima `MAX` e un indice intero `top` (inizializzato a `-1`):
  * `push(x)`: se `top < MAX - 1`, incrementa `top` e scrive `stack[top] = x` (altrimenti *stack overflow*).
  * `pop()`: se `top >= 0`, restituisce `stack[top--]` (altrimenti *stack underflow*).

**25. Coda (Queue): cos'è, differenza dalla lista e perché inserimento e cancellazione costano $O(1)$**
La coda è un ADT con disciplina di accesso **FIFO** (*First In, First Out*): gli elementi si inseriscono in fondo (`enqueue`) e si estraggono dalla testa (`dequeue`), ovvero esce per primo l'elemento inserito meno recentemente.
* **Differenza tra coda e lista:** la coda è un tipo astratto con operazioni vincolate alle due estremità (non è ammessa la cancellazione dal centro); la lista è una struttura dati più generale che permette inserimenti, ricerche e cancellazioni in qualsiasi posizione e viene spesso usata come struttura sottostante per implementare una coda.
* **Perché `enqueue` e `dequeue` costano $O(1)$:** mantenendo due puntatori distinti — uno alla **testa (`head`)** e uno alla **coda (`tail`)** — (su lista singolarmente/doppiamente concatenata, oppure tramite indici `head`/`tail` su array circolare), entrambe le operazioni si riducono a un numero costante di aggiornamenti senza mai scorrere gli $n$ elementi (il costo è **$O(1)$**, non $O(\log n)$).

**26. Come contare gli elementi di una coda senza distruggerla**
Se la struttura coda non mantiene già un campo contatore `size` aggiornato a ogni `enqueue`/`dequeue`, rispettando l'interfaccia astratta FIFO si possono contare gli elementi estraendoli uno alla volta e **inserendoli in una coda di appoggio**; al termine del conteggio (quando la coda originale è vuota), si travasano tutti gli elementi dalla coda di appoggio nuovamente nella coda originale, preservandone ordine e contenuto in tempo $O(n)$. (In alternativa, se si ha accesso interno alla lista sottostante, basta scorrere i nodi con un puntatore temporaneo senza rimuoverli.)

**27. Lista circolare e nodo sentinella: definizione, vantaggi e accortezze**
* **Lista circolare:** è una lista collegata in cui il puntatore `next` dell'ultimo nodo non punta a `NULL`, bensì torna a puntare al primo nodo della lista (e, se doppiamente concatenata, `head->prev` punta all'ultimo nodo).
* **A cosa stare attenti:** mancando il marcatore `NULL`, una scansione ingenua rischia un ciclo infinito; occorre quindi memorizzare il nodo di partenza per fermarsi quando si torna a esso, oppure usare una sentinella.
* **Nodo sentinella:** è un nodo speciale fittizio che non memorizza dati utili, ma funge da marcatore fisso di inizio/fine della lista (in lista vuota punta a sé stesso). Si usa spesso nelle liste circolari (soprattutto doppiamente concatenate) perché elimina tutti i casi speciali su testa, coda e lista vuota, semplificando il codice di inserimento e cancellazione.

**28. Cancellazione di un nodo in una lista singolarmente concatenata (`S_L`)**
In una lista singolarmente concatenata ogni nodo conosce solo il successivo (`next`), quindi per eliminare un nodo occorre mantenere due puntatori durante la scansione: `curr` (nodo corrente) e `prev` (nodo precedente).
1. Se la lista è vuota (`head == NULL`), non c'è nulla da eliminare.
2. Si scorre finché `curr != NULL` e `curr->val != chiave`, aggiornando `prev = curr; curr = curr->next;`.
3. Se il nodo è stato trovato:
   * **Cancellazione in testa (`prev == NULL`):** si aggiorna `head = curr->next;`.
   * **Cancellazione in mezzo o in coda:** si aggiorna `prev->next = curr->next;`.
4. Si rilascia la memoria del nodo rimosso con `free(curr)`.

**29. Cancellazione di un nodo (e dell'ultimo nodo) in una lista doppiamente concatenata (`D_L`)**
In una lista doppiamente concatenata ogni nodo ha sia `prev` sia `next`, quindi dato il puntatore al nodo `curr` da eliminare non serve scorrere per trovare il precedente.
* **Collegamento generale:** si aggiorna `curr->prev->next = curr->next` e `curr->next->prev = curr->prev`, poi si libera con `free(curr)`.
* **Tutti i casi da gestire:**
  1. **Lista vuota:** nessuna operazione.
  2. **Lista con un solo elemento (`curr == head && curr == tail`):** si impostano `head = NULL` e `tail = NULL`.
  3. **Cancellazione in testa (`curr == head`):** `head = curr->next; head->prev = NULL;`.
  4. **Cancellazione dell'ultimo nodo (`curr == tail`):** si salva `tmp = tail`, si aggiorna `tail = tail->prev`, se `tail != NULL` si pone `tail->next = NULL` (altrimenti anche `head = NULL`) e si chiama `free(tmp)` — tutto in **$O(1)$**.
  5. **Nodo interno:** si collegano `curr->prev` e `curr->next` tra loro e si chiama `free(curr)`.

**30. È possibile implementare una lista con un array?**
**Sì**, è possibile (ad esempio con un array statico/dinamico contiguo oppure simulando i puntatori `next` con un array di indici detto *lista con cursori*). Tuttavia la rappresentazione contigua su array è scomoda per una lista: richiede una dimensione massima prefissata (o riallocazioni `realloc`) e comporta costo **$O(n)$** per spostare gli elementi a ogni inserimento o cancellazione nel mezzo, perdendo il principale vantaggio delle liste collegate.

**31. Ricerca binaria: funzionamento, complessità, versione ricorsiva, ordinamento preventivo, probabilità e uso su caratteri**
La ricerca binaria individua un elemento `x` in un array **già ordinato** confrontandolo con l'elemento mediano `a[med]` (`med = inizio + (fine - inizio) / 2`):
* se `a[med] == x`, elemento trovato;
* se `x > a[med]`, la ricerca prosegue solo nella metà destra (`med + 1 .. fine`);
* se `x < a[med]`, la ricerca prosegue solo nella metà sinistra (`inizio .. med - 1`).
* **Complessità:** **$O(\log_2 n)$** nel caso peggiore, perché a ogni passo lo spazio di ricerca si dimezza.
* **Versione iterativa vs ricorsiva:** si può implementare in modo ricorsivo mantenendo la stessa complessità temporale **$O(\log_2 n)$**, ma con complessità spaziale $O(\log_2 n)$ sullo stack di chiamata rispetto a $O(1)$ della versione iterativa.
* **Conviene prima ordinare e poi fare ricerca binaria?** La ricerca binaria *richiede* l'array ordinato; tuttavia per una sola ricerca ordinare prima costa almeno $O(n \log n)$ (peggio di una ricerca lineare $O(n)$). Conviene ordinare solo se sullo stesso array verranno effettuate numerose ricerche successive.
* **Probabilità di trovare l'elemento al primo colpo nella mediana:** **$\frac{1}{n}$** (assumendo che l'elemento cercato sia presente nell'array e scelto uniformemente tra gli $n$ elementi).
* **Uso su un vettore di caratteri:** **sì**, purché ordinato, perché ogni carattere corrisponde a un codice numerico ordinato nella tabella ASCII.

**32. Counting Sort: funzionamento, complessità, svantaggi e riduzione della memoria**
Il Counting Sort è un algoritmo di ordinamento **non basato su confronti** e **not in-place**, ideale per ordinare $n$ interi compresi in un intervallo noto e limitato $[0, k]$ (anche con molte ripetizioni):
1. Conta le occorrenze di ogni valore in un array di conteggio `C` di dimensione $k + 1$.
2. Calcola le somme prefisse su `C` per determinare la posizione finale di ogni elemento.
3. Ricostruisce l'array ordinato (stabile) in un array di output `B` di dimensione $n$.
* **Complessità:** tempo **$O(n + k)$** e spazio **$O(n + k)$**.
* **Principale svantaggio:** richiede array di supporto (non è *in-place*), risultando molto dispendioso in memoria e lento quando $k \gg n$ (intervallo molto ampio con pochi elementi).
* **Come ridurre la memoria:** se servono solo le chiavi intere senza dati satellite e non è richiesta la stabilità, si può eliminare l'array di output `B` riscrivendo direttamente l'array originale in base ai conteggi di `C` (spazio $O(k)$). Se però $k$ è enorme rispetto a $n$, occorre cambiare algoritmo (es. Radix Sort o ordinamenti per confronti $O(n \log n)$).

**33. Bubble Sort: funzionamento, caso migliore e caso peggiore**
Il Bubble Sort è un algoritmo di ordinamento *in-place* basato su confronti: scorre ripetutamente l'array confrontando coppie di elementi adiacenti e scambiandole se fuori ordine, facendo "risalire" a ogni passata l'elemento massimo (o minimo) nella sua posizione definitiva in fondo.
* **Caso peggiore:** array ordinato esattamente al contrario → **$O(n^2)$** confronti e scambi.
* **Caso migliore:** array già ordinato → con l'ottimizzazione del **flag di scambio** (che interrompe l'algoritmo se un'intera passata non esegue alcuno scambio) esegue soltanto **$n - 1$ confronti**, cioè **$O(n)$**.

**34. Ordinamento di una lista collegata: Bubble Sort vs Merge Sort**
Su una lista concatenata non si dispone dell'accesso casuale in $O(1)$ tipico degli array.
* Il **Bubble Sort** è semplice da implementare su lista (scambiando valori o puntatori tra nodi adiacenti), ma resta lento nel caso peggiore e medio ($O(n^2)$).
* L'algoritmo asintoticamente **più efficiente per ordinare una lista è il Merge Sort**, che raggiunge complessità **$O(n \log n)$** garantita: divide la lista a metà (es. con due puntatori lento/veloce) e fonde le sottoliste ordinate modificando solo i puntatori `next` senza richiedere array di appoggio.

**35. Definizione di nuovi tipi con `typedef` (e uso con le `struct`)**
La parola chiave `typedef` permette di definire un **alias (sinonimo)** per un tipo di dato esistente, migliorando leggibilità e portabilità del codice (non crea un tipo semanticamente distinto, ma un nuovo nome per lo stesso tipo).
* **Uso più frequente (nelle `struct`):** evita di dover scrivere ogni volta la parola chiave `struct` nelle dichiarazioni:
```c
typedef struct nodo {
    int dato;
    struct nodo *next;
} Nodo;

Nodo *testa = NULL;
```

**36. Scope di una variabile e differenza tra `static` ed `extern`**
Lo **scope** (ambito di visibilità) è la regione di codice (blocco, funzione o unità di traduzione/file) in cui un identificatore è visibile e accessibile.
* **`static` (su variabile locale):** la variabile mantiene lo scope locale alla funzione, ma ha **durata statica** (non viene distrutta al termine della funzione): viene inizializzata una sola volta prima dell'esecuzione (con espressione costante; se omessa vale `0`) e conserva il proprio valore tra chiamate successive.
* **`static` (su variabile o funzione globale):** ne limita la visibilità al solo file sorgente corrente (*internal linkage*).
* **`extern`:** dichiara una variabile o funzione definita in un altro file sorgente (o altrove nel programma), estendendone la visibilità senza allocare nuova memoria.

**37. Costanti `const`, differenza tra `#define` e `const` e principio del minimo privilegio**
Una variabile `const` ha un valore fissato all'inizializzazione che il compilatore impedisce di modificare successivamente.
* **Differenza `#define` vs `const`:**
  * `#define MAX 100` è gestita dal **preprocessore** prima della compilazione: esegue una pura sostituzione testuale, non ha un tipo né rispetta lo scope dei blocchi.
  * `const int MAX = 100;` è gestita dal **compilatore**: ha un tipo preciso, rispetta lo scope, consente controlli di tipo e compare nei simboli di debug.
* **Principio del minimo privilegio:** principio di progettazione e sicurezza secondo cui ogni modulo o funzione deve ricevere solo i permessi strettamente necessari per svolgere il proprio compito. In C si applica ad esempio marcando come `const` i puntatori passati a funzioni che devono solo leggere i dati senza modificarli.

**38. Uso di `const` con i puntatori: dato costante vs puntatore costante**
Quando `const` viene usato insieme ai puntatori, il suo significato dipende dalla posizione rispetto all'asterisco `*` (si legge da destra verso sinistra):
* `const int *p` (oppure `int const *p`): **puntatore a intero costante** — si può modificare l'indirizzo salvato in `p` (`p++`), ma **non** il valore puntato (`*p = 5;` è errore).
* `int * const p`: **puntatore costante a intero** — si può modificare il valore puntato (`*p = 5;`), ma **non** l'indirizzo contenuto in `p` (`p++` è errore).
* `const int * const p`: sia il puntatore sia il valore puntato sono costanti (non modificabili).

**39. Tipi `char`, `unsigned char`, uso dei caratteri come interi e complemento a 2**
In C il tipo `char` occupa **1 byte (8 bit)** ed è a tutti gli effetti un **tipo intero** (i caratteri sono rappresentati tramite il loro codice numerico ASCII, per cui si possono confrontare e usare in espressioni aritmetiche):
* **Valori rappresentabili:** $2^8 = 256$ valori distinti.
* **`signed char`:** intervallo **$[-128, 127]$**.
* **`unsigned char`:** intervallo **$[0, 255]$** (senza segno).
* **Differenza:** l'intervallo di rappresentazione (presenza o assenza del bit di segno; la *signedness* del semplice `char` dipende dall'implementazione).
* **Complemento a 2:** sistema di rappresentazione binaria dei numeri interi con segno in cui l'opposto di un numero si ottiene invertendo tutti i bit e sommando `1`. Elimina la doppia rappresentazione dello zero (`+0`/`-0`) e consente di eseguire somme e sottrazioni con lo stesso circuito sommatore.

**40. Stringhe in C: differenza dagli array di caratteri, confronto (`strcmp`), caratteri comuni tra stringhe ordinate e inversione**
* **Stringa vs array di caratteri:** una stringa in C è un array di `char` terminato obbligatoriamente dal **carattere nullo `'\0'`** (valore ASCII `0`). Senza `'\0'` è un semplice array di caratteri e le funzioni di `<string.h>` non saprebbero dove fermarsi.
* **Confronto tra due stringhe (`strcmp`):** confronta le due stringhe carattere per carattere (fino a `'\0'`) in base ai codici ASCII (ordine lessicografico), restituendo `0` se uguali, `< 0` se la prima precede la seconda, `> 0` altrimenti. Attenzione: nella tabella ASCII **le lettere maiuscole precedono le minuscole** (`'A' = 65 < 'a' = 97`).
* **Trovare tutti i caratteri di `a` presenti in `b` (stringhe ordinate):** `strstr` non è adatta perché cerca una sottostringa *contigua*. Sfruttando l'ordinamento si può eseguire una ricerca binaria in `b` per ogni carattere di `a` in $O(|a| \log |b|)$, oppure — **soluzione ottima** — una scansione lineare a **due indici** (*two pointers*, avanzando l'indice sul carattere minore) in tempo **$O(|a| + |b|)$** e spazio $O(1)$ (in alternativa, tabella booleana ASCII da 256 elementi in $O(|a| + |b|)$).
* **Invertire una stringa sul posto:** si usano due indici, `i = 0` e `j = strlen(s) - 1`; finché `i < j` si scambiano `s[i]` e `s[j]` con una variabile temporanea, incrementando `i` e decrementando `j`.

**41. Passaggio di parametri alle funzioni: parametri formali vs attuali, per valore e simulazione per riferimento**
* **Parametri formali:** le variabili dichiarate tra parentesi nell'intestazione/definizione della funzione (es. `void scambia(int *a, int *b)`).
* **Parametri attuali (argomenti):** i valori o le espressioni effettivamente passati nel punto di chiamata (es. `scambia(&x, &y)`).
* **Meccanismo di passaggio in C:** il C passa sempre i parametri **per valore** (la funzione riceve una copia del parametro attuale). Per modificare una variabile del chiamante si passa per valore il suo **indirizzo tramite puntatore**: dereferenziandolo (`*a`), la funzione agisce direttamente sulla locazione di memoria originale (simulando il passaggio per riferimento).

**42. Passaggio di parametri da riga di comando al `main` (`argc` e `argv`)**
La funzione `main` viene invocata dal sistema operativo all'avvio del programma e può ricevere argomenti da riga di comando mediante la firma:
```c
int main(int argc, char *argv[])
```
* **`argc`** (*argument count*): numero intero di argomenti passati (sempre $\ge 1$, perché include il nome dell'eseguibile).
* **`argv`** (*argument vector*): array di puntatori a stringa (`char *`), dove `argv[0]` è il nome/percorso con cui è stato lanciato il programma, `argv[1] .. argv[argc - 1]` sono gli argomenti testuali inseriti dall'utente e `argv[argc]` è garantito `NULL`.

**43. Cicli `for` vs `while`, cicli infiniti, `break` e `continue`**
* **`for` vs `while`:** il ciclo `for` è preferibile quando inizializzazione, condizione e passo di aggiornamento sono ben definiti (es. numero noto di iterazioni o scorrimento con indice); il `while` quando si verifica semplicemente una condizione di permanenza senza una struttura fissa di incremento.
* **Ciclo infinito:** si scrive `while (1) { ... }` con il `while`, oppure `for (;;) { ... }` omettendo tutte e tre le espressioni del `for`.
* **`break`:** termina immediatamente il ciclo (o lo `switch`) più interno in cui si trova, passando all'istruzione successiva al ciclo.
* **`continue`:** interrompe solo l'iterazione corrente del ciclo e salta direttamente all'iterazione successiva (eseguendo prima lo step di aggiornamento nel caso del `for`).

**44. Espressioni in C, valori vero/falso e `NULL`**
* **Espressione in C:** qualunque combinazione sintatticamente valida di operandi (costanti, variabili, chiamate a funzione) e operatori che viene valutata producendo un valore (ed eventualmente effetti collaterali). L'espressione più semplice è una singola costante o variabile (es. `5`, `x`, oppure un incremento come `i++`).
* **Valori vero e falso in C:** `0` rappresenta **falso**, mentre qualsiasi valore diverso da `0` (tipicamente `1`) rappresenta **vero**. Dallo standard C99 è disponibile anche `<stdbool.h>` con il tipo `bool` e le costanti `true` (`1`) e `false` (`0`).
* **`NULL`:** è una macro standard (definita es. in `<stddef.h>` / `<stdlib.h>`) che rappresenta il **puntatore nullo**, ossia un puntatore che non fa riferimento ad alcuna locazione valida di memoria.

**45. Notazione della complessità della ricerca binaria e dimostrazione**
Per un array ordinato di dimensione $n$:
* **Caso migliore:** **$\Omega(1)$** (o $\Theta(1)$) — l'elemento cercato coincide subito con l'elemento mediano al primo confronto.
* **Caso peggiore (e medio):** **$O(\log_2 n)$** (più precisamente **$\Theta(\log n)$**) — in termini di confronti, lo spazio di ricerca si dimezza a ogni passo.

**Dimostrazione (metodo dello srotolamento / dimezzamento successivo):**
* Sia $T(n)$ il tempo di esecuzione nel caso peggiore. A ogni iterazione (o chiamata ricorsiva) si esegue un numero costante $c$ di operazioni elementari (calcolo di `med` e confronti) e ci si riduce a un sottoarray di dimensione al più $\lfloor n / 2 \rfloor$:
  $$T(n) = T(n/2) + c, \qquad T(1) = c$$
* Svolgendo la ricorrenza per $k$ passi:
  $$T(n) = T(n/2^2) + 2c = T(n/2^3) + 3c = \dots = T(n/2^k) + k \cdot c$$
* L'algoritmo termina quando la porzione residua contiene $1$ elemento, cioè quando:
  $$\frac{n}{2^k} = 1 \implies 2^k = n \implies k = \log_2 n$$
* Sostituendo $k = \log_2 n$:
  $$T(n) = T(1) + c \cdot \log_2 n = c + c \log_2 n = \Theta(\log n) \in O(\log_2 n)$$
* *(Con $n$ qualsiasi non potenza di 2, il numero massimo di iterazioni è $\lfloor \log_2 n \rfloor + 1$, che appartiene comunque a $O(\log_2 n)$.)*
* **Complessità spaziale:** **$O(1)$** nella versione iterativa; **$O(\log_2 n)$** nella versione ricorsiva (un record di attivazione per ciascuna delle $\approx \log_2 n$ chiamate sullo stack).

**46. Come funziona l'inserimento in coda in una lista**
Per inserire un nuovo valore `val` alla fine (in coda) di una lista collegata si crea innanzitutto il nuovo nodo e se ne imposta `next = NULL`:
```c
typedef struct nodo {
    int dato;
    struct nodo *next;
} Nodo;

/* Caso 1: lista singolarmente concatenata con solo puntatore head — O(n) */
void inserisci_in_coda(Nodo **head, int val) {
    Nodo *nuovo = (Nodo *)malloc(sizeof(Nodo));
    if (nuovo == NULL) return;
    nuovo->dato = val;
    nuovo->next = NULL;

    if (*head == NULL) {
        *head = nuovo;          /* lista vuota: il nuovo nodo diventa la testa */
        return;
    }
    Nodo *curr = *head;
    while (curr->next != NULL) { /* scorre fino all'ultimo nodo */
        curr = curr->next;
    }
    curr->next = nuovo;         /* collega l'ultimo nodo al nuovo */
}
```
* **Casi da gestire:**
  1. **Lista vuota (`head == NULL`):** il nuovo nodo diventa il primo (e unico) nodo, quindi si aggiorna `head = nuovo` (e `tail = nuovo` se presente).
  2. **Lista non vuota:** si aggancia `nuovo` al campo `next` dell'ultimo nodo corrente.
* **Complessità e ottimizzazione con puntatore `tail`:**
  * **Solo `head` (`S_L`):** occorre scorrere tutti gli $n$ nodi per trovare l'ultimo (`curr->next == NULL`) → tempo **$O(n)$**.
  * **Con puntatore `tail` (`S_L` o `D_L`):** si collega direttamente `tail->next = nuovo` (in `D_L` anche `nuovo->prev = tail`), poi `tail = nuovo` → tempo **$O(1)$** senza alcuno scorrimento.
* **Nota sul doppio puntatore (`Nodo **head`):** si passa l'indirizzo di `head` affinché la funzione possa modificare il puntatore originale nel caso di lista vuota (in alternativa la funzione può restituire il nuovo `Nodo *head`).

---

<a id="domande-piu-quotate"></a>
## Domande Più Quotate (su 19 esami: 18 Gennaio 2021 + 1 Dicembre 2026)

Classifica degli argomenti e delle domande chieste più frequentemente dal **Prof. Daniel Riccio** nei 19 orali raccolti (18 dal PDF di Gennaio 2021 + 1 resoconto di Dicembre 2026), con il riferimento diretto al numero della domanda in questo documento:

### Top 1 — Presenti in 5–6 esami su 19 (Altissima probabilità)
* **Puntatori, dereferenziazione, `void *` e casting** *(6/19 esami)* → Domande **#10**, **#11**, **#12**
* **Strutture ricorsive e liste (inserimento/cancellazione `S_L`/`D_L`, circolari, sentinella)** *(6/19 esami)* → Domande **#21**, **#27**, **#28**, **#29**, **#46**
* **Allocazione dinamica (`malloc`, `calloc`, `free` ed errori tipici)** *(5/19 esami)* → Domande **#14**, **#15**, **#16**
* **Coda (FIFO, costo $O(1)$, confronto con lista, conteggio elementi)** *(5/19 esami)* → Domande **#25**, **#26**
* **Ricorsione, record di attivazione sullo stack e stack esplicito** *(5/19 esami)* → Domande **#1**, **#2**, **#3**, **#4**
* **Stringhe e caratteri (`'\0'`, `strcmp` ASCII, `char`/`unsigned char`, inversione)** *(5/19 esami)* → Domande **#39**, **#40**

### Top 2 — Presenti in 3–4 esami su 19 (Molto frequenti)
* **Ricerca binaria (funzionamento, complessità, dimostrazione, iterativa/ricorsiva)** *(4/19 esami)* → Domande **#31**, **#45**
* **Complessità di algoritmo, complessità del problema, $O$-grande e dimostrazione** *(4/19 esami)* → Domande **#8**, **#9**, **#45**
* **Stack (LIFO, implementazione su array e stack esplicito)** *(4/19 esami)* → Domande **#4**, **#24**
* **Passaggio di parametri, array a funzioni, `const` e `argc`/`argv`** *(4/19 esami)* → Domande **#19**, **#38**, **#41**, **#42**
* **Bubble Sort e ordinamento di liste** *(4/19 esami)* → Domande **#33**, **#34**
* **Counting Sort (funzionamento, $O(n + k)$, svantaggi in memoria)** *(3/19 esami)* → Domanda **#32**
* **Sequenza di Fibonacci (ricorsiva, $O(2^n)$ e versione iterativa)** *(3/19 esami)* → Domanda **#6**

### Altre Domande Ricorrenti — Presenti in 2 esami su 19
* **Torre di Hanoi e complessità $O(2^n)$** → Domanda **#7**
* **`sizeof` e dimensione di una `struct`** → Domanda **#22**
* **`union`** → Domanda **#23**
* **`typedef` (soprattutto con `struct`)** → Domanda **#35**
* **Scope, `static` ed `extern`** → Domanda **#36**
* **Costanti `const` e `#define`** → Domande **#37**, **#38**
* **Cicli infiniti (`while` / `for`), `break` e `continue`** → Domanda **#43**

<!-- Per aggiungere nuove domande in futuro, prosegui la numerazione da **47. ...** sopra il separatore `---` e aggiorna la sezione "Domande Più Quotate" se necessario. -->
