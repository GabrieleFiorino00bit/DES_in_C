# DES in C

Implementazione didattica dell'algoritmo di cifratura a blocchi **DES (Data Encryption Standard)** scritta in C, con la modalità di concatenazione **CBC (Cipher Block Chaining)** per cifrare messaggi più lunghi di un blocco.

Il programma mostra a video **ogni passaggio intermedio** dell'algoritmo (conversione in bit, permutazioni, generazione delle sottochiavi, S-box, XOR, i 16 round), così da poter seguire il funzionamento del DES passo per passo.

I risultati sono **identici a quelli del DES standard**: sono stati confrontati con OpenSSL (`openssl enc -des-ecb` e `-des-cbc`) su decine di combinazioni casuali di messaggio, chiave e vettore di inizializzazione.

---

## Indice

1. [Contenuto](#contenuto)
2. [Compilazione](#compilazione)
3. [Prova rapida: il DES base](#prova-rapida-il-des-base)
4. [Cifrare e decifrare con la concatenazione (CBC)](#cifrare-e-decifrare-con-la-concatenazione-cbc)
5. [Che tipo di concatenazione è: il CBC](#che-tipo-di-concatenazione-è-il-cbc)
6. [Perché la concatenazione migliora la sicurezza](#perché-la-concatenazione-migliora-la-sicurezza)
7. [Cosa la concatenazione non risolve](#cosa-la-concatenazione-non-risolve)
8. [Come funziona il DES](#come-funziona-il-des)
9. [Regole per l'input](#regole-per-linput)
10. [Verifica con OpenSSL](#verifica-con-openssl)

---

## Contenuto

| File | Descrizione |
|---|---|
| `des_base.c` | DES su un singolo blocco di 64 bit (fino a 8 lettere) |
| `des_con_cbc.c` | DES con concatenazione CBC: cifra e decifra messaggi di qualsiasi lunghezza |
| `intero.txt` | File in cui viene salvato il testo cifrato e da cui viene letto in decifratura. Contiene già il testo cifrato dell'esempio CBC di questa guida |
| `Makefile` | Compila i due programmi con `make` |

## Compilazione

Servono Linux (o un sistema con un compilatore C) e `gcc`. Dalla cartella del progetto:

```bash
make
```

oppure, senza `make`:

```bash
gcc -std=gnu99 -w -o des_base    des_base.c
gcc -std=gnu99 -w -o des_con_cbc des_con_cbc.c
```

- `-std=gnu99` serve perché il codice usa uno stile C precedente allo standard C23, che dalla versione 15 è quello predefinito di GCC. Lo standard gnu99 è supportato da tutti i compilatori C, anche da quelli meno recenti.
- `-w` nasconde i warning, che non impediscono la compilazione.

I programmi vanno lanciati **dalla cartella del progetto**, perché leggono e scrivono il file `intero.txt` nella cartella corrente. Dopo ogni operazione tornano al menu: si può cifrare e decifrare più volte di seguito e si esce con `3`.

---

## Prova rapida: il DES base

`des_base` cifra **un solo blocco**: un messaggio da 1 a 8 lettere (64 bit) con una chiave di 8 lettere.

### 1. Cifrare

```bash
./des_base
```

Scegli `1`, poi inserisci il messaggio e la chiave:

```
	-Premere 1 per CIFRARE
	-Premere 2 per DECIFRARE
	-Premere 3 per USCIRE

		-1
-Inserire il messaggio da cifrare (da 1 a 8 lettere minuscole).
	-messaggio: ciaocomo

-Inserisci la chiave (8 lettere minuscole).
	-Chiave: segretox
```

Il programma mostra tutti i passaggi dell'algoritmo (permutazione iniziale, sottochiavi, i 16 round con le S-box, permutazione finale) e alla fine il risultato:

```
==================================================================
  TESTO CIFRATO (64 bit):

1100101110110100100000111100011000010000101011100010010110011100

  Salvato in intero.txt: per decifrarlo scegli 2 dal menu.
==================================================================
```

In esadecimale è `cbb483c610ae259c`, esattamente quello che produce OpenSSL con la stessa chiave.

### 2. Decifrare

Dal menu scegli `2` e inserisci la **stessa chiave**. Il programma legge il testo cifrato da `intero.txt` e lo decifra:

```
		-2
-Messaggio letto da file  1100101110110100100000111100011000010000101011100010010110011100

-Inserisci la chiave (8 lettere minuscole).
	-Chiave: segretox
...
==================================================================
  MESSAGGIO DECIFRATO: ciaocomo
==================================================================
```

La decifratura esegue gli stessi 16 round, ma con le sottochiavi in ordine inverso.

---

## Cifrare e decifrare con la concatenazione (CBC)

`des_con_cbc` cifra messaggi di **qualsiasi lunghezza**: li divide in blocchi da 8 lettere (64 bit) e li concatena con la modalità CBC. Oltre alla chiave serve un **vettore di inizializzazione (IV)** di 8 lettere.

### 1. Cifrare

```bash
./des_con_cbc
```

```
		-1
-Inserire il messaggio da cifrare.
-Immettere solo caratteri alfabetici minuscoli
	-messaggio: ciaocomestaioggi

-Inserisci la chiave (8 lettere minuscole).
	-Chiave: segretox

-Inserisci il vettore di inizializzazione (8 lettere minuscole).
	-vettore: vettorex
...
==================================================================
  TESTO CIFRATO (2 blocchi, 128 bit):

10111010001010011011010000111111110101111100100100100110111101000001101110001010001001000000000000010100111100000010100100011010

  Salvato in intero.txt: per decifrarlo scegli 2 dal menu.
==================================================================
```

Il messaggio di 16 lettere è diventato 2 blocchi. Durante la cifratura il programma mostra anche lo XOR di ogni blocco con l'IV o con il blocco cifrato precedente.

### 2. Decifrare

Dal menu scegli `2` e inserisci la **stessa chiave** e lo **stesso vettore**:

```
		-2
-Inserisci la chiave (8 lettere minuscole).
	-Chiave: segretox
...
-Inserisci il vettore di inizializzazione (8 lettere minuscole).
	-vettore: vettorex
...
==================================================================
  MESSAGGIO DECIFRATO: ciaocomestaioggi
==================================================================
```

Il file `intero.txt` del repository contiene già questo testo cifrato: puoi provare la decifratura subito dopo aver compilato.

Per decifrare un testo cifrato ricevuto da qualcun altro, scrivilo in `intero.txt`. Spazi e a capo vengono ignorati.

---

## Che tipo di concatenazione è: il CBC

Il DES da solo cifra **un blocco di 64 bit alla volta**. Per cifrare un messaggio più lungo serve una **modalità di funzionamento**, cioè una regola che dice come usare il cifrario su più blocchi.

Questo progetto usa il **CBC (Cipher Block Chaining, "concatenazione dei blocchi cifrati")**: prima di essere cifrato, ogni blocco di testo in chiaro viene messo in **XOR con il blocco cifrato precedente**. Il primo blocco, che non ha un precedente, viene messo in XOR con il **vettore di inizializzazione (IV)**.

### Cifratura

```
C₀ = IV
Cᵢ = DES_K( Pᵢ ⊕ Cᵢ₋₁ )
```

```
        P₁               P₂               P₃
        │                │                │
 IV ──▶ ⊕         ┌────▶ ⊕         ┌────▶ ⊕
        │         │      │         │      │
     ┌──▼──┐      │   ┌──▼──┐      │   ┌──▼──┐
     │ DES │      │   │ DES │      │   │ DES │
     └──┬──┘      │   └──┬──┘      │   └──┬──┘
        │         │      │         │      │
        ▼─────────┘      ▼─────────┘      ▼
        C₁               C₂               C₃
```

### Decifratura

```
Pᵢ = DES⁻¹_K( Cᵢ ) ⊕ Cᵢ₋₁
```

Ogni blocco cifrato viene decifrato con il DES e poi messo in XOR con il blocco cifrato precedente (o con l'IV per il primo blocco). In decifratura i blocchi si possono elaborare in parallelo, perché i Cᵢ sono già tutti noti. In cifratura invece si procede in sequenza, perché ogni blocco dipende dal precedente.

Nel codice tutto questo si vede nelle funzioni `Chiper_Block_Chaining_IV` (XOR del primo blocco con l'IV), `Chiper_Block_Chaining` (XOR con il blocco cifrato precedente) e nelle loro versioni per la decifratura.

---

## Perché la concatenazione migliora la sicurezza

### Il problema senza concatenazione (modalità ECB)

Il modo più semplice di cifrare un messaggio lungo è cifrare ogni blocco **da solo**, con la stessa chiave. È la modalità **ECB (Electronic Codebook)**. Il suo difetto è che **blocchi in chiaro uguali producono blocchi cifrati uguali**.

Esempio reale con i programmi del progetto: messaggio `ciaociaociaociao` (due blocchi identici, `ciaociao` + `ciaociao`), chiave `segretox`.

| Modalità | Blocco cifrato 1 | Blocco cifrato 2 |
|---|---|---|
| ECB (ogni blocco cifrato con `des_base`) | `26357a5381d4684c` | `26357a5381d4684c` ← **uguale!** |
| CBC con IV `vettorex` (`des_con_cbc`) | `22e9f4b472dedee8` | `4909de1bd403e5eb` |
| CBC con IV `altroivx` (`des_con_cbc`) | `374232692abcc177` | `f855f55caace24cb` |

Con l'ECB chi intercetta il messaggio **vede che i due blocchi sono uguali** senza conoscere la chiave. In un testo lungo questo rivela la struttura: parole ripetute, intestazioni, campi uguali. È il motivo per cui un'immagine cifrata in ECB lascia ancora riconoscere la figura originale.

### Cosa cambia con il CBC

1. **I blocchi uguali non si riconoscono più.** Ogni blocco cifrato dipende da tutto ciò che lo precede, quindi due blocchi in chiaro identici danno blocchi cifrati diversi.
2. **Lo stesso messaggio con IV diversi dà testi cifrati diversi.** Nella tabella, lo stesso messaggio con la stessa chiave dà risultati completamente diversi cambiando solo l'IV. Così chi osserva non capisce se lo stesso messaggio è stato inviato due volte.
3. **I blocchi non si possono riordinare o sostituire senza effetti.** Ogni blocco è legato al precedente: spostare, togliere o copiare blocchi da un altro messaggio rovina la decifratura.

### Come si propaga un errore

Nel CBC un errore nel testo cifrato ha effetti limitati e prevedibili. Esempio reale: nel testo cifrato dell'esempio (`ciaocomestaioggi`) viene invertito **un solo bit**, l'ultimo del primo blocco:

```
  MESSAGGIO DECIFRATO: ????????staioggh
```

- il **blocco 1** diventa completamente illeggibile, perché il DES mescola tutti i bit del blocco;
- nel **blocco 2** cambia **solo il bit corrispondente** (`staioggi` → `staioggh`), perché C₁ entra nel blocco 2 solo tramite lo XOR;
- i blocchi successivi non vengono toccati.

Quando il risultato non è testo valido, il programma avvisa che la chiave o il vettore potrebbero essere sbagliati.

---

## Cosa la concatenazione non risolve

Il CBC migliora molto rispetto all'ECB, ma non rende il sistema sicuro per un uso reale:

- **La chiave del DES è troppo corta.** Degli 8 caratteri della chiave (64 bit) il DES ne usa solo **56**: l'ultimo bit di ogni byte è un bit di parità e viene ignorato. Lo si vede anche nel programma: le chiavi `segretox` e `segretoy` (`x` e `y` differiscono solo nell'ultimo bit) producono lo **stesso** testo cifrato, `cbb483c610ae259c`. Con 2⁵⁶ chiavi possibili, una ricerca esaustiva è alla portata dell'hardware moderno: per questo il DES è stato sostituito dal 3DES e poi dall'**AES**.
- **L'IV deve essere casuale e imprevedibile.** Qui lo sceglie l'utente per scopo didattico. In un sistema reale va generato a caso per ogni messaggio e non va mai riutilizzato con la stessa chiave.
- **Il CBC non garantisce l'integrità.** Chi modifica il testo cifrato può cambiare il messaggio in modo controllato. Per esempio, decifrando con IV `vettorey` invece di `vettorex` si ottiene `ciaocomdstaioggi`: cambiare un bit dell'IV cambia esattamente lo stesso bit del primo blocco in chiaro (`e` → `d`). Nei sistemi reali si aggiunge un controllo di autenticità (MAC) o si usano modalità autenticate come AES-GCM.
- **Il riempimento è semplificato.** Se il messaggio non è un multiplo di 8 lettere, l'ultimo blocco viene completato con bit a 0. Gli standard usano schemi come PKCS#7.

---

## Come funziona il DES

1. **Input**: il messaggio viene convertito in bit (8 bit per carattere, codifica ASCII). La chiave viene convertita allo stesso modo.
2. **Permutazione iniziale (IP)** del blocco di 64 bit e divisione in metà sinistra e destra (32 + 32 bit).
3. **Generazione delle sottochiavi**: Permuted Choice 1 (64 → 56 bit, qui vengono scartati i bit di parità), divisione in due metà da 28 bit, shift circolari a sinistra di 1 o 2 posizioni a seconda del round, Permuted Choice 2 (56 → 48 bit).
4. **16 round di Feistel**: per ogni round
   - espansione/permutazione della metà destra (32 → 48 bit);
   - XOR con la sottochiave del round;
   - passaggio nelle **8 S-box** (48 → 32 bit), l'unica parte non lineare del DES;
   - permutazione P;
   - XOR con la metà sinistra e scambio delle due metà.
5. **Permutazione finale (IP⁻¹)**: il risultato sono i 64 bit di testo cifrato.
6. **Decifratura**: stesso procedimento con le sottochiavi in ordine inverso.

## Regole per l'input

- Messaggio: **solo lettere minuscole** `a-z`, senza spazi, cifre o simboli. Per `des_base` al massimo 8 lettere.
- Chiave e vettore IV: **esattamente 8** lettere minuscole.
- Se l'input non è valido, il programma lo segnala e chiede di inserirlo di nuovo.
- Il vettore IV viene chiesto solo se il messaggio supera le 8 lettere. Con un solo blocco non c'è niente da concatenare.

## Verifica con OpenSSL

I risultati si possono confrontare con OpenSSL (il testo cifrato è in esadecimale):

```bash
# DES base (un blocco)
printf ciaocomo | openssl enc -des-ecb -nopad \
  -K $(printf segretox | xxd -p) \
  -provider legacy -provider default | xxd -p
# cbb483c610ae259c

# DES con concatenazione CBC
printf ciaocomestaioggi | openssl enc -des-cbc -nopad \
  -K $(printf segretox | xxd -p) -iv $(printf vettorex | xxd -p) \
  -provider legacy -provider default | xxd -p
# ba29b43fd7c926f41b8a240014f0291a
```

## Nota

Progetto a scopo **didattico**: il DES è considerato insicuro da molti anni e non va usato per proteggere dati reali.

## Autore

Gabriele Fiorino, 2022
