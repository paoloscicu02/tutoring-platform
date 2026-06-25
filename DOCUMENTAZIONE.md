# Tutoring Platform

**Autore:** Paolo Scicutella
**Versione documento:** 2.2 — 02/09/2024
**Linguaggio:** C
**Esame:** Laboratorio di Programmazione II — Voto: 30/30 con lode

## Indice

- [Analisi](#analisi)
  - [1.0 Descrizione del problema da risolvere](#10-descrizione-del-problema-da-risolvere)
  - [1.2 Requisiti Funzionali](#12-requisiti-funzionali)
- [2. Progettazione](#2-progettazione)
  - [2.1 Progettazione dei tipi di dato, delle strutture dati](#21-progettazione-dei-tipi-di-dato-delle-strutture-dati)
  - [2.2 Progettazione della soluzione prodotta](#22-progettazione-della-soluzione-prodotta)
  - [2.3 Progettazione delle librerie / funzioni](#23-progettazione-delle-librerie--funzioni)
- [4. Testing](#4-testing)
  - [4.1 Precaricamento dei Record](#41-precaricamento-dei-record)
  - [4.2 Definizione del Piano di Test](#42-definizione-del-piano-di-test)
  - [4.2 Esiti del Piano di Test ed eventuali commenti](#42-esiti-del-piano-di-test-ed-eventuali-commenti)

---

## Analisi

### 1.0 Descrizione del problema da risolvere

Il sistema si propone di simulare una parte delle funzionalità tipiche di una piattaforma per la prenotazione di lezioni private, ispirandosi a servizi come Superprof o Tutor.com. L'obiettivo è quello di creare un ambiente in cui i tutor possano pubblicare offerte di lezioni private, mentre gli studenti possano visualizzare, cercare e prenotare le lezioni disponibili.

#### Funzionalità principali del sistema

Il sistema si occupa della gestione dei dati di tutor e lezioni tramite file binari. Questi dati includono informazioni relative ai tutor, come nome, cognome, materia insegnata e modalità di insegnamento (online o in presenza). Per ogni lezione, vengono registrati dettagli come il prezzo, la data, l'orario e lo stato di prenotazione. I tutor possono inserire nuove lezioni e modificarle, mentre gli studenti possono cercare e prenotare lezioni.

In sintesi, le principali funzionalità del sistema comprendono:

- **Gestione dei tutor:** registrazione, modifica, cancellazione e visualizzazione di profili di tutor.
- **Gestione delle lezioni:** inserimento, modifica, cancellazione, visualizzazione e prenotazione di lezioni.
- **Ricerca e ordinamento:** possibilità di cercare le lezioni in base a criteri specifici (es. nome del tutor, materia, data) e di ordinarle per data o prezzo.
- **Prenotazione:** gli studenti possono prenotare una lezione tra quelle disponibili.

#### Utenti del sistema

Gli utenti principali del sistema sono suddivisi in due categorie:

- **Tutor:** sono i fornitori del servizio. Possono registrarsi e gestire le proprie lezioni, inserendo le informazioni su materia, modalità (online o in presenza) e dettagli relativi alla disponibilità delle lezioni. Possono anche modificare o cancellare le lezioni già pubblicate.
- **Studenti:** sono i fruitori del servizio. Possono cercare tra le lezioni pubblicate dai tutor, visualizzare le informazioni delle lezioni disponibili, ordinarle per prezzo o data e, infine, prenotare una lezione.

#### Estensioni e funzionalità aggiuntive implementate

Oltre alle funzionalità di base richieste dal sistema, sono state implementate alcune funzionalità aggiuntive per migliorare l'esperienza dell'utente e la gestione interna:

- **Compattazione dei file:** quando un tutor o una lezione viene cancellata, il sistema contrassegna il record come "cancellato" piuttosto che rimuoverlo fisicamente. Per ottimizzare lo spazio, è stata implementata una funzionalità di "compattazione" che rimuove definitivamente i record cancellati, mantenendo i file binari snelli ed efficienti.
- **Validazione avanzata:** il sistema include un insieme di funzioni per validare correttamente i dati inseriti dagli utenti, come il controllo della validità di nomi, cognomi, date (anche per anni bisestili) e orari, per evitare errori o dati inconsistenti.
- **Ricerca per sottostringhe**, non solo sul matching esatto.

In conclusione, il sistema si propone di gestire in modo efficace e intuitivo l'interazione tra tutor e studenti per la prenotazione di lezioni, fornendo strumenti di gestione sia per l'inserimento che per la ricerca e prenotazione delle lezioni. La modularità del codice, suddiviso in più file con funzioni specifiche, garantisce una manutenzione semplice e un eventuale sviluppo futuro.

### 1.2 Requisiti Funzionali

| Codice | Nome | Descrizione |
|---|---|---|
| R01 | Visualizzazione Menu | Il programma deve mostrare all'utente un menu iniziale con le opzioni disponibili per tutor e studenti. |
| R02 | Caricamento Dati da File | Il programma deve caricare i dati dei tutor e delle lezioni dai file binari all'avvio, permettendo di visualizzare e modificare i dati preesistenti. |
| R03 | Gestione Tutor | Il programma deve permettere la registrazione, modifica, visualizzazione e cancellazione di tutor, gestendo i dati come nome, cognome, materia e modalità. |
| R04 | Inserimento Lezioni | I tutor devono poter inserire nuove lezioni, specificando dettagli come la materia, il prezzo, la data, l'orario e la modalità (online o in presenza). |
| R05 | Modifica Lezioni | I tutor devono poter modificare i dettagli delle lezioni già inserite, inclusi data, orario e prezzo. |
| R06 | Cancellazione Lezioni | I tutor devono poter cancellare le lezioni inserite, rendendole non disponibili per gli studenti. |
| R07 | Visualizzazione Lezioni Disponibili | Il programma deve consentire agli studenti di visualizzare le lezioni disponibili (non prenotate) ordinate per data o prezzo. |
| R08 | Prenotazione Lezioni | Gli studenti devono poter prenotare una lezione non ancora prenotata, bloccandola per altri utenti. |
| R09 | Ricerca Lezioni | Gli studenti devono poter cercare lezioni in base a vari criteri, come il nome del tutor, la materia, o la data della lezione. La ricerca deve poter essere effettuata anche senza il matching esatto delle stringhe. |
| R10 | Ordinamento Lezioni | Il programma deve permettere agli studenti di ordinare le lezioni per data o prezzo, in ordine crescente o decrescente. |
| R11 | Compattazione File | Il sistema deve poter compattare i file binari rimuovendo i record cancellati per ottimizzare l'uso dello spazio su disco. |
| R12 | Validazione Dati | Il programma deve validare gli input inseriti dagli utenti, come nomi, date, orari, e materie, per garantire la correttezza dei dati gestiti. |

---

## 2. Progettazione

### 2.1 Progettazione dei tipi di dato, delle strutture dati

In fase di progettazione è stata adottata una struttura dati ottimizzata per la gestione di informazioni quali tutor, lezioni, date e orari, mantenendo il focus su efficienza e chiarezza. Ogni struttura è stata progettata per rispettare i requisiti funzionali del sistema. È stata data particolare attenzione al layout della memoria per evitare il padding non necessario e facilitare l'accesso alle informazioni.

#### Strutture dati utilizzate

| Nome | Tipologia | Descrizione | Tipi / Campi / Valori |
|---|---|---|---|
| `modalita_t` | enum | Tipo di dato per indicare la modalità di insegnamento di un tutor. | Valori: `MODALITA_ONLINE`, `MODALITA_IN_PRESENZA` |
| `data_t` | struct | Struttura per rappresentare la data di una lezione. | Campi: `giorno (int)`, `mese (int)`, `anno (int)` |
| `orario_t` | struct | Struttura per rappresentare l'orario di inizio di una lezione. | Campi: `ore (int)`, `minuti (int)` |
| `tutor_t` | struct | Struttura per rappresentare i tutor registrati nel sistema, con nome, cognome, materia e modalità di insegnamento. La struttura è stata progettata per un allineamento efficiente, con una dimensione totale di **68 byte**. | Campi: `cancellato (int)`, `modalita (enum modalita_t)`, `nome (char[MAX_STRING_LENGTH])`, `cognome (char[MAX_STRING_LENGTH])`, `materia (char[MAX_STRING_LENGTH])` |
| `lezione_t` | struct | Struttura per rappresentare una lezione privata, contenente dettagli come il prezzo, data, orario e tutor. La struttura è stata progettata per un allineamento efficiente, con una dimensione totale di **124 byte**. | Campi: `codice_lezione (int)`, `cancellato (int)`, `prezzo (float)`, `prenotata (int)`, `data (struct data_t)`, `orario (struct orario_t)`, `tutor (struct tutor_t)`, `materia (char[MAX_STRING_LENGTH])` |

#### File utilizzati

| Nome | Tipologia | Descrizione | Tipi / Campi / Valori |
|---|---|---|---|
| `tutor.bin` | File | File binario utilizzato per memorizzare le informazioni sui tutor registrati nel sistema. | Contiene record di tipo `tutor_t`. |
| `lezioni.bin` | File | File binario utilizzato per memorizzare le lezioni inserite dai tutor. | Contiene record di tipo `lezione_t`. |

### 2.2 Progettazione della soluzione prodotta

La progettazione della soluzione è stata articolata seguendo una struttura logica, a partire da una decomposizione funzionale dell'intero sistema, continuando con la scrittura dello pseudocodice delle principali funzionalità e concludendo con la creazione di diagrammi di flusso per le operazioni più importanti.

La piattaforma utilizzata per la realizzazione dei diagrammi è **Lucidchart**.

Diagrammi prodotti durante la progettazione:

- Diagramma di decomposizione Main
- Diagramma di decomposizione Menu
- Diagramma di decomposizione Gestione Tutor
- Diagramma di decomposizione Gestione Lezioni
- Flowchart Main
- Flowchart Menu
- Flowchart Gestione Tutor
- Flowchart Gestione Lezioni:
  - Flowchart Ricerca_Lezioni
  - Flowchart Inserisci_Lezioni
  - Flowchart Modifica_Lezioni
  - Flowchart Cancella_Lezioni

> I diagrammi originali (immagini) sono disponibili nel documento Word di partenza e nella cartella Google Drive condivisa indicata di seguito; non sono stati riportati in questo file Markdown.

Lo pseudocodice è stato inserito in un file in formato Markdown a parte.

Nel caso in cui ci fossero problemi con l'accesso al materiale, quest'ultimo è stato caricato anche nella cartella Google Drive condivisa:
https://drive.google.com/drive/folders/1cwU5u51ywI6_5v4A_O33GdEV6VJ_TMoq?usp=sharing

### 2.3 Progettazione delle librerie / funzioni

#### `visualizza_menu.h`

| Funzione | Scopo | Parametri di ingresso | Tipo di ritorno |
|---|---|---|---|
| `visualizza_menu` | Gestisce e visualizza il menu principale della piattaforma per tutor e studenti. | `FILE *file_tutor`: file binario dei tutor<br>`FILE *file_lezioni`: file binario delle lezioni | `void` |
| `gestisci_menu_tutor` | Gestisce e visualizza il menu dedicato ai tutor, consentendo la gestione di profili e lezioni. | `FILE *file_tutor`: file binario dei tutor<br>`FILE *file_lezioni`: file binario delle lezioni | `void` |
| `gestisci_menu_studente` | Gestisce e visualizza il menu dedicato agli studenti, consentendo la visualizzazione e prenotazione delle lezioni. | `FILE *file_lezioni`: file binario delle lezioni | `void` |

#### `utils_input.h`

| Funzione | Scopo | Parametri di ingresso | Tipo di ritorno |
|---|---|---|---|
| `pulisci_buffer_input` | Pulisce il buffer di input, eliminando i caratteri residui fino a trovare `'\n'` o EOF. | Nessuno | `void` |
| `leggi_scelta` | Legge un singolo carattere dall'input dell'utente e pulisce il buffer dopo la lettura. | Nessuno | `char` |
| `premi_un_tasto_per_continuare` | Mostra un messaggio e attende l'input dell'utente per continuare. | Nessuno | `void` |

#### `validazioni.h`

| Funzione | Scopo | Parametri di ingresso | Tipo di ritorno |
|---|---|---|---|
| `validazione_stringa_nome` | Verifica se una stringa contiene solo lettere e spazi, rispettando un vincolo di lunghezza massimo. | `char *stringa`: stringa da validare | `int` (1 se valida, 0 altrimenti) |
| `validazione_materia` | Controlla che la stringa della materia insegnata non superi la lunghezza massima consentita. | `char *stringa`: stringa da validare | `int` (1 se valida, 0 altrimenti) |

#### `utils_stringhe.h`

| Funzione | Scopo | Parametri di ingresso | Tipo di ritorno |
|---|---|---|---|
| `stringa_to_lowercase` | Converte ogni carattere di una stringa in minuscolo utilizzando la funzione `tolower`. | `char *stringa`: stringa da convertire | `void` |
| `trim` | Rimuove gli spazi iniziali e finali da una stringa, spostando i caratteri a sinistra. | `char *str`: stringa da modificare | `void` |
| `normalizza_nome` | Normalizza una stringa, convertendo la prima lettera in maiuscolo e le restanti in minuscolo. | `char *stringa`: stringa da normalizzare | `void` |

#### `gestione_tutor.h`

| Funzione | Scopo | Parametri di ingresso | Tipo di ritorno |
|---|---|---|---|
| `ricerca_tutor` | Cerca un tutor nel file, confrontando nome, cognome e materia, e memorizza i dati del tutor trovato. | `FILE *file_tutor`: file dei tutor<br>`const char *nome`: nome del tutor<br>`const char *cognome`: cognome del tutor<br>`const char *materia`: materia insegnata<br>`tutor_t *tutor_trovato`: puntatore alla struttura tutor | `int` (1 se trovato, 0 altrimenti) |
| `registrazione_tutor` | Registra un nuovo tutor nel file. | `FILE *file_tutor`: file contenente i dati dei tutor | `void` |
| `modifica_tutor` | Modifica i dati di un tutor esistente. | `FILE *file_tutor`: file contenente i dati dei tutor | `void` |
| `compatta_file_tutor` | Compatta il file dei tutor, rimuovendo i record cancellati. | `const char *nome_file_originale`: nome del file originale<br>`const char *nome_file_temp`: nome del file temporaneo | `void` |
| `cancella_tutor` | Contrassegna un tutor come cancellato nel file dei tutor. | `FILE **file_tutor_ptr`: puntatore al file dei tutor | `void` |
| `visualizza_tutor` | Visualizza tutti i tutor non cancellati dal file. | `FILE *file_tutor`: file contenente i dati dei tutor | `void` |

#### `gestione_lezioni.h`

| Funzione | Scopo | Parametri di ingresso | Tipo di ritorno |
|---|---|---|---|
| `controlla_data` | Controlla la validità di una data fornita (giorno, mese, anno). | `int giorno, int mese, int anno` | `int` (1 se valida, 0 altrimenti) |
| `controlla_orario` | Controlla la validità di un orario fornito (ore, minuti). | `int ore, int minuti` | `int` (1 se valido, 0 altrimenti) |
| `estrai_data` | Estrae e valida una data dal formato stringa `"gg/mm/aaaa"`. | `const char *input, int *giorno, int *mese, int *anno` | `int` (1 se valida, 0 altrimenti) |
| `estrai_orario` | Estrae e valida un orario dal formato stringa `"hh:mm"`. | `const char *input, int *ore, int *minuti` | `int` (1 se valido, 0 altrimenti) |
| `genera_codice_lezione` | Genera un codice lezione incrementale. | `FILE *file_lezioni` | `int` (codice univoco) |
| `inserisci_lezione` | Inserisce una nuova lezione nel file delle lezioni. | `FILE *file_tutor, FILE *file_lezioni` | `void` |
| `visualizza_lezioni` | Visualizza tutte le lezioni presenti nel file, con opzione per mostrare solo quelle non prenotate. | `FILE *file_lezioni, int solo_non_prenotate` | `void` |
| `ricerca_lezione` | Ricerca una lezione tramite codice e memorizza i dati della lezione trovata. | `FILE *file_lezioni, int codice_lezione, lezione_t *lezione_trovata` | `int` (1 se trovata, 0 altrimenti) |
| `modifica_lezione` | Modifica i dettagli di una lezione esistente. | `FILE *file_lezioni` | `void` |
| `compatta_file_lezioni` | Compatta il file delle lezioni, rimuovendo i record cancellati. | `const char *nome_file_originale, const char *nome_file_temp` | `void` |
| `cancella_lezione` | Cancella una lezione dal file delle lezioni. | `FILE **file_lezioni_ptr` | `void` |
| `prenota_lezione` | Prenota una lezione tramite il codice lezione. | `FILE *file_lezioni` | `void` |
| `cerca_lezioni_per_data` | Cerca lezioni per una data specifica (giorno, mese, anno). | `FILE *file_lezioni, int giorno, int mese, int anno, lezione_t **risultati, int *num_risultati` | `void` |
| `cerca_lezioni_da_data` | Cerca lezioni a partire da una data specifica. | `FILE *file_lezioni, int giorno, int mese, int anno, lezione_t **risultati, int *num_risultati` | `void` |
| `ordina_lezioni_per_data` | Ordina le lezioni per data in ordine crescente. | `lezione_t *lezioni, int num_lezioni` | `void` |
| `ordina_lezioni_per_prezzo_crescente` | Ordina le lezioni per prezzo in ordine crescente. | `lezione_t *lezioni, int num_lezioni` | `void` |
| `ordina_lezioni_per_prezzo_decrescente` | Ordina le lezioni per prezzo in ordine decrescente. | `lezione_t *lezioni, int num_lezioni` | `void` |
| `gestisci_ricerca_e_ordinamento` | Gestisce la ricerca, l'ordinamento e la prenotazione delle lezioni. | `FILE *file_lezioni` | `void` |

La progettazione delle librerie e delle funzioni in questa fase ha permesso di suddividere il sistema in moduli ben definiti e indipendenti, facilitando la manutenzione e l'espandibilità futura del progetto. Grazie alla modularità delle funzioni implementate, è possibile gestire facilmente le operazioni principali richieste dalla piattaforma, garantendo una separazione chiara tra le varie responsabilità funzionali.

---

## 4. Testing

### 4.1 Precaricamento dei Record

Per l'effettuazione della fase di testing sono stati caricati 25 record riguardanti i tutor e 25 riguardanti le lezioni. I record sono eterogenei e rappresentano scenari realistici.

<details>
<summary>Lezioni precaricate (clicca per espandere)</summary>

| Codice Lezione | Tutor | Materia | Prezzo (€) | Data | Orario | Prenotata |
|---|---|---|---|---|---|---|
| 1 | Mario Rossi | Matematica | 35.00 | 03/10/2024 | 14:00 | No |
| 2 | Lucia Bianchi | Fisica | 40.00 | 05/10/2024 | 09:00 | No |
| 3 | Marco Verdi | Chimica | 50.00 | 06/10/2024 | 16:30 | No |
| 4 | Elena Russo | Biologia | 45.00 | 07/10/2024 | 11:00 | No |
| 5 | Giovanni Ferrari | Inglese | 30.00 | 09/10/2024 | 17:00 | No |
| 6 | Anna Esposito | Storia | 25.00 | 10/10/2024 | 15:00 | No |
| 7 | Paolo Colombo | Geografia | 35.00 | 12/10/2024 | 10:30 | No |
| 8 | Sara Ricci | Italiano | 30.00 | 13/10/2024 | 12:00 | No |
| 9 | Davide Gallo | Informatica | 60.00 | 14/10/2024 | 14:00 | No |
| 10 | Laura Conti | Arte | 25.00 | 15/10/2024 | 11:30 | No |
| 11 | Francesco Fontana | Musica | 40.00 | 17/10/2024 | 09:00 | No |
| 12 | Giulia Mariani | Filosofia | 45.00 | 18/10/2024 | 15:30 | No |
| 13 | Matteo Leone | Economia | 55.00 | 20/10/2024 | 13:00 | No |
| 14 | Chiara Lombardi | Psicologia | 50.00 | 22/10/2024 | 11:00 | No |
| 15 | Alessandro Moretti | Sociologia | 40.00 | 24/10/2024 | 16:00 | No |
| 16 | Martina Barbieri | Letteratura | 35.00 | 25/10/2024 | 18:30 | No |
| 17 | Luca Rizzo | Educazione Fisica | 45.00 | 27/10/2024 | 08:00 | No |
| 18 | Federica Silvestri | Scienze | 50.00 | 29/10/2024 | 10:00 | No |
| 19 | Andrea Benedetti | Francese | 55.00 | 01/11/2024 | 17:30 | No |
| 20 | Valentina Farina | Spagnolo | 40.00 | 03/11/2024 | 15:00 | No |
| 21 | Simone Monti | Tedesco | 60.00 | 04/11/2024 | 09:30 | No |
| 22 | Roberta Pellegrini | Latino | 35.00 | 05/11/2024 | 12:30 | No |
| 23 | Stefano Bianco | Greco | 55.00 | 07/11/2024 | 14:00 | No |
| 24 | Francesca Marini | Informatica | 65.00 | 09/11/2024 | 11:00 | Sì |
| 25 | Pietro Costantini | Filosofia | 45.00 | 11/11/2024 | 16:30 | No |

</details>

<details>
<summary>Tutor precaricati (clicca per espandere)</summary>

| Nome | Cognome | Materia | Modalità |
|---|---|---|---|
| Mario | Rossi | Matematica | Online |
| Lucia | Bianchi | Fisica | In presenza |
| Marco | Verdi | Chimica | Online |
| Elena | Russo | Biologia | In presenza |
| Giovanni | Ferrari | Inglese | Online |
| Anna | Esposito | Storia | In presenza |
| Paolo | Colombo | Geografia | Online |
| Sara | Ricci | Italiano | In presenza |
| Davide | Gallo | Informatica | Online |
| Laura | Conti | Arte | In presenza |
| Francesco | Fontana | Musica | Online |
| Giulia | Mariani | Filosofia | In presenza |
| Matteo | Leone | Economia | Online |
| Chiara | Lombardi | Psicologia | In presenza |
| Alessandro | Moretti | Sociologia | Online |
| Martina | Barbieri | Letteratura | In presenza |
| Luca | Rizzo | Educazione Fisica | Online |
| Federica | Silvestri | Scienze | In presenza |
| Andrea | Benedetti | Francese | Online |
| Valentina | Farina | Spagnolo | In presenza |
| Simone | Monti | Tedesco | Online |
| Roberta | Pellegrini | Latino | In presenza |
| Stefano | Bianco | Greco | Online |
| Francesca | Marini | Informatica | In presenza |
| Pietro | Costantini | Filosofia | Online |

</details>

### 4.2 Definizione del Piano di Test

Ho definito i casi di test coprendo diverse funzionalità del sistema, come la gestione del menu, l'interazione con i file binari per tutor e lezioni, le operazioni CRUD (Create, Read, Update, Delete) sia sui tutor che sulle lezioni. I test includono validazioni sugli input dell'utente, la gestione di errori comuni (come duplicazioni, formati errati o dati mancanti), e le funzionalità di ricerca, ordinamento e compattazione.

| Cod. Requisito | Cod. Test | Nome | Descrizione Test | Eventuale Input | Risultato Atteso | Risultato Ottenuto |
|---|---|---|---|---|---|---|
| R01 | 1.1 | Visualizzazione Menu | Test per verificare la corretta visualizzazione del menu iniziale con tutte le opzioni disponibili | Nessun input | Il menu viene visualizzato correttamente con le opzioni: 1. Sono un tutor, 2. Sono uno studente, 3. Termina programma | Menu visualizzato correttamente |
| R01 | 1.2 | Scelta opzione non valida | Test per gestire una scelta non valida nel menu iniziale | Input: 100 | Viene visualizzato un messaggio di errore per input non valido e il menu viene ripresentato | Messaggio di errore visualizzato |
| R01 | 1.3 | Uscita dal programma | Test per verificare che l'opzione "3" chiuda correttamente il programma | Input: 3 | Il programma si chiude correttamente e non esegue altre operazioni | Il programma si chiude correttamente |
| R02 | 2.1 | Caricamento file non esistente | Test per verificare la gestione di file non esistenti all'avvio | Nessun file presente | Visualizzazione di un messaggio di errore per file non trovato e creazione di nuovi file binari vuoti (`tutor.bin`, `lezioni.bin`) | I file vengono creati con successo |
| R02 | 2.2 | Caricamento file esistente | Test per verificare il corretto caricamento dei file esistenti all'avvio | File `tutor.bin` e `lezioni.bin` esistenti | I file vengono caricati correttamente e il menu viene visualizzato senza errori | I file vengono caricati con successo |
| R03 | 3.1 | Registrazione Tutor valida | Test per registrare un tutor con dati validi | Nome: "Mario", Cognome: "Rossi", Materia: "Matematica", Modalità: "Presenza" | Il tutor viene registrato con successo e viene visualizzato un messaggio di conferma | Tutor registrato con successo |
| R03 | 3.2 | Registrazione Tutor duplicato | Test per tentare di registrare un tutor già esistente | Nome: "Mario", Cognome: "Rossi", Materia: "Matematica" | Viene visualizzato un messaggio di errore per tutor duplicato e la registrazione non viene completata | Viene visualizzato il messaggio: "Errore: Il tutor con nome, cognome e materia specificati esiste già." |
| R03 | 3.3 | Registrazione Tutor con nome non valido | Test per verificare l'inserimento di un nome non valido (es. numeri o caratteri speciali) | Nome: "Mario123" | Viene visualizzato un messaggio di errore per input non valido e il sistema richiede nuovamente l'inserimento del nome | Viene visualizzato il messaggio: "Errore: tutor non trovato." |
| R03 | 3.4 | Cancellazione Tutor | Test per cancellare un tutor esistente | Nome: "Mario", Cognome: "Rossi", Materia: "Matematica" | Il tutor viene contrassegnato come cancellato e non è più visibile nella lista dei tutor | Il tutor viene cancellato con successo |
| R03 | 3.5 | Cancellazione Tutor non esistente | Test per cancellare un tutor non presente | Nome: "Luigi", Cognome: "Verdi", Materia: "Fisica" | Viene visualizzato un messaggio di errore perché il tutor non è stato trovato | Viene visualizzato il messaggio: "Errore: tutor non trovato." |
| R03 | 3.6 | Modifica Tutor esistente | Test per modificare i dati di un tutor già registrato | Nome: "Mario", Cognome: "Rossi", Nuova materia: "Fisica" | Il tutor viene modificato con successo e i nuovi dati sono visibili nella lista | Il tutor viene modificato con successo |
| R03 | 3.7 | Modifica Tutor inesistente | Test per modificare un tutor non presente | Nome: "Luigi", Cognome: "Verdi" | Viene visualizzato un messaggio di errore perché il tutor non è stato trovato | Viene visualizzato il messaggio: "Errore: tutor non trovato." |
| R04 | 4.1 | Inserimento Lezione valida | Test per inserire una nuova lezione con dati validi | Materia: "Matematica", Prezzo: 20.5, Data: "10/10/2024", Orario: "15:00" | La lezione viene inserita con successo e viene assegnato un codice univoco alla lezione | Viene assegnato il codice univoco incrementale alla lezione |
| R04 | 4.2 | Inserimento Lezione con data non valida | Test per inserire una lezione con una data non valida | Data: "30/02/2024" (2024 è bisestile, il valore 29 sarebbe stato accettato) | Viene visualizzato un messaggio di errore per data non valida e il sistema richiede nuovamente l'inserimento della data | Viene visualizzato il messaggio: "Errore: Il giorno inserito non è valido per il mese 2." |
| R04 | 4.3 | Inserimento Lezione con prezzo negativo | Test per inserire una lezione con un prezzo negativo | Prezzo: -10.0 | Viene visualizzato un messaggio di errore per prezzo non valido e il sistema richiede nuovamente l'inserimento del prezzo | Viene visualizzato il messaggio: "Errore: Inserisci un numero valido maggiore di 0." |
| R05 | 5.1 | Modifica Lezione esistente | Test per modificare i dettagli di una lezione esistente | Codice lezione: 001, Nuova data: "15/10/2024", Nuovo prezzo: 25.0 | La lezione viene modificata correttamente e i nuovi dati sono visibili nella lista | La lezione viene modificata correttamente |
| R05 | 5.2 | Modifica Lezione inesistente | Test per modificare una lezione non presente | Codice lezione: 999 | Viene visualizzato un messaggio di errore perché la lezione non è stata trovata | Viene visualizzato il messaggio: "Errore: Lezione non trovata" |
| R06 | 6.1 | Cancellazione Lezione esistente | Test per cancellare una lezione esistente | Codice lezione: 001 | La lezione viene contrassegnata come cancellata e non è più disponibile per la prenotazione | La lezione viene contrassegnata come cancellata, dopodiché il file viene compattato eliminandola fisicamente dal file |
| R06 | 6.2 | Cancellazione Lezione inesistente | Test per cancellare una lezione non presente | Codice lezione: 999 | Viene visualizzato un messaggio di errore perché la lezione non è stata trovata | Viene visualizzato il messaggio: "Errore: Lezione non trovata" |
| R07 | 7.1 | Visualizzazione Lezioni non prenotate | Test per visualizzare solo le lezioni non prenotate | Nessun input | Viene visualizzata una lista di lezioni non prenotate, ordinate per ordine di inserimento e, conseguentemente, codice lezione | La visualizzazione è corretta |
| R08 | 8.1 | Prenotazione Lezione disponibile | Test per prenotare una lezione disponibile | Codice lezione: 024 | La lezione viene prenotata con successo e non è più disponibile per altri studenti | La visualizzazione è corretta |
| R08 | 8.2 | Prenotazione Lezione già prenotata | Test per prenotare una lezione già prenotata | Codice lezione: 024 | Viene visualizzato un messaggio di errore perché la lezione è già prenotata | Viene visualizzato il messaggio: "Errore: La lezione è già prenotata." |
| R09 | 9.1 | Ricerca Parziale Nome Tutor | Verifica che la ricerca restituisca tutti i tutor il cui nome contiene una parte della stringa ricercata | Input: Nome "Ma" (parziale) | Restituisce tutti i tutor con nomi come "Mario", "Matteo", "Marco", ecc. | Lezioni del tutor "Mario Rossi" trovate correttamente |
| R09 | 9.2 | Ricerca Parziale Cognome Tutor | Verifica che la ricerca restituisca tutti i tutor il cui cognome contiene una parte della stringa ricercata | Input: Cognome "Ros" (parziale) | Restituisce tutti i tutor con cognomi come "Rossi", "Rossetti", ecc. | Lezioni del tutor "Mario Rossi" trovate correttamente |
| R09 | 9.3 | Ricerca Parziale Materia | Verifica che la ricerca restituisca tutte le lezioni in cui la materia contiene una parte della stringa ricercata | Input: Materia "Mat" (parziale) | Restituisce tutte le lezioni di "Matematica" e "Informatica" | 3 lezioni aventi come materia "Matematica" e "Informatica" trovate correttamente |
| R09 | 9.4 | Ricerca Parziale Nome e Cognome Tutor | Verifica che la ricerca parziale funzioni sia sul nome che sul cognome del tutor | Input: Nome "Ma", Cognome "Ros" | Restituisce tutti i tutor il cui nome contiene "Ma" e cognome contiene "Ros" | Lezioni del tutor "Mario Rossi" trovate correttamente |
| R09 | 9.5 | Ricerca Parziale Nome con Case Mismatch | Verifica che la ricerca funzioni anche se ci sono differenze tra maiuscole e minuscole | Input: Nome "mario" (in minuscolo) | Restituisce tutti i tutor chiamati "Mario" indipendentemente dal case | Lezioni del tutor "Mario Rossi" trovate correttamente |
| R09 | 9.6 | Ricerca Parziale Materia con Case Mismatch | Verifica che la ricerca funzioni per la materia indipendentemente dal case delle lettere | Input: Materia "mat" (in minuscolo) | Restituisce tutte le lezioni di "Matematica" indipendentemente dal case | Lezioni del tutor "Mario Rossi" trovate correttamente |
| R10 | 10.1 | Ordinamento lezioni per data crescente | Test per ordinare le lezioni in base alla data in ordine crescente | Nessun input | Le lezioni sono ordinate correttamente dalla più vicina alla più lontana nel tempo | La ricerca e l'ordinamento si comportano correttamente |
| R10 | 10.2 | Ordinamento lezioni per prezzo crescente | Test per ordinare le lezioni in base al prezzo in ordine crescente | Nessun input | Le lezioni sono ordinate correttamente dal prezzo più basso al più alto | La ricerca e l'ordinamento si comportano correttamente |
| R10 | 10.3 | Ordinamento lezioni per prezzo decrescente | Test per ordinare le lezioni in base al prezzo in ordine decrescente | Nessun input | Le lezioni sono ordinate correttamente dal prezzo più alto al più basso | La ricerca e l'ordinamento si comportano correttamente |
| R11 | 11.1 | Compattazione file tutor | Test per verificare la compattazione del file tutor rimuovendo i record cancellati | Nessun input | Il file tutor viene compattato e i record cancellati vengono rimossi correttamente | Il file tutor viene compattato e i record cancellati vengono rimossi correttamente |
| R11 | 11.2 | Compattazione file lezioni | Test per verificare la compattazione del file lezioni rimuovendo i record cancellati | Nessun input | Il file lezioni viene compattato e i record cancellati vengono rimossi correttamente | Il file tutor viene compattato e i record cancellati vengono rimossi correttamente |

### 4.2 Esiti del Piano di Test ed eventuali commenti

Dai risultati ottenuti traspare:

- **Corretta validazione degli Input:** il sistema gestisce correttamente sia gli input validi che quelli errati.
- **Corretta Gestione dei File:** la creazione e il caricamento dei file binari funzionano come previsto, garantendo che il sistema possa partire da uno stato pulito in caso di errore di apertura.
- **Corretta Gestione dei Tutor:** le operazioni di creazione, modifica e cancellazione dei tutor sono state eseguite correttamente, con messaggi di errore precisi in caso di tutor duplicati o non trovati.
- **Corretta Gestione delle Lezioni:** la validazione per data, prezzo, e orario ha funzionato correttamente, prevenendo l'inserimento di valori non validi. Le modifiche e le cancellazioni delle lezioni sono state applicate correttamente, con la funzionalità di compattazione che rimuove i record cancellati.
- **Ricerca e Ordinamento funzionanti:** la funzionalità di ricerca è robusta, riuscendo a gestire ricerche parziali e ignorando le differenze di case. Gli ordinamenti sono stati eseguiti correttamente sia per data che per prezzo.
