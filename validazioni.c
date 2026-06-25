/**
 * @file validazioni.c
 * @brief Implementazione delle funzioni di validazione per stringhe.
 *
 * Questo file contiene funzioni utili per validare input stringhe come nomi,
 * cognomi e materie insegnate, assicurando che rispettino determinati vincoli.
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "validazioni.h"     // Header per le funzioni di validazione

#define MAX_CARATTERI 20

/**
 * @brief Verifica se una stringa contiene solo lettere e spazi.
 *
 * Questa funzione controlla che la stringa passata come parametro contenga
 * solo caratteri alfabetici o spazi. Inoltre, verifica che la lunghezza non
 * superi un valore massimo definito.
 *
 * @param stringa La stringa da validare.
 * @return int 1 se la stringa è valida, 0 altrimenti.
 */
int validazione_stringa_nome(char *stringa) {
	int len = strlen(stringa);
	int valid = 1;

	// Controllo sulla lunghezza massima
	if (len == 0 || len > MAX_CARATTERI) {
		printf(
				"Errore: Il nome/cognome non può essere vuoto e non può superare i %d caratteri.\n",
				MAX_CARATTERI);
		valid = 0;
	}

	// Controllo che la stringa contenga solo lettere o spazi
	for (int i = 0; i < len && valid == 1; i++) {
		if (!isalpha(stringa[i]) && stringa[i] != ' ') {
			printf(
					"Errore: Il nome/cognome deve contenere solo lettere e spazi.\n");
			valid = 0;
		}
	}

	return valid;
}

/**
 * @brief Valida la stringa della materia insegnata.
 *
 * Controlla che la stringa che rappresenta la materia non superi la lunghezza massima consentita.
 *
 * @param stringa La stringa da validare.
 * @return int 1 se valida, 0 altrimenti.
 */
int validazione_materia(char *stringa) {
	int len = strlen(stringa);
	int valid = 1;

	// Controllo sulla lunghezza massima
	if (len > MAX_CARATTERI) {
		printf("Errore: La materia non può superare i %d caratteri.\n",
		MAX_CARATTERI);
		valid = 0;
	}

	return valid;
}
