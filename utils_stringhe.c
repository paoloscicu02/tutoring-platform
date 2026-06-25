/**
 * @file utils_stringhe.c
 * @brief Implementazione delle funzioni per la manipolazione delle stringhe.
 *
 * Questo file contiene funzioni utili per la gestione delle stringhe, come
 * la conversione di una stringa in minuscolo, la rimozione di spazi e la
 * normalizzazione dei nomi.
 */

#include "utils_stringhe.h"
#include <ctype.h>
#include <string.h>

/**
 * @file utils_stringhe.c
 * @brief Implementazione delle funzioni per la manipolazione delle stringhe.
 *
 * Questo file contiene funzioni utili per la gestione delle stringhe, come
 * la conversione di una stringa in minuscolo, la rimozione di spazi e la
 * normalizzazione dei nomi.
 */

/**
 * @brief Converte una stringa in minuscolo.
 *
 * Questa funzione scorre ogni carattere della stringa e lo converte in
 * minuscolo usando la funzione `tolower` della libreria `<ctype.h>`.
 *
 * @param stringa La stringa da convertire.
 */
void stringa_to_lowercase(char *stringa) {
	for (int i = 0; stringa[i]; i++) {
		stringa[i] = tolower(stringa[i]);
	}
}

/**
 * @brief Rimuove gli spazi iniziali e finali da una stringa.
 *
 * Questa funzione rimuove gli spazi vuoti presenti all'inizio e alla fine
 * della stringa, spostando i caratteri a sinistra.
 *
 * @param str La stringa da modificare.
 */
void trim(char *str) {
	int index, i;

	// Rimuovi spazi iniziali
	index = 0;
	while (str[index] == ' ') {
		index++;
	}

	// Sposta tutti i caratteri verso sinistra
	i = 0;
	while (str[i + index]) {
		str[i] = str[i + index];
		i++;
	}
	str[i] = '\0';  // Termina la stringa

	// Rimuovi spazi finali
	i = 0;
	while (str[i] != '\0') {
		i++;
	}
	i--;
	while (i >= 0 && str[i] == ' ') {
		str[i] = '\0';
		i--;
	}
}

/**
 * @brief Normalizza una stringa, convertendo la prima lettera in maiuscolo e le restanti in minuscolo.
 *
 * Questa funzione normalizza un nome o una parola, assicurando che la prima
 * lettera sia maiuscola e tutte le altre siano minuscole.
 *
 * @param stringa La stringa da normalizzare.
 */
void normalizza_nome(char *stringa) {
	stringa[0] = toupper(stringa[0]);
	for (int i = 1; stringa[i]; i++) {
		stringa[i] = tolower(stringa[i]);
	}
}
