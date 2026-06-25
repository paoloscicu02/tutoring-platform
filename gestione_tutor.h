#ifndef GESTIONE_TUTOR_H
#define GESTIONE_TUTOR_H

#include <stdio.h>
#include "strutture.h"

/**
 * @file gestione_tutor.h
 * @brief Header delle funzioni per la gestione dei tutor.
 *
 * Questo file contiene le dichiarazioni delle funzioni che permettono di gestire
 * i tutor, inclusa la registrazione, la modifica, l'eliminazione e la visualizzazione.
 */

/**
 * @brief Ricerca un tutor nel file dei tutor.
 *
 * Cerca un tutor all'interno del file, confrontando i dati del nome, cognome e materia.
 *
 * @param file_tutor Il file contenente i dati dei tutor.
 * @param nome Il nome del tutor da cercare.
 * @param cognome Il cognome del tutor da cercare.
 * @param materia La materia insegnata dal tutor.
 * @param tutor_trovato Puntatore alla struttura dove verranno memorizzati i dati del tutor trovato.
 * @return int 1 se il tutor è stato trovato, 0 altrimenti.
 */
int ricerca_tutor(FILE *file_tutor, const char *nome, const char *cognome,
		const char *materia, tutor_t *tutor_trovato);

/**
 * @brief Registra un nuovo tutor nel sistema.
 *
 * Permette di registrare un nuovo tutor nel sistema.
 *
 * @param file_tutor Il file contenente i dati dei tutor.
 */
void registrazione_tutor(FILE *file_tutor);

/**
 * @brief Modifica i dati di un tutor esistente.
 *
 * Permette di modificare i dati di un tutor esistente.
 *
 * @param file_tutor Il file contenente i dati dei tutor.
 */
void modifica_tutor(FILE *file_tutor);

/**
 * @brief Compatta il file dei tutor, rimuovendo i record cancellati.
 *
 * Rimuove i record contrassegnati come cancellati dal file dei tutor.
 *
 * @param nome_file_originale Il nome del file originale.
 * @param nome_file_temp Il nome del file temporaneo.
 */
void compatta_file_tutor(const char *nome_file_originale,
		const char *nome_file_temp);

/**
 * @brief Cancella un tutor dal file, impostando il flag di cancellazione.
 *
 * Contrassegna un tutor come cancellato nel file dei tutor.
 *
 * @param file_tutor_ptr Il puntatore al file dei tutor.
 */
void cancella_tutor(FILE **file_tutor_ptr);

/**
 * @brief Visualizza tutti i tutor nel file.
 *
 * Legge e visualizza tutti i tutor non cancellati dal file.
 *
 * @param file_tutor Il puntatore al file contenente i dati dei tutor.
 */
void visualizza_tutor(FILE *file_tutor);

#endif // GESTIONE_TUTOR_H
