# Domande Orale — Programmazione 1 (Prof. Daniel Riccio)

> Raccolta di domande ed esperienze dell'esame orale di **Programmazione 1** con il **Prof. Daniel Riccio**.
>
> - **Fonte originale:** [Domande Orale Riccio - Gennaio 2021.pdf](./Domande%20Orale%20Riccio%20-%20Gennaio%202021.pdf)
> - **Nota collaborativa:** Questo file è pensato per essere ampliato nel tempo con nuovi appelli, risposte più dettagliate ed esempi di codice C. Le note contrassegnate con **`Nota:`** o **`Nota correttiva:`** integrano risposte mancanti o correggono imprecisioni presenti negli appunti originali degli studenti.

---

## Argomenti Più Richiesti (Riepilogo Rapido)

- **Ricorsione e Complessità:** ricorsione vs iterazione, record di attivazione sullo stack, stack esplicito, Fibonacci, Torre di Hanoi, complessità di tempo dell'algoritmo e complessità del problema, notazione $O$-grande.
- **Puntatori e Memoria:** puntatori e dereferenziazione, `void *` e cast (implicito/esplicito), `malloc` / `calloc` / `free`, aritmetica dei puntatori, array vs matrici (`int (*)[N]` vs `int **`), aree di memoria (stack, heap, dati/BSS).
- **Strutture Dati:** strutture ricorsive (`struct`), `sizeof` e allineamento, stack (LIFO, implementazione su array), code (FIFO, operazioni in $O(1)$, conteggio elementi), liste singolarmente/doppiamente concatenate e circolari, nodo sentinella, inserimento e cancellazione.
- **Algoritmi di Ricerca e Ordinamento:** ricerca binaria (iterativa e ricorsiva, $O(\log_2 n)$), Bubble Sort (caso migliore e peggiore), Counting Sort ($O(n + k)$, vantaggi e svantaggi), ordinamento di liste.
- **Linguaggio C:** `typedef`, `union`, `const`, `static`, `extern`, `#define` vs `const`, scope, `char` / `unsigned char` e complemento a 2, stringhe (`'\0'`, `strcmp`, inversione stringa), cicli `for` / `while` / `break` / `continue`, parametri formali/attuali e argomenti del `main` (`argc`, `argv`).

---

## Appello Gennaio 2021 (Prime 18 persone)

### Persona 1

- **Che cos'è la ricorsione?**
  Una funzione che nella sua definizione chiama sé stessa.
- **Differenza tra ricorsione e iterazione?**
  Una funzione iterativa costruisce parte della soluzione a ogni passo tramite cicli fino alla soluzione totale. Una funzione ricorsiva riduce gradualmente il problema fino al caso base, per poi ricomporre la soluzione totale durante la risalita dalle chiamate precedenti.
- **Quando si usa la ricorsione, pur sapendo che è meno efficiente?**
  La ricorsione permette di scrivere codice più breve e intuitivo, soprattutto su strutture o problemi definiti ricorsivamente. Lo svantaggio è il peso sullo stack dei record di attivazione, perché ogni chiamata alloca un nuovo frame in memoria.
- **C'è un modo per mantenere il meccanismo evitando di attivare record di attivazione ricorsivi?**
  Sì, usando uno **stack esplicito** che simula manualmente le chiamate della funzione in forma iterativa.
- **Che cos'è uno stack?**
  È una struttura dati astratta con modalità di accesso **LIFO** (*Last In, First Out*).
- **Ci sono casi in cui una funzione ricorsiva non si può riscrivere in modo iterativo?**
  In teoria ogni funzione ricorsiva può essere resa iterativa (al limite simulando lo stack di chiamata), ma in alcuni casi il codice iterativo diventa molto meno leggibile e più scomodo da scrivere.
- **Definizione di complessità di tempo? E complessità del problema?**
  La complessità temporale di un algoritmo è il numero di operazioni elementari (a costo costante) eseguite dall'algoritmo in funzione della dimensione dell'input.
  - *Nota:* La **complessità del problema** è la complessità del miglior algoritmo possibile che risolve quel problema (limite inferiore intrinseco).

### Persona 2

- **Cosa sono i puntatori e come funzionano?**
  Un puntatore è una variabile che contiene l'indirizzo di memoria di un'altra locazione/variabile. Quando si dichiara una variabile le viene associato un indirizzo in memoria, e il puntatore memorizza tale indirizzo.
- **Allocazione di memoria dinamica invece che statica?**
  Si ricorre all'allocazione dinamica quando non si conosce a tempo di compilazione quanto spazio sarà necessario. In C si usano funzioni come `malloc` e `calloc`: `calloc` inizializza i byte allocati a `0`, mentre `malloc` lascia il contenuto non inizializzato.
- **Cos'è la ricerca binaria e come funziona?**
  Serve a cercare un elemento in un array **già ordinato**. Si confronta il valore cercato con l'elemento mediano `med`: se è maggiore si continua nella metà destra (`med + 1 .. fine`), se è minore nella metà sinistra (`inizio .. med - 1`).
  - **Complessità?** $O(\log_2 n)$.
- **Conviene prima ordinare l'array e poi fare la ricerca binaria?**
  La ricerca binaria richiede necessariamente che l'array sia ordinato.
  - *Nota:* Per una singola ricerca non conviene ordinare prima (l'ordinamento costa almeno $O(n \log n)$, più di una ricerca lineare $O(n)$); conviene se si devono effettuare numerose ricerche sullo stesso insieme di dati.
- **Complessità del Counting Sort?**
  $O(n + k)$, dove $n$ è il numero di elementi e $k$ l'ampiezza dell'intervallo dei valori.
  - **Qual è il principale svantaggio?** Richiede array di supporto (non è *in-place*), quindi consuma molta memoria, soprattutto quando $k \gg n$.
  - **Si può avere un Counting Sort efficiente senza allocare tutta questa memoria?**
    - *Nota (risposta mancante negli appunti originali):* Se servono solo i valori ordinati (senza dati satellite e senza preservare la stabilità), si può riscrivere direttamente l'array originale usando il solo array dei conteggi di dimensione $k$, eliminando l'array di output. Se invece $k$ è molto grande rispetto a $n$, non è possibile ridurre l'array dei conteggi mantenendo lo schema del Counting Sort e conviene passare ad altri algoritmi (es. Radix Sort o ordinamenti per confronti).

### Persona 3

- **Che cos'è una struttura ricorsiva?**
  Una struttura dati che contiene al suo interno un riferimento (puntatore) a un elemento dello stesso tipo.
  - **Quando definiamo una struttura ricorsiva, perché inseriamo un puntatore `next` invece di una variabile del tipo della struttura stessa?**
    Perché un campo del tipo della struttura stessa porterebbe a una dimensione infinita (il compilatore non potrebbe calcolare la `sizeof`), mentre un puntatore a struttura ha una dimensione fissa e nota.
- **Quanta memoria occupa un record (`struct`)?**
  La somma delle dimensioni dei tipi dei campi contenuti nella struttura.
  - *Nota correttiva:* Il compilatore può aggiungere byte di **padding** per rispettare i vincoli di allineamento in memoria, quindi `sizeof(struct ...)` può essere maggiore della semplice somma delle dimensioni dei campi.
- **Come fa a calcolare `sizeof` di una `struct`?**
  Calcola la dimensione complessiva a tempo di compilazione sommando le dimensioni dei campi e l'eventuale *padding* di allineamento.
- **Quanto è grande un puntatore?**
  4 byte su architetture a 32 bit e 8 byte su architetture a 64 bit.
  - *Nota correttiva:* Negli appunti originali è scritto "vale quanto un `int`", ma su sistemi a 64 bit (LP64/LLP64) `int` resta tipicamente di 4 byte mentre un puntatore occupa 8 byte.
- **Che cos'è una coda?**
  Una struttura dati astratta con politica di accesso **FIFO** (*First In, First Out*): si inserisce in coda (*enqueue*) e si estrae dalla testa (*dequeue*) l'elemento inserito meno recentemente.
- **Che cos'è una lista circolare?**
  Una lista in cui il puntatore `next` dell'ultimo nodo punta al primo nodo della lista anziché a `NULL`.
  - **A cosa bisogna stare attenti in una lista circolare?**
    A riconoscere la fine della scansione per evitare cicli infiniti (poiché non c'è `NULL`): ci si ferma tornando al nodo iniziale oppure utilizzando un nodo fittizio **sentinella**.
- **Quanto costa inserimento e cancellazione in una coda?**
  $O(1)$, mantenendo sia un puntatore alla testa sia un puntatore alla coda (così non serve scorrere la lista per raggiungere l'estremità).

### Persona 4

- **Perché inserire e togliere in una coda costa $O(1)$?**
  Perché mantenendo un puntatore alla testa e uno alla coda (in lista collegata o doppiamente concatenata), sia l'inserimento in fondo sia l'estrazione in testa richiedono un numero costante di aggiornamenti di puntatori senza dover scorrere la lista.
- **Cos'è una sentinella in una lista?**
  È un nodo speciale che non contiene dati applicativi ma marca l'inizio o la fine della lista.
  - **Quando si usa la sentinella?** Soprattutto nelle liste circolari (o doppiamente concatenate circolari), per semplificare le operazioni di inserimento/cancellazione eliminando casi limite su testa/coda e lista vuota.
- **In una lista doppiamente concatenata (DL / bidirezionale), come si fa la cancellazione di un nodo?**
  Si individua il nodo `curr` da eliminare, si collega il campo `next` del nodo precedente al nodo successivo (`curr->prev->next = curr->next`), si collega il campo `prev` del nodo successivo al nodo precedente (`curr->next->prev = curr->prev`) e infine si libera la memoria con `free(curr)`.
  - **Quali sono i casi?** Lista vuota, lista con un solo elemento, cancellazione in testa, cancellazione in coda e cancellazione di un nodo interno in una lista con $n$ elementi.
  - **Una coda può essere eliminata dal centro?**
    - *Nota (risposta mancante negli appunti originali):* No: secondo la specifica dell'ADT coda (FIFO), le uniche operazioni ammesse sono inserimento in coda ed estrazione dalla testa.
- **Cos'è un array di array?**
  Una matrice (array bidimensionale).
- **Data una matrice `M` di dimensione `4x3` (`int M[4][3]`), `M` che tipo è?**
  - *Risposta negli appunti:* `int **` (puntatore a puntatori).
  - *Nota correttiva:* Per una matrice statica `int M[4][3]`, `M` ha tipo `int[4][3]` e nelle espressioni decade a **puntatore a un array di 3 interi**, cioè `int (*)[3]`, **non** `int **`. Il tipo `int **` si ha invece allocando dinamicamente un array di puntatori alle singole righe.
- **Distinzione tra puntatore a vettore di 3 interi e puntatore a puntatore di interi?**
  - *Risposta negli appunti:* `int *p = &vettore[0];` e `int **v;`.
  - *Nota correttiva:* Un puntatore a un vettore di 3 interi si dichiara `int (*p)[3];` (incrementando `p` ci si sposta di `3 * sizeof(int)` byte), mentre `int *p = &vettore[0];` è un puntatore al singolo primo intero e `int **v;` è un puntatore a un puntatore a `int`.

### Persona 5

- **Che cos'è lo scope di una variabile?**
  La porzione di codice (blocco, funzione o file) in cui la variabile è visibile e accessibile.
- **Che cos'è una variabile statica (`static`)?**
  Se dichiarata dentro una funzione, è una variabile locale alla funzione ma con durata estesa all'intera esecuzione del programma: viene inizializzata una sola volta e conserva il proprio valore tra chiamate successive della funzione.
  - **Qual è il vincolo di una variabile statica?**
    - *Risposta negli appunti:* Va inizializzata.
    - *Nota:* L'eventuale inizializzatore deve essere un'espressione costante (valutabile a tempo di compilazione); se omesso, in C viene inizializzata automaticamente a `0`.
- **Che cos'è una costante (`const`)?**
  Una variabile il cui valore è fissato all'inizializzazione e non può essere modificato successivamente.
  - **Perché si usa?** Per proteggere i dati da modifiche accidentali e rendere esplicite le intenzioni nel codice.
- **Differenza tra dichiarare una `#define` e definire un identificatore `const`?**
  Della `#define` si occupa il **preprocessore** (sostituzione testuale prima della compilazione, senza tipo né scope di blocco), mentre di `const` si occupa il **compilatore** (possiede tipo, scope e controlli di tipo).
- **Principio del minimo privilegio?**
  Principio di sicurezza e buona progettazione secondo cui a un utente o a una componente di codice si concedono solo i permessi minimi necessari per svolgere il proprio compito (in C, ad esempio, passare parametri con `const` se una funzione deve solo leggerli).
- **Ci sono casi in cui è meglio usare un ciclo `for` rispetto a un `while`?**
  Il `for` è preferibile quando il ciclo ha inizializzazione, condizione e aggiornamento ben definiti (tipicamente quando il numero di iterazioni è noto o guidato da un contatore); il `while` quando è presente solo una condizione di permanenza.
- **In che modo scrivo un ciclo infinito con un `while`?**
  Rendendo la condizione sempre vera, ad esempio `while (1) { ... }`.
  - **Per uscire da questo loop?** Con l'istruzione `break` (o `return`).
- **Cosa fa `continue`?**
  Interrompe l'iterazione corrente del ciclo e passa direttamente alla valutazione della condizione per l'iterazione successiva.
- **Complessità caso migliore del Bubble Sort?**
  $n - 1$ confronti, cioè $O(n)$, usando la versione ottimizzata con flag che si arresta se in una passata non avvengono scambi (array già ordinato).

### Persona 6

- **Come funziona la definizione di un nuovo tipo?**
  Tramite la parola chiave `typedef`.
  - **Come usare `typedef` come tipo e come dichiarazione?**
    - *Nota (domanda da rivedere negli appunti originali):* `typedef` definisce un **alias** (sinonimo) per un tipo esistente — ad esempio `typedef struct nodo { int val; struct nodo *next; } Nodo;` — permettendo poi di scrivere `Nodo x;` al posto di `struct nodo x;`.
- **Che cos'è un puntatore a `void` (`void *`)?**
  Un puntatore generico di cui non è specificato il tipo del dato puntato.
  - **Se non avessi il `void *` in una `malloc`, cosa succede?**
    - *Nota (risposta mancante negli appunti originali):* Senza `void *`, `malloc` non potrebbe restituire un puntatore generico convertibile a qualsiasi tipo di dato; occorrerebbero funzioni di allocazione diverse per tipo (oppure un tipo byte generico come `char *`, usato nel C pre-ANSI).
- **Come si chiama l'operazione che trasforma un puntatore a `void` in un tipo diverso?**
  *Casting* (conversione di tipo).
- **Differenza tra cast implicito ed esplicito?**
  Il cast implicito è eseguito automaticamente dal compilatore secondo le regole del linguaggio; quello esplicito è forzato dal programmatore tramite `(tipo) espressione`.
  - *Nota:* In C (a differenza del C++) `void *` si converte anche implicitamente in qualsiasi puntatore a oggetto `T *`, ma molti docenti preferiscono comunque vedere il cast esplicito con `malloc`.
- **Quanti valori può comprendere una variabile di tipo `char`?**
  $2^8 = 256$ valori (per `signed char` l'intervallo è $[-128, 127]$).
- **Con un `unsigned char`?**
  Da `0` a `255` ($[0, 255]$).
- **Differenza tra `char` e `unsigned char`?**
  L'intervallo di rappresentazione (presenza o assenza del segno).
- **Che cos'è il complemento a 2?**
  Una rappresentazione binaria dei numeri interi con segno (si invertono i bit del modulo e si somma 1), che elimina la doppia rappresentazione dello zero e consente di eseguire somme e sottrazioni con la stessa logica circuitale.

### Persona 7

- **Come funziona il Counting Sort?**
  È un algoritmo di ordinamento non basato su confronti e *not in-place*, efficace quando i valori da ordinare sono interi in un intervallo limitato $[0, k]$ (anche con molte ripetizioni). Usa un array di conteggio delle occorrenze (e somme prefisse) e un array di output di supporto per collocare gli elementi in ordine.
- **Complessità?**
  $O(n + k)$, dove $n$ è la dimensione dell'array da ordinare e $k$ la dimensione dell'array dei conteggi.
- **Modo più efficiente per ordinare una lista?**
  - *Risposta negli appunti:* Bubble Sort ("costa meno").
  - *Nota correttiva:* Il Bubble Sort è semplice su liste ma ha complessità $O(n^2)$. L'algoritmo più efficiente per ordinare una lista concatenata è il **Merge Sort** in $O(n \log n)$, poiché accede agli elementi sequenzialmente e fonde sottoliste riagganciando solo i puntatori.
- **Che cos'è la sequenza di Fibonacci?**
  È una successione di numeri interi in cui i primi due termini sono `1` e `1` (oppure `0` e `1`) e ogni termine successivo è la somma dei due precedenti. In forma ricorsiva ingenua genera $O(2^n)$ chiamate:

  ```c
  long fib(long n) {
      if (n <= 1)
          return 1;
      else
          return fib(n - 1) + fib(n - 2);
  }
  ```

  *(Nota correttiva: negli appunti originali c'era un refuso `fib(n + 2)` al posto di `fib(n - 2)`.)*
  - **Come migliorarlo?**
    - *Risposta negli appunti:* Usando uno stack esplicito.
    - *Nota correttiva:* Lo stack esplicito elimina la ricorsione di sistema ma ripete comunque i sottoproblemi mantenendo complessità $O(2^n)$. Per scendere a $O(n)$ conviene usare una soluzione **iterativa** con due variabili d'appoggio (spazio $O(1)$) oppure la **memoizzazione** (programmazione dinamica).
- **Che cos'è la Torre di Hanoi?**
  È un rompicapo matematico con tre paletti e $n$ dischi di diametro diverso impilati in ordine decrescente su un paletto: occorre spostare l'intera pila su un altro paletto muovendo un disco alla volta e senza mai poggiare un disco più grande sopra uno più piccolo.
  - **Complessità?** $2^n - 1$ mosse, quindi $O(2^n)$.
- **Che cos'è una `union`?**
  È una struttura composta in cui i membri condividono la stessa area di memoria (grande almeno quanto il campo più grande), per cui se ne può utilizzare validamente uno solo alla volta.

### Persona 8

- **Allocazione dinamica della memoria?**
  Si usa quando la quantità di memoria necessaria è nota solo a tempo di esecuzione, tramite `malloc` / `calloc` (es. `int *t = (int *)malloc(sizeof(int));`).
- **Puntatore a `void`?**
  Puntatore generico privo di tipo associato (vedi anche Persona 6 e Persona 11).
- **Posso deallocare con `free` un vettore dichiarato come `int v[10]`?**
  No: `v` è allocato staticamente sullo stack (non sull'heap con `malloc`/`calloc`), e inoltre `v` non è un puntatore modificabile.
  - **Chi si occupa di deallocarlo?** Viene deallocato automaticamente al termine del blocco/funzione quando il record di attivazione viene rimosso dallo stack.
- **Aritmetica dei puntatori sui vettori?**
  Il nome di un vettore decade a puntatore al suo primo elemento (`&v[0]`). Sommare un intero `i` a un puntatore `p` sposta l'indirizzo di `i * sizeof(*p)` byte, puntando all'elemento `p[i]`.
- **Creo un array dinamico con `malloc`, poi tramite aritmetica dei puntatori faccio `*p + 5`, e dealloco con `free(*p + 5)`: qual è il problema?**
  - *Risposta negli appunti:* `free(*p + 5)` non ha senso perché `*p` è un elemento e non un puntatore; suggeriva `q = p + 5; free(q);`.
  - *Nota correttiva:* Ci sono **due** problemi distinti:
    1. `*p + 5` dereferenzia `p` e somma `5` al valore intero, non è un puntatore.
    2. Anche `free(p + 5)` è **errato (Undefined Behavior)**: a `free()` va passato **esclusivamente** il puntatore esatto restituito da `malloc`/`calloc`/`realloc` (oppure `NULL`), quindi `free(p)`.
- **Differenza tra una stringa e un array di caratteri?**
  In C una stringa è un array di caratteri che termina con il carattere terminatore nullo `'\0'`.
- **Posso contare quante volte una funzione ricorsiva viene chiamata?**
  Sì, incrementando un contatore a ogni invocazione (ad esempio tramite variabile `static` locale, variabile globale o passando un `int *contatore` come parametro).
- **Differenza tra `static` ed `extern`?**
  - `static`: su una variabile locale ne conserva il valore tra chiamate successive; su variabili/funzioni globali ne limita la visibilità al singolo file sorgente (*internal linkage*).
  - `extern`: dichiara una variabile o funzione definita in un altro file (o altrove nel programma) estendendone la visibilità senza allocare nuova memoria.
- **Differenza tra coda e lista?**
  La coda è un tipo di dato astratto con accesso vincolato **FIFO** (inserimento in coda, estrazione in testa); la lista è una struttura dati lineare/ricorsiva più generale che consente accessi, inserimenti e cancellazioni in qualsiasi posizione (e può essere usata per implementare una coda).

### Persona 9

- **Che cos'è la Torre di Hanoi e qual è la sua complessità?**
  Rompicapo matematico con tre paletti e $n$ dischi in ordine decrescente da trasferire rispettando la regola di non porre mai un disco più grande su uno più piccolo. Complessità: $O(2^n)$ ($2^n - 1$ mosse), dove $n$ è il numero di dischi.
- **Complessità del problema di Fibonacci?**
  - *Risposta negli appunti:* Sempre $2^n$.
  - *Nota correttiva:* $O(2^n)$ è la complessità dell'**algoritmo ricorsivo ingenuo**, non del problema; iterativamente si risolve in $O(n)$ (e con esponenziazione di matrici in $O(\log n)$).
  - **Cicli in Fibonacci?**
    - *Nota (risposta mancante negli appunti originali):* Nella versione iterativa basta un singolo ciclo `for` che aggiorna a ogni passo gli ultimi due valori (`a`, `b`), in tempo $O(n)$ e spazio $O(1)$.
- **Che cos'è la complessità?**
  La misura delle risorse (in particolare tempo/numero di passi o spazio in memoria) necessarie a un algoritmo per risolvere un problema al crescere della dimensione $n$ dell'input.
- **Che cos'è la complessità del problema?**
  La complessità del miglior algoritmo possibile che risolve quel problema.
- **Cos'è uno stack?**
  Una struttura dati astratta di tipo **LIFO** (*Last In, First Out*), assimilabile a una pila di libri.
- **È possibile implementare uno stack in un array?**
  Sì, allocando un array di dimensione fissata (o ridimensionabile) e mantenendo un indice `top` che indica la cima dello stack e controlla overflow/underflow.
- **Come si calcola la dimensione di un tipo?**
  Con l'operatore `sizeof`.
  - **Con un record (`struct`) come funziona?** Restituisce la somma delle dimensioni dei campi contenuti più l'eventuale *padding* di allineamento.
- **Ciclo infinito con il `for`?**
  Omettendo le tre espressioni tra parentesi: `for (;;) { ... }`.
  - **Per uscire dal ciclo infinito?** Con l'istruzione `break`.
- **Come funziona il Bubble Sort?**
  Algoritmo di ordinamento *in-place* che confronta e scambia coppie di elementi adiacenti fuori ordine, portando a ogni passata l'elemento massimo (o minimo) nella sua posizione finale.
  - **Caso peggiore?** Array ordinato esattamente al contrario rispetto all'ordine desiderato ($O(n^2)$ confronti e scambi).

### Persona 10

- **Come funziona la ricerca binaria?**
  Applicabile solo su array già ordinati: confronta l'elemento cercato con l'elemento mediano e restringe la ricerca alla metà precedente o successiva.
  - **Probabilità di trovare l'elemento al primo colpo nella mediana?** $\frac{1}{n}$ (assumendo che l'elemento sia presente e scelto uniformemente tra gli $n$ elementi).
- **Se ho un vettore di caratteri posso fare la ricerca binaria?**
  Sì, purché il vettore sia ordinato, perché i caratteri hanno un ordinamento numerico definito dalla codifica ASCII.
- **Posso usare i caratteri come tipo intero?**
  Sì: in C `char` (così come `signed char` e `unsigned char`) è a tutti gli effetti un tipo intero a 1 byte.
- **Che cos'è un tipo ricorsivo?**
  - *Nota (risposta mancante negli appunti originali):* Un tipo definito facendo riferimento a sé stesso; in C si realizza con una `struct` che contiene un puntatore al proprio stesso tipo (es. nodo di lista o albero).
- **Si può dichiarare una variabile di tipo `void`?**
  - *Nota (risposta mancante negli appunti originali):* No (`void x;` è un errore di compilazione).
  - **Perché?** Perché `void` è un tipo incompleto privo di dimensione, quindi il compilatore non sa quanta memoria riservare; sono ammessi solo puntatori `void *`.
- **Come si effettua una cancellazione in una lista singolarmente concatenata (`S_L`)?**
  - *Nota (risposta mancante negli appunti originali):* Si scorre la lista mantenendo `curr` e il nodo precedente `prev`. Trovato il nodo da rimuovere: se è in testa (`prev == NULL`) si aggiorna `head = curr->next`, altrimenti `prev->next = curr->next`; infine si libera la memoria con `free(curr)`.

### Persona 11

- **Passaggio di parametri del `main` / funzione?**
  Il `main` viene invocato dal sistema operativo all'avvio del programma e può ricevere argomenti da riga di comando con firma `int main(int argc, char *argv[])`, dove `argc` è il numero di argomenti e `argv` è un array di stringhe (ciascuna un parametro, con `argv[0]` nome del programma).
- **Se passo come parametro un array?**
  - *Risposta negli appunti:* "Lo copiamo con `strcpy`".
  - *Nota correttiva:* In C un array passato a funzione non viene copiato: decade a puntatore al primo elemento (`T *`), quindi la funzione opera direttamente sull'array originale (spesso si passa anche la lunghezza `n`). `strcpy` serve solo per copiare esplicitamente una stringa C in un altro buffer.
- **Quando dichiaro `const`, si riferisce a diversi elementi?**
  - *Nota (risposta mancante negli appunti originali):* Con i puntatori dipende dalla posizione di `const` rispetto a `*`:
    - `const int *p` (o `int const *p`): dato puntato costante, puntatore modificabile;
    - `int * const p`: puntatore costante, dato puntato modificabile;
    - `const int * const p`: sia puntatore sia dato puntato costanti.
- **Può succedere che si possa cambiare il contenuto e non il valore del puntatore (o viceversa)?**
  - *Nota (risposta mancante negli appunti originali):* Sì: con `int * const p` si può modificare `*p` (il contenuto) ma non `p` (l'indirizzo); con `const int *p` accade l'opposto.
- **Cosa significa dereferenziare un puntatore?**
  Applicare l'operatore `*` per accedere al valore memorizzato nella locazione di memoria puntata dall'indirizzo contenuto nel puntatore.
- **Perché non si dereferenzia un puntatore a `void`?**
  Perché un `void *` non conosce il tipo del dato puntato, quindi il compilatore non sa quanti byte leggere né come interpretarli; occorre prima effettuare un cast a un puntatore tipizzato.
- **Cosa significa usare uno stack esplicito per la ricorsione?**
  Simulare manualmente nel codice (tramite una struttura dati stack) le chiamate e lo stato che normalmente sarebbero gestiti dallo stack di sistema.
- **Svantaggio della ricorsione rispetto all'iterazione?**
  Maggiore consumo di memoria (e rischio di *stack overflow*) e overhead di chiamata, poiché ogni invocazione crea un record di attivazione sullo stack.
- **Si possono contare gli elementi in una coda?**
  - *Nota (risposta mancante negli appunti originali):* Sì, estraendo gli elementi uno alla volta finché la coda è vuota (oppure mantenendo un campo contatore `size` aggiornato a ogni `enqueue`/`dequeue`).
  - **Come posso evitare però di eliminare la coda?**
    - *Nota (risposta mancante negli appunti originali):* Inserendo ogni elemento estratto in una **coda di appoggio** (per poi ripristinare la coda originale al termine del conteggio), oppure attraversando i nodi senza rimuoverli se si ha accesso alla struttura interna.

### Persona 12

- **Come avviene il confronto tra 2 stringhe?**
  Carattere per carattere (fino al terminatore `'\0'`) sia per verificare l'uguaglianza sia per stabilire l'ordine lessicografico.
  - **Che funzione si occupa del confronto?** `strcmp` (in `<string.h>`), che confronta i codici ASCII dei caratteri e restituisce `< 0`, `0` o `> 0`.
  - *Nota correttiva:* Negli appunti originali è scritto "le lettere minuscole < maiuscole", ma nella tabella ASCII è l'opposto: le **maiuscole precedono le minuscole** (`'A' = 65 < 'a' = 97`).
- **Ho 2 stringhe `a` e `b`, e voglio trovare tutti i caratteri in `a` presenti in `b` (le stringhe sono ordinate): come faccio?**
  - *Risposta negli appunti:* Ricerca di sottostringa con `strstr`.
  - *Nota correttiva:* `strstr` cerca una sottostringa *contigua*, non i singoli caratteri comuni. Essendo ordinate, si può cercare ogni carattere di `a` in `b` con ricerca binaria in $O(|a| \log |b|)$.
  - **Si può fare di meglio?**
    - *Nota:* Sì, con una scansione a **due indici** (*two pointers*, simile al *merge*) in tempo lineare $O(|a| + |b|)$ e spazio $O(1)$ (oppure marcando le presenze in una tabella ASCII di 256 posizioni in $O(|a| + |b|)$).
- **Passaggio di parametri da linea di comando?**
  `int main(int argc, char *argv[])`.
- **Che cos'è un'espressione in C?**
  Una combinazione sintatticamente valida di operandi (costanti, variabili, chiamate a funzione) e operatori che viene valutata per produrre un valore.
  - **Qual è l'espressione più semplice?** Una singola costante o variabile (es. `5`, `x`; negli appunti: `i++`).
- **Rappresentare valori vero e falso in C?**
  - *Nota (risposta mancante negli appunti originali):* In C `0` rappresenta falso e qualsiasi valore diverso da `0` (tipicamente `1`) rappresenta vero. Dallo standard C99 è disponibile anche `<stdbool.h>` con `bool`, `true` e `false`.
- **Che cos'è `NULL`?**
  Una costante/macro che rappresenta il puntatore nullo, ossia un puntatore che non punta ad alcuna locazione valida di memoria.
- **Come avviene la cancellazione dell'ultimo nodo in una lista doppiamente concatenata (`D_L`)?**
  - *Nota (risposta mancante negli appunti originali):* Avendo il puntatore `tail`, si salva `tmp = tail`, si aggiorna `tail = tail->prev`, si imposta `tail->next = NULL` (oppure `head = NULL` se era l'unico nodo) e si chiama `free(tmp)` in tempo $O(1)$.

### Persona 13

- **Allocazione dinamica?**
  Meccanismo che consente di richiedere memoria sull'heap a tempo di esecuzione quando non si conosce in anticipo la quantità esatta necessaria.
  - **Perché la facciamo?** Per dimensionare le strutture dati sulle esigenze reali del programma evitando sprechi o limiti fissi.
  - **Cosa non sappiamo?** La dimensione (numero di elementi/byte) necessaria a tempo di compilazione.
- **Come si scrive una `malloc`?**

  ```c
  int *p;
  p = (int *)malloc(sizeof(int));
  ```

  *(Verificare sempre che `p != NULL` prima di usarla e rilasciare con `free(p)`.)*
  - **Perché si fa un cast?** Per convertire il `void *` restituito da `malloc` nel tipo di puntatore desiderato (in C il cast è facoltativo, ma spesso usato per chiarezza).

### Persona 14

- **Differenza tra `malloc` e `calloc`?**
  `calloc(n, size)` alloca spazio per `n` elementi da `size` byte e inizializza tutti i byte a `0`; `malloc(bytes)` alloca semplicemente i byte richiesti senza inizializzarne il contenuto.
- **Se dichiaro un vettore staticamente, che succede se non inizializzo tutte le celle?**
  Se viene inizializzato parzialmente (es. `int a[5] = {1, 2};`) oppure è `static`/globale, le celle non specificate vengono poste automaticamente a `0`.
  - *Nota:* Se invece è un array locale automatico **completamente non inizializzato** (`int a[5];`), contiene valori indeterminati (*garbage*).
- **Modo comodo per inizializzare un vettore senza il ciclo `for`?**
  Usare la lista di inizializzazione: `int a[5] = {0};` (azzera tutto l'array) oppure `int a[5] = {1, 2, 3, 4, 5};`.
- **Aree di memoria dove vanno le variabili statiche e dinamiche?**
  - *Risposta negli appunti:* Stack e heap.
  - *Nota correttiva:* Le variabili **locali automatiche** vanno sullo **stack**, la memoria **dinamica** (`malloc`/`calloc`) sull'**heap**, mentre le variabili **globali e `static`** risiedono nel segmento **dati / BSS**.
- **Cosa ci finisce nello stack di sistema?**
  I record di attivazione delle chiamate a funzione (variabili locali del `main` e delle altre funzioni chiamate, parametri e indirizzi di ritorno).
- **Come viene gestita una chiamata a funzione?**
  A ogni chiamata viene creato un **record di attivazione** (*stack frame*) gestito secondo politica LIFO sullo stack di sistema.
  - **Come e dove riserva la memoria?** Sullo stack di sistema, allocando un nuovo frame al momento della chiamata e liberandolo al termine (`return`).
- **Come funziona il passaggio di parametri?**
  In C il passaggio è sempre **per valore**; per modificare una variabile del chiamante si passa (per valore) il suo indirizzo tramite puntatore, simulando il passaggio per riferimento.
- **La ricorsione ha comunque a che vedere con lo stack di attivazione, perché?**
  Perché ogni chiamata ricorsiva è una chiamata a funzione e crea un proprio record di attivazione distinto sullo stack.
- **Cosa succede quando una chiamata ricorsiva termina?**
  Il relativo record di attivazione viene rimosso dallo stack e la memoria locale deallocata, restituendo il controllo alla chiamata precedente.
- **Su cosa si basa il principio della ricorsione?**
  Sulla scomposizione del problema in sottoproblemi più piccoli dello stesso tipo fino al raggiungimento di un **caso base** risolvibile direttamente.
  - **Come funziona?** Le chiamate scendono verso il caso base accumulando frame sullo stack, poi risalgono combinando i risultati parziali.
- **Che cos'è la serie di Fibonacci?**
  Successione di interi i cui primi due elementi sono `1` e `1` e ciascun elemento successivo è la somma dei due precedenti.
  - **La sua funzione ricorsiva?**

    ```c
    long fibo(long n) {
        if (n <= 1)
            return 1;
        else
            return fibo(n - 1) + fibo(n - 2);
    }
    ```

  - **Quando si ferma la ricorsione?** Quando raggiunge il caso base (`n <= 1`).
  - **Complessità di Fibonacci?** $O(2^n)$.
    - **Perché?** Perché ogni chiamata non base genera due nuove chiamate ricorsive formando un albero binario di chiamate di altezza $\approx n$.

### Persona 15

- **Ricerca binaria: cos'è?**
  Algoritmo di ricerca *divide et impera* che dimezza a ogni passo lo spazio di ricerca confrontando il valore cercato con l'elemento mediano.
  - **Quando si usa?** Quando si cerca un elemento in un vettore già ordinato.
  - **Complessità?** $O(\log_2 n)$.
  - **È possibile implementarla in modo ricorsivo?** Sì.
    - **Complessità della versione ricorsiva?** Stessa complessità temporale $O(\log_2 n)$ della versione iterativa, perché a ogni chiamata il vettore viene dimezzato (ma occupa $O(\log_2 n)$ spazio sullo stack invece di $O(1)$).
- **Che cos'è una coda?**
  Una struttura dati astratta con politica **FIFO**.
  - **Costo eliminazione e inserimento?**
    - *Risposta negli appunti:* `log n`.
    - *Nota correttiva:* Inserimento (`enqueue`) ed eliminazione (`dequeue`) in una coda costano **$O(1)$** (sia su array circolare sia su lista con puntatori a testa e coda), **non** $O(\log n)$.

### Persona 16

- **Strutture dati ricorsive?**
  Liste collegate (e alberi).
- **Ordinamento per ordinare una lista?**
  Bubble Sort *(nota: per efficienza asintotica $O(n \log n)$ su liste si usa il Merge Sort)*.
- **È possibile implementare una lista con un array?**
  Sì (es. con dimensione massima fissa o indici), ma inserimenti e cancellazioni in mezzo diventano scomodi e costosi ($O(n)$ per gli spostamenti).
- **Cosa significa complessità $O(n)$?**
  Che il numero di passi cresce al più linearmente al crescere della dimensione $n$ dell'input.
- **Che cos'è O-grande?**
  La notazione asintotica che descrive un limite superiore alla crescita di una funzione (numero di operazioni) per $n \to \infty$, a meno di costanti moltiplicative.

### Persona 17

- **Counting Sort?**
  Algoritmo di ordinamento non basato su confronti con complessità $O(n + k)$.
  - **Svantaggio?** Necessita di array di supporto (non *in-place*), quindi pesa in memoria soprattutto se l'intervallo $k$ è grande.
- **Dichiarare un nuovo tipo in C?**
  Tramite `typedef`.
  - **Dove viene soprattutto utilizzato?** Nelle `struct` (e puntatori a `struct`) per evitare di ripetere ogni volta la parola chiave `struct`.
- **Passaggio di parametri?**
  In C avviene per valore; usando puntatori si può simulare il passaggio per riferimento.
- **Cosa succede quando passiamo un puntatore?**
  La funzione riceve l'indirizzo di memoria e, dereferenziandolo, può leggere o modificare direttamente la variabile originale del chiamante.
- **Parametri attuali e formali?**
  I **parametri formali** sono le variabili dichiarate tra parentesi nell'intestazione della funzione; i **parametri attuali** (o argomenti) sono i valori/espressioni passati tra parentesi nel punto di chiamata.
- **Cosa succede se passo un array alla funzione?**
  Si passa il puntatore al primo elemento dell'array (`&a[0]`).
  - **Se non voglio modificare il contenuto o il puntatore?**
    - *Nota (risposta mancante negli appunti originali):* Si usa `const` nella firma: `const int a[]` (o `const int *a`) impedisce di modificare gli elementi dell'array; `int * const a` impedisce di riassegnare il puntatore locale.

### Persona 18

- **Cos'è uno stack?**
  È una struttura dati astratta con modalità **LIFO**, immaginabile come una pila di libri.
- **Che cos'è una `union`?**
  Una struttura i cui membri condividono lo stesso spazio di memoria e possono essere utilizzati solo uno alla volta.
- **Cosa significa implementare una ricorsione con lo stack esplicito?**
  Simulare le chiamate ricorsive della funzione in modo iterativo gestendo esplicitamente una struttura dati stack nel codice.
- **Se ho una stringa di caratteri e voglio girarla al contrario, come faccio?**
  Si usano due indici: uno parte dall'inizio (`i = 0`) e avanza, l'altro parte dalla fine prima del terminatore (`j = strlen(s) - 1`) e arretra; finché `i < j` si scambiano `s[i]` e `s[j]`.

---

<!-- Template per futuri contributi:
## Appello <Mese Anno>

### Persona 1

- **Domanda?**
  Risposta.
-->
