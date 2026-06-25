# Tutoring Platform

Progetto didattico in **C** realizzato per l'esame di **Laboratorio di Programmazione II** (Corso di Laurea in Informatica, Università degli Studi di Bari) — Primo anno.

**Voto conseguito: 30/30 con lode**

## Traccia del progetto

Simulare, tramite un programma a riga di comando, una piattaforma per la prenotazione di lezioni private (sul modello di servizi come Superprof o Tutor.com). Il sistema deve gestire due categorie di utenti:

- **Tutor**, che possono registrarsi e pubblicare, modificare o cancellare le proprie lezioni (materia, prezzo, data, orario, modalità online/in presenza).
- **Studenti**, che possono cercare, ordinare e prenotare le lezioni disponibili.

I dati di tutor e lezioni sono persistiti su **file binari** (niente database esterni), con gestione delle cancellazioni "logiche" e successiva compattazione fisica dei file.

## Obiettivi didattici conseguiti

Il progetto è stato l'occasione per applicare in modo organico i concetti fondamentali del corso:

- **Gestione di file binari** in C (`fread`/`fwrite`, posizionamento con `fseek`), incluse strategie di cancellazione logica e compattazione per evitare la frammentazione dei record.
- **Progettazione di strutture dati** (`struct`, `enum`) con attenzione al layout in memoria e al padding, per un utilizzo efficiente dello spazio su disco.
- **Modularità del codice**: suddivisione del programma in moduli indipendenti (gestione tutor, gestione lezioni, validazioni, utility su stringhe e input), ciascuno con la propria interfaccia header (`.h`) e implementazione (`.c`).
- **Validazione robusta dell'input utente**: controllo di nomi, materie, date (compresi anni bisestili) e orari, con gestione degli errori comuni (duplicati, formati non validi, dati mancanti).
- **Algoritmi di ricerca e ordinamento** implementati da zero: ricerca per sottostringa case-insensitive (non solo matching esatto) e ordinamento delle lezioni per data o prezzo, crescente o decrescente.
- **Metodologia di progettazione e testing**: decomposizione funzionale e diagrammi di flusso prima dell'implementazione (Lucidchart), seguiti da un piano di test strutturato con casi positivi e negativi per ciascun requisito funzionale.
- **Documentazione tecnica del codice** generata con Doxygen.

## Struttura del repository

```
.
├── main.c                    # Punto di ingresso del programma
├── visualizza_menu.c/.h      # Menu principale e sotto-menu (tutor / studente)
├── gestione_tutor.c/.h       # CRUD e ricerca dei tutor su file binario
├── gestione_lezioni.c/.h     # CRUD, ricerca, ordinamento e prenotazione lezioni
├── validazioni.c/.h          # Validazione di nomi, materie e altri input
├── utils_input.c/.h          # Utility per la lettura sicura dell'input da console
├── utils_stringhe.c/.h       # Utility di manipolazione stringhe (trim, case, ecc.)
├── strutture.h               # Definizioni delle struct e enum condivise
├── tutor.bin / lezioni.bin   # File binari con un dataset di esempio precaricato
├── Doxyfile                  # Configurazione per la generazione della documentazione Doxygen
├── DOCUMENTAZIONE.md         # Documentazione completa: analisi, progettazione, piano di test
├── .project / .cproject      # File di configurazione del progetto Eclipse CDT
```

Per i dettagli su analisi dei requisiti, progettazione delle strutture dati e delle funzioni, e piano di test completo, vedere [DOCUMENTAZIONE.md](DOCUMENTAZIONE.md).

## Autore

Paolo Scicutella
