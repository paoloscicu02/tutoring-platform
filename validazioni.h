#ifndef VALIDAZIONI_H
#define VALIDAZIONI_H

/**
 * @file validazioni.h
 * @brief Header delle funzioni di validazione.
 *
 * Questo file contiene le dichiarazioni delle funzioni che permettono di validare
 * stringhe come nomi, cognomi e materie insegnate, assicurando che rispettino
 * determinati vincoli di lunghezza e formato.
 */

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
int validazione_stringa_nome(char *stringa);

/**
 * @brief Valida la stringa della materia insegnata.
 *
 * Controlla che la stringa che rappresenta la materia non superi la lunghezza massima consentita.
 *
 * @param stringa La stringa da validare.
 * @return int 1 se valida, 0 altrimenti.
 */
int validazione_materia(char *stringa);

#endif // VALIDAZIONI_H
