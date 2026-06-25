/*
 * strutture.h
 *
 *  File che contiene le strutture dati ottimizzate per il padding.
 *  Created on: 14 settembre 2024
 */

#ifndef STRUTTURE_H_
#define STRUTTURE_H_

// Costanti globali
#define TRUE 1
#define FALSE 0
#define MAX_STRING_LENGTH 20	// Lunghezza massima per stringhe (nome, cognome, materia, ecc.)
#define ONLINE "online"
#define IN_PRESENZA "in presenza"

// Definizione delle modalità di insegnamento (online o in presenza)
typedef enum {
	MODALITA_ONLINE, MODALITA_IN_PRESENZA
} modalita_t;

// Struttura per rappresentare la data di una lezione
typedef struct {
	int giorno;	// 4 byte
	int mese;	// 4 byte
	int anno;	// 4 byte
} data_t;		// Dimensione totale: 12 byte

// Struttura per rappresentare l'orario di una lezione
typedef struct {
	int ore;	// 4 byte
	int minuti;	// 4 byte
} orario_t;		// Dimensione totale: 8 byte

// Struttura per rappresentare un tutor
typedef struct {
	int cancellato;	// 4 byte Flag per indicare se il tutor è stato cancellato (0: attivo, 1: cancellato)
	modalita_t modalita;				// 4 byte (int per enum)
	char nome[MAX_STRING_LENGTH];		// 20 byte (nome del tutor)
	char cognome[MAX_STRING_LENGTH];	// 20 byte (cognome del tutor)
	char materia[MAX_STRING_LENGTH];	// 20 byte (materia insegnata)
// Nessun padding necessario, dato che `modalita_t` è un `int` e precede le stringhe
} tutor_t;					// Dimensione totale: 68 byte (4 + 20 + 20 + 20 + 4)

// Struttura per rappresentare una lezione privata
typedef struct {
	int codice_lezione;				// 4 byte (codice della lezione, 3 cifre)
	int cancellato;						// 4 byte
	float prezzo;						// 4 byte (costo della lezione)
	int prenotata;						// 4 byte (flag per disponibilità)
	data_t data;						// 12 byte (data della lezione)
	orario_t orario;					// 8 byte (orario della lezione)
	tutor_t tutor;					// 68 byte (tutor associato alla lezione)
	char materia[MAX_STRING_LENGTH];	// 20 byte (materia della lezione)
// Nessun padding necessario, tutto allineato a multipli di 4 byte
} lezione_t;   // Dimensione totale: 124 byte (4 + 4 + 4 + 4 + 12 + 8 + 68 + 20)

#endif /* STRUTTURE_H_ */
