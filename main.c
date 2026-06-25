/**
 * @file main.c
 * @brief Programma principale per la piattaforma di lezioni private.
 *
 * Questo programma gestisce tutor e lezioni tramite file binari, permettendo
 * agli utenti di visualizzare un menu per eseguire operazioni relative ai tutor e alle lezioni.
 * I dati vengono gestiti attraverso due file binari: uno per i tutor e uno per le lezioni.
 *
 * @author Paolo Scicutella
 * @date 04/09/2024
 * @version 1.2
 */

#include <stdio.h>
#include <stdlib.h>
#include "visualizza_menu.h"  // Header del menu
#include "gestione_tutor.h"   // Header per gestione tutor
#include "gestione_lezioni.h" // Header per gestione lezioni

// Dichiarazione dei file binari
FILE *file_tutor;    // File per i tutor
FILE *file_lezioni;  // File per le lezioni

/**
 * @brief Funzione principale del programma.
 *
 * La funzione main gestisce l'apertura dei file binari contenenti i dati sui tutor e le lezioni.
 * Se i file non esistono, vengono creati automaticamente. Dopo l'apertura corretta dei file,
 * la funzione avvia il menu principale per la gestione dei tutor e delle lezioni. Al termine
 * del programma, i file vengono chiusi correttamente.
 *
 * @return int Restituisce 0 se l'esecuzione è andata a buon fine, 1 in caso di errore durante l'apertura o la creazione dei file.
 *
 * - Apre o crea i file binari "tutor.bin" e "lezioni.bin".
 * - Chiama la funzione visualizza_menu() per gestire il flusso delle operazioni.
 * - Chiude i file binari al termine del programma.
 *
 * @note La funzione utilizza la modalità di apertura "rb+" per tentare di aprire i file in lettura/scrittura.
 * Se il file non esiste, tenta di crearlo in modalità "wb+".
 */
int main() {
	setvbuf(stdout, NULL, _IONBF, 0);

	int errore = 0; // Variabile per gestire eventuali errori

	// Apertura dei file binari per lettura/scrittura
	file_tutor = fopen("tutor.bin", "rb+"); // Prova ad aprire il file binario per i tutor
	if (file_tutor == NULL) {
		// Se il file non esiste, crealo
		printf("File tutor.bin non trovato, creazione del file...\n");
		file_tutor = fopen("tutor.bin", "wb+");  // Crea il file se non esiste
		if (file_tutor == NULL) {
			printf("Errore: Impossibile creare il file tutor.bin.\n");
			errore = 1;  // Imposta errore
		}
	}

	file_lezioni = fopen("lezioni.bin", "rb+"); // Prova ad aprire il file binario per le lezioni
	if (file_lezioni == NULL) {
		// Se il file non esiste, crealo
		printf("File lezioni.bin non trovato, creazione del file...\n");
		file_lezioni = fopen("lezioni.bin", "wb+"); // Crea il file se non esiste
		if (file_lezioni == NULL) {
			printf("Errore: Impossibile creare il file lezioni.bin.\n");
			errore = 1;  // Imposta errore
		}
	}

	// Se non ci sono errori, prosegui con il menu
	if (errore == 0) {
		visualizza_menu(file_tutor, file_lezioni);
	}

	// Chiusura dei file alla fine del programma
	if (file_tutor != NULL) {
		fclose(file_tutor);
	}
	if (file_lezioni != NULL) {
		fclose(file_lezioni);
	}

	return errore;
}
