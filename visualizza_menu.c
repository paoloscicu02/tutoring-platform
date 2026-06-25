/**
 * @file visualizza_menu.c
 * @brief Implementazione del menu principale e gestione delle opzioni per tutor e studenti.
 *
 * Questo file contiene la logica di visualizzazione e gestione dei menu
 * principali per i tutor e gli studenti, utilizzando i dati presenti nei file binari.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "gestione_tutor.h"   // Header per la gestione dei tutor
#include "gestione_lezioni.h" // Header per la gestione delle lezioni
#include "strutture.h"        // Include delle strutture dati
#include "utils_input.h"

/**
 * @brief Gestisce il menu per i tutor
 *
 * Mostra il menu di gestione dei tutor, permettendo di visualizzare,
 * registrare, modificare e cancellare i profili dei tutor. Inoltre, gestisce
 * anche la visualizzazione e modifica delle lezioni.
 *
 * @param file_tutor Il file binario contenente i dati dei tutor
 * @param file_lezioni Il file binario contenente i dati delle lezioni
 */
void gestisci_menu_tutor(FILE *file_tutor, FILE *file_lezioni) {
	char scelta_tutor;
	do {
		printf("\n--- Menu Tutor ---\n");
		printf("\t\n--- Gestione Tutor ---\n"
				"\t\t[1] - Visualizza tutor registrati\n"
				"\t\t[2] - Registra nuovo tutor\n"
				"\t\t[3] - Modifica profilo tutor esistente\n"
				"\t\t[4] - Elimina profilo tutor esistente\n\n"
				"\t\n--- Gestione lezioni ---\n"
				"\t\t[5] - Visualizza tutte le lezioni (anche se prenotate)\n"
				"\t\t[6] - Inserisci una o più lezioni\n"
				"\t\t[7] - Modifica una lezione esistente\n"
				"\t\t[8] - Cancella una lezione esistente\n"
				"\t\t[9] - Indietro\n\n"
				"Fai la tua scelta: ");
		scelta_tutor = leggi_scelta();

		switch (scelta_tutor) {
		case '1':
			visualizza_tutor(file_tutor);
			break;
		case '2':
			registrazione_tutor(file_tutor);
			break;
		case '3':
			modifica_tutor(file_tutor);
			break;
		case '4':
			cancella_tutor(&file_tutor);
			break;
		case '5':
			visualizza_lezioni(file_lezioni, 0);
			break;
		case '6':
			inserisci_lezione(file_tutor, file_lezioni);
			break;
		case '7':
			modifica_lezione(file_lezioni);
			break;
		case '8':
			cancella_lezione(&file_lezioni);
			break;
		case '9':
			break;  // Torna al menu principale
		default:
			printf("<--- !! ERRORE: Scelta non valida. Riprovare !! --->\n");
			break;
		}
	} while (scelta_tutor != '9');
}

/**
 * @brief Gestisce il menu per gli studenti
 *
 * Permette agli studenti di visualizzare le lezioni disponibili, cercare
 * lezioni in base a determinati criteri e prenotare una lezione.
 *
 * @param file_lezioni Il file binario contenente i dati delle lezioni
 */
void gestisci_menu_studente(FILE *file_lezioni) {
	char scelta_studente;
	do {
		printf("\n--- Menu Studente ---\n");
		printf("\t[1] - Visualizza tutte le lezioni disponibili\n"
				"\t[2] - Ricerca lezioni disponibili\n"
				"\t[3] - Prenota una lezione\n"
				"\t[4] - Indietro\n\n"
				"Fai la tua scelta: ");
		scelta_studente = leggi_scelta();

		switch (scelta_studente) {
		case '1':
			visualizza_lezioni(file_lezioni, 1); // Visualizza lezioni non prenotate
			break;
		case '2':
			gestisci_ricerca_e_ordinamento(file_lezioni);
			break;
		case '3':
			prenota_lezione(file_lezioni);
			break;
		case '4':
			break;  // Torna al menu principale
		default:
			printf("<--- !! ERRORE: Scelta non valida. Riprovare !! --->\n");
			break;
		}
	} while (scelta_studente != '4');
}

/**
 * @brief Visualizza il menu principale della piattaforma
 *
 * Gestisce il menu principale della piattaforma, offrendo la possibilità
 * agli utenti di scegliere se agire come tutor o come studente, oppure
 * terminare il programma.
 *
 * @param file_tutor Il file binario contenente i dati dei tutor
 * @param file_lezioni Il file binario contenente i dati delle lezioni
 */
void visualizza_menu(FILE *file_tutor, FILE *file_lezioni) {
	char scelta;
	char logo[] =
	        "  _______    _             _               _____  _       _    __                     \n"
	        " |__   __|  | |           (_)             |  __ \\| |     | |  / _|                    \n"
	        "    | |_   _| |_ ___  _ __ _ _ __   __ _  | |__) | | __ _| |_| |_ ___  _ __ _ __ ___  \n"
	        "    | | | | | __/ _ \\| '__| | '_ \\ / _` | |  ___/| |/ _` | __|  _/ _ \\| '__| '_ ` _ \\ \n"
	        "    | | |_| | || (_) | |  | | | | | (_| | | |    | | (_| | |_| || (_) | |  | | | | | |\n"
	        "    |_|\\__,_|\\__\\___/|_|  |_|_| |_|\\__, | |_|    |_|\\__,_|\\__|_| \\___/|_|  |_| |_| |_|\n"
	        "                                    __/ |                                             \n"
	        "                                   |___/                                              \n";
	printf(
			"%s\n\nBenvenuto sulla nostra piattaforma di Lezioni Private!\nPer iniziare:\n",
			logo);

	do {
		printf("\n--- Menu Principale ---\n\n");
		printf("\t[1] - Sono un tutor\n"
				"\t[2] - Sono uno studente\n"
				"\t[3] - Terminare il programma\n\n"
				"Fai la tua scelta: ");
		scelta = leggi_scelta();

		switch (scelta) {
		case '1':
			gestisci_menu_tutor(file_tutor, file_lezioni);
			break;
		case '2':
			gestisci_menu_studente(file_lezioni);
			break;
		case '3':
			printf("Grazie per averci scelto. A presto!\n");
			pulisci_buffer_input();
			break;
		default:
			printf("<--- !! ERRORE: Scelta non valida. Riprovare !! --->\n");
			break;
		}
	} while (scelta != '3');
}
