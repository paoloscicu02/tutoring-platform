#ifndef GESTIONE_LEZIONI_H
#define GESTIONE_LEZIONI_H

#include <stdio.h>
#include "strutture.h"

/**
 * @file gestione_lezioni.h
 * @brief Header per la gestione delle lezioni.
 *
 * Contiene tutte le dichiarazioni delle funzioni necessarie per inserire, modificare,
 * cancellare, visualizzare e prenotare lezioni, insieme alle funzionalità di ordinamento.
 */

/**
 * @brief Controlla la validità di una data fornita.
 * @param giorno Il giorno della data.
 * @param mese Il mese della data.
 * @param anno L'anno della data.
 * @return int Restituisce 1 se la data è valida, 0 altrimenti.
 */
int controlla_data(int giorno, int mese, int anno);

/**
 * @brief Controlla la validità di un orario fornito.
 * @param ore Le ore dell'orario (0-23).
 * @param minuti I minuti dell'orario (0-59).
 * @return int Restituisce 1 se l'orario è valido, 0 altrimenti.
 */
int controlla_orario(int ore, int minuti);

/**
 * @brief Estrae e valida una data dal formato stringa "gg/mm/aaaa".
 * @param input La stringa di input contenente la data.
 * @param giorno Puntatore a un intero dove memorizzare il giorno.
 * @param mese Puntatore a un intero dove memorizzare il mese.
 * @param anno Puntatore a un intero dove memorizzare l'anno.
 * @return int Restituisce 1 se la data è valida, 0 altrimenti.
 */
int estrai_data(const char *input, int *giorno, int *mese, int *anno);

/**
 * @brief Estrae e valida un orario dal formato stringa "hh:mm".
 * @param input La stringa di input contenente l'orario.
 * @param ore Puntatore a un intero dove memorizzare le ore.
 * @param minuti Puntatore a un intero dove memorizzare i minuti.
 * @return int Restituisce 1 se l'orario è valido, 0 altrimenti.
 */
int estrai_orario(const char *input, int *ore, int *minuti);

/**
 * @brief Genera un codice lezione incrementale.
 * @param file_lezioni Il file binario contenente le lezioni.
 * @return int Il codice univoco della nuova lezione.
 */
int genera_codice_lezione(FILE *file_lezioni);

/**
 * @brief Inserisce una nuova lezione nel file delle lezioni.
 * @param file_tutor Il file binario contenente i dati dei tutor.
 * @param file_lezioni Il file binario contenente i dati delle lezioni.
 */
void inserisci_lezione(FILE *file_tutor, FILE *file_lezioni);

/**
 * @brief Visualizza tutte le lezioni presenti nel file, con la possibilità di mostrare solo le non prenotate.
 * @param file_lezioni Il file binario contenente i dati delle lezioni.
 * @param solo_non_prenotate Se 1, visualizza solo le lezioni non prenotate.
 */
void visualizza_lezioni(FILE *file_lezioni, int solo_non_prenotate);

/**
 * @brief Ricerca una lezione nel file delle lezioni tramite codice.
 * @param file_lezioni Il file contenente le lezioni.
 * @param codice_lezione Il codice della lezione da cercare.
 * @param lezione_trovata Puntatore alla struttura dove memorizzare i dati della lezione trovata.
 * @return int 1 se la lezione è stata trovata, 0 altrimenti.
 */
int ricerca_lezione(FILE *file_lezioni, int codice_lezione,
		lezione_t *lezione_trovata);

/**
 * @brief Modifica i dettagli di una lezione esistente.
 * @param file_lezioni Il file binario contenente le lezioni.
 */
void modifica_lezione(FILE *file_lezioni);

/**
 * @brief Compatta il file delle lezioni, rimuovendo i record cancellati.
 * @param nome_file_originale Il nome del file originale.
 * @param nome_file_temp Il nome del file temporaneo per la compattazione.
 */
void compatta_file_lezioni(const char *nome_file_originale,
		const char *nome_file_temp);

/**
 * @brief Cancella una lezione dal file delle lezioni.
 * @param file_lezioni_ptr Il puntatore al file delle lezioni.
 */
void cancella_lezione(FILE **file_lezioni_ptr);

/**
 * @brief Prenota una lezione tramite il codice.
 * @param file_lezioni Il file binario contenente le lezioni.
 */
void prenota_lezione(FILE *file_lezioni);

/**
 * @brief Cerca lezioni per una data specifica.
 * @param file_lezioni Il file binario contenente le lezioni.
 * @param giorno Il giorno della data di ricerca.
 * @param mese Il mese della data di ricerca.
 * @param anno L'anno della data di ricerca.
 * @param risultati Puntatore all'array dove memorizzare i risultati della ricerca.
 * @param num_risultati Puntatore alla variabile che memorizzerà il numero di risultati trovati.
 */
void cerca_lezioni_per_data(FILE *file_lezioni, int giorno, int mese, int anno,
		lezione_t **risultati, int *num_risultati);

/**
 * @brief Cerca lezioni a partire da una data specifica.
 * @param file_lezioni Il file binario contenente le lezioni.
 * @param giorno Il giorno di inizio della ricerca.
 * @param mese Il mese di inizio della ricerca.
 * @param anno L'anno di inizio della ricerca.
 * @param risultati Puntatore all'array dove memorizzare i risultati della ricerca.
 * @param num_risultati Puntatore alla variabile che memorizzerà il numero di risultati trovati.
 */
void cerca_lezioni_da_data(FILE *file_lezioni, int giorno, int mese, int anno,
		lezione_t **risultati, int *num_risultati);

/**
 * @brief Ordina le lezioni in base alla data, in ordine crescente.
 * @param lezioni L'array delle lezioni da ordinare.
 * @param num_lezioni Il numero totale di lezioni nell'array.
 */
void ordina_lezioni_per_data(lezione_t *lezioni, int num_lezioni);

/**
 * @brief Ordina le lezioni in base al prezzo in ordine crescente.
 * @param lezioni L'array delle lezioni da ordinare.
 * @param num_lezioni Il numero totale di lezioni nell'array.
 */
void ordina_lezioni_per_prezzo_crescente(lezione_t *lezioni, int num_lezioni);

/**
 * @brief Ordina le lezioni in base al prezzo in ordine decrescente.
 * @param lezioni L'array delle lezioni da ordinare.
 * @param num_lezioni Il numero totale di lezioni nell'array.
 */
void ordina_lezioni_per_prezzo_decrescente(lezione_t *lezioni, int num_lezioni);

/**
 * @brief Gestisce la ricerca, l'ordinamento e la prenotazione delle lezioni.
 * @param file_lezioni Puntatore al file binario contenente le lezioni.
 */
void gestisci_ricerca_e_ordinamento(FILE *file_lezioni);

#endif // GESTIONE_LEZIONI_H
