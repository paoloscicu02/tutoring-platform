#ifndef UTILS_STRINGHE_H
#define UTILS_STRINGHE_H

/**
 * @file utils_stringhe.h
 * @brief Header delle funzioni per la manipolazione delle stringhe.
 *
 * Questo file contiene le dichiarazioni delle funzioni per la gestione delle stringhe,
 * inclusa la conversione a minuscolo, la rimozione degli spazi e la normalizzazione
 * dei nomi.
 */

/**
 * @brief Converte una stringa in minuscolo.
 *
 * Questa funzione scorre ogni carattere della stringa e lo converte in
 * minuscolo usando la funzione `tolower` della libreria `<ctype.h>`.
 *
 * @param stringa La stringa da convertire.
 */
void stringa_to_lowercase(char *stringa);

/**
 * @brief Rimuove gli spazi iniziali e finali da una stringa.
 *
 * Questa funzione rimuove gli spazi vuoti presenti all'inizio e alla fine
 * della stringa, spostando i caratteri a sinistra.
 *
 * @param str La stringa da modificare.
 */
void trim(char *str);

/**
 * @brief Normalizza una stringa, convertendo la prima lettera in maiuscolo e le restanti in minuscolo.
 *
 * Questa funzione normalizza un nome o una parola, assicurando che la prima
 * lettera sia maiuscola e tutte le altre siano minuscole.
 *
 * @param stringa La stringa da normalizzare.
 */
void normalizza_nome(char *stringa);

#endif // UTILS_STRINGHE_H
