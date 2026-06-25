/**
 * @file gestione_tutor.c
 * @brief Gestione dei tutor: registrazione, modifica ed eliminazione con controlli
 * @date 14 settembre 2024
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "strutture.h"
#include "utils_stringhe.h"
#include "validazioni.h"

// Costante per la lunghezza massima delle stringhe (nome, cognome, materia)
#define MAX_CARATTERI 20

/**
 * @brief Ricerca un tutor nel file dei tutor.
 *
 * Questa funzione cerca un tutor all'interno del file, confrontando i dati del nome,
 * cognome e materia. Se il tutor viene trovato, i suoi dati vengono memorizzati
 * nella struttura passata come argomento.
 *
 * @param file_tutor Il file contenente i dati dei tutor.
 * @param nome Il nome del tutor da cercare.
 * @param cognome Il cognome del tutor da cercare.
 * @param materia La materia insegnata dal tutor.
 * @param tutor_trovato Puntatore alla struttura dove verranno memorizzati i dati del tutor trovato.
 * @return int 1 se il tutor è stato trovato, 0 altrimenti.
 */
int ricerca_tutor(FILE *file_tutor, const char *nome, const char *cognome,
		const char *materia, tutor_t *tutor_trovato) {
	tutor_t tutor_esistente;
	int trovato = 0;  // Flag per indicare se il tutor è stato trovato
	char temp_nome[MAX_STRING_LENGTH], temp_cognome[MAX_STRING_LENGTH],
			temp_materia[MAX_STRING_LENGTH];

	// Pulizia del file (riposizioniamo il puntatore all'inizio del file)
	rewind(file_tutor);

	// Scansione del file per trovare il tutor
	while (!trovato && fread(&tutor_esistente, sizeof(tutor_t), 1, file_tutor)) {
		if (!tutor_esistente.cancellato) {
			// Normalizzazione e rimozione degli spazi dei campi del tutor esistente
			strcpy(temp_nome, tutor_esistente.nome);
			strcpy(temp_cognome, tutor_esistente.cognome);
			strcpy(temp_materia, tutor_esistente.materia);
			trim(temp_nome);
			trim(temp_cognome);
			trim(temp_materia);
			normalizza_nome(temp_nome);
			normalizza_nome(temp_cognome);
			normalizza_nome(temp_materia);

			// Confronto con i dati passati come argomento
			if (strcmp(temp_nome, nome) == 0
					&& strcmp(temp_cognome, cognome) == 0
					&& strcmp(temp_materia, materia) == 0) {
				// Se i dati corrispondono, aggiorniamo il puntatore a tutor_trovato
				*tutor_trovato = tutor_esistente;
				trovato = 1;
			}
		}
	}

	return trovato;  // Restituiamo 1 se il tutor è stato trovato, altrimenti 0
}

/**
 * @brief Registra un nuovo tutor nel sistema.
 *
 * Questa funzione permette di registrare un nuovo tutor nel sistema, effettuando
 * una serie di controlli sui dati inseriti, come la validazione di nome, cognome
 * e materia, e controllando che il tutor non sia già presente.
 *
 * @param file_tutor Il file contenente i dati dei tutor.
 */
void registrazione_tutor(FILE *file_tutor) {
	tutor_t nuovo_tutor;
	tutor_t tutor_trovato; // Variabile per contenere il tutor trovato, se esiste
	int valid = 1; // Variabile di controllo per determinare se la registrazione può continuare
	int duplicato; // Variabile per indicare se esiste un duplicato

	printf("\n--- Registrazione Nuovo Tutor ---\n");

	// Inserimento e validazione del nome
	do {
		printf("Inserisci il nome del tutor (può contenere spazi): ");
		fgets(nuovo_tutor.nome, MAX_CARATTERI, stdin);
		nuovo_tutor.nome[strcspn(nuovo_tutor.nome, "\n")] = '\0'; // Rimuove il carattere di newline (\n)
	} while (!validazione_stringa_nome(nuovo_tutor.nome));

	// Normalizza il nome
	normalizza_nome(nuovo_tutor.nome);

	// Inserimento e validazione del cognome
	do {
		printf("Inserisci il cognome del tutor (può contenere spazi): ");
		fgets(nuovo_tutor.cognome, MAX_CARATTERI, stdin);
		nuovo_tutor.cognome[strcspn(nuovo_tutor.cognome, "\n")] = '\0'; // Rimuove il carattere di newline (\n)
	} while (!validazione_stringa_nome(nuovo_tutor.cognome));

	// Normalizza il cognome
	normalizza_nome(nuovo_tutor.cognome);

	// Inserimento e validazione della materia
	do {
		printf("Inserisci la materia insegnata: ");
		fgets(nuovo_tutor.materia, MAX_CARATTERI, stdin);
		nuovo_tutor.materia[strcspn(nuovo_tutor.materia, "\n")] = '\0'; // Rimuove il carattere di newline (\n)
	} while (!validazione_materia(nuovo_tutor.materia));

	// Normalizza la materia
	normalizza_nome(nuovo_tutor.materia);

	// Controllo se il tutor è già presente utilizzando la funzione ricerca_tutor
	duplicato = ricerca_tutor(file_tutor, nuovo_tutor.nome, nuovo_tutor.cognome,
			nuovo_tutor.materia, &tutor_trovato);

	if (duplicato) {
		printf(
				"Errore: Il tutor con nome, cognome e materia specificati esiste già.\n");
		valid = 0; // Impostiamo la variabile di controllo a 0 per indicare che la registrazione non deve continuare
	}

	// Scelta della modalità di insegnamento, solo se valid è ancora 1
	if (valid == 1) {
		char scelta_modalita;
		do {
			printf("Modalità di insegnamento [O]nline o [P]resenza? ");
			scanf(" %c", &scelta_modalita);

			// Assegna la modalità scelta
			if (scelta_modalita == 'O' || scelta_modalita == 'o') {
				nuovo_tutor.modalita = MODALITA_ONLINE;
			} else if (scelta_modalita == 'P' || scelta_modalita == 'p') {
				nuovo_tutor.modalita = MODALITA_IN_PRESENZA;
			} else {
				printf(
						"Errore: Modalità di insegnamento non valida. Riprova.\n");
				scelta_modalita = '\0'; // Reset della scelta per continuare il ciclo
			}
		} while (scelta_modalita == '\0'); // Continua finché non viene scelta una modalità valida
	}

	// Se tutto è valido, procediamo con la scrittura del record nel file
	if (valid == 1) {
		// Flag di cancellazione impostato a 0 (attivo)
		nuovo_tutor.cancellato = 0;

		// Sposta il puntatore alla fine del file e scrive il nuovo tutor
		fseek(file_tutor, 0, SEEK_END);
		fwrite(&nuovo_tutor, sizeof(tutor_t), 1, file_tutor);

		// Forza la scrittura immediata su disco
		fflush(file_tutor);

		printf("Registrazione completata con successo!\n");
	}
}

/**
 * @brief Modifica i dati di un tutor esistente.
 *
 * Questa funzione permette di modificare i dati di un tutor esistente. L'utente può
 * inserire il nome, cognome e la materia del tutor da modificare, quindi procedere
 * con la modifica dei suoi dati.
 *
 * @param file_tutor Il file contenente i dati dei tutor.
 */
void modifica_tutor(FILE *file_tutor) {
	tutor_t tutor_esistente;
	tutor_t tutor_trovato;
	long offset;
	int trovato = 0;
	char nome[MAX_CARATTERI], cognome[MAX_CARATTERI], materia[MAX_CARATTERI];

	printf("\n--- Modifica Profilo Tutor Esistente ---\n");

	// Richiesta e normalizzazione dei dati inseriti dall'utente
	do {
		printf(
				"Inserisci il nome del tutor da modificare (può contenere spazi): ");
		fgets(nome, MAX_CARATTERI, stdin);
		nome[strcspn(nome, "\n")] = '\0';
		trim(nome);
		normalizza_nome(nome);
	} while (!validazione_stringa_nome(nome));

	do {
		printf(
				"Inserisci il cognome del tutor da modificare (può contenere spazi): ");
		fgets(cognome, MAX_CARATTERI, stdin);
		cognome[strcspn(cognome, "\n")] = '\0';
		trim(cognome);
		normalizza_nome(cognome);
	} while (!validazione_stringa_nome(cognome));

	do {
		printf("Inserisci la materia insegnata dal tutor da modificare: ");
		fgets(materia, MAX_CARATTERI, stdin);
		materia[strcspn(materia, "\n")] = '\0';
		trim(materia);
		normalizza_nome(materia);
	} while (!validazione_materia(materia));

	// Ricerca del tutor usando la funzione generica
	trovato = ricerca_tutor(file_tutor, nome, cognome, materia, &tutor_trovato);

	// Se il tutor viene trovato, proseguiamo con la modifica
	if (trovato) {
		// Calcola l'offset del record da modificare
		offset = ftell(file_tutor) - sizeof(tutor_t);

		// Esegui la modifica
		printf("Inserisci la nuova materia: ");
		fgets(tutor_trovato.materia, MAX_CARATTERI - 1, stdin);
		tutor_trovato.materia[strcspn(tutor_trovato.materia, "\n")] = '\0';
		trim(tutor_trovato.materia);
		normalizza_nome(tutor_trovato.materia);

		// Torna indietro e sovrascrivi il record modificato
		fseek(file_tutor, offset, SEEK_SET);
		fwrite(&tutor_trovato, sizeof(tutor_t), 1, file_tutor);

		fflush(file_tutor);

		printf("Modifica completata con successo!\n");
	} else {
		printf("Errore: Tutor non trovato.\n");
	}
}

/**
 * @brief Compatta il file dei tutor, rimuovendo i record cancellati.
 *
 * Questa funzione compie una "compattazione" del file dei tutor, eliminando i record
 * contrassegnati come cancellati, riscrivendo i record non cancellati in un file temporaneo
 * e sostituendo il file originale.
 *
 * @param nome_file_originale Il nome del file originale.
 * @param nome_file_temp Il nome del file temporaneo.
 */
void compatta_file_tutor(const char *nome_file_originale,
		const char *nome_file_temp) {
	int errore = 0; // Flag per indicare se si è verificato un errore
	FILE *file_originale = NULL;
	FILE *file_temp = NULL;

	// Tentativo di apertura dei file
	file_originale = fopen(nome_file_originale, "rb");
	if (file_originale == NULL) {
		perror("Errore nell'apertura del file originale");
		errore = 1;
	} else {
		file_temp = fopen(nome_file_temp, "wb");
		if (file_temp == NULL) {
			perror("Errore nella creazione del file temporaneo");
			errore = 1;
		} else {
			tutor_t tutor_esistente;

			// Copia dei record non cancellati
			while (errore == 0
					&& fread(&tutor_esistente, sizeof(tutor_t), 1,
							file_originale) == 1) {
				if (!tutor_esistente.cancellato) {
					if (fwrite(&tutor_esistente, sizeof(tutor_t), 1, file_temp)
							!= 1) {
						perror("Errore nella scrittura nel file temporaneo");
						errore = 1;
					}
				}
			}
		}
	}

	// Chiusura dei file se aperti
	if (file_originale != NULL)
		fclose(file_originale);
	if (file_temp != NULL)
		fclose(file_temp);

	// Se non ci sono stati errori, procediamo con la sostituzione del file
	if (errore == 0) {
		if (remove(nome_file_originale) != 0) {
			perror("Errore nella rimozione del file originale");
			errore = 1;
		} else if (rename(nome_file_temp, nome_file_originale) != 0) {
			perror("Errore nella rinomina del file temporaneo");
			errore = 1;
		} else {
			printf("Compattazione completata con successo.\n");
		}
	}

	if (errore != 0) {
		printf("Compattazione non riuscita a causa di un errore.\n");
	}
}

/**
 * @brief Cancella un tutor dal file, impostando il flag di cancellazione.
 *
 * Questa funzione contrassegna un tutor come cancellato impostando il suo flag
 * di cancellazione. Il record non viene eliminato fisicamente finché non viene
 * eseguita la compattazione del file.
 *
 * @param file_tutor_ptr Il puntatore al file dei tutor.
 */
void cancella_tutor(FILE **file_tutor_ptr) {
	tutor_t tutor_esistente;
	long offset;
	int trovato;
	char nome[MAX_CARATTERI], cognome[MAX_CARATTERI], materia[MAX_CARATTERI];
	// Copie temporanee per il confronto
	char temp_nome[MAX_CARATTERI], temp_cognome[MAX_CARATTERI],
			temp_materia[MAX_CARATTERI];
	char scelta[4]; // Per memorizzare la risposta dell'utente ("sì" o "no")
	int c;			//Variabile per la pulizia del buffer di input
	int errore = 0; // Flag per indicare se si è verificato un errore

	FILE *file_tutor = *file_tutor_ptr;

	printf("\n--- Cancella Profilo Tutor Esistente ---\n");

	do {
		trovato = 0;

		// Pulizia del buffer di input
		while ((c = getchar()) != '\n' && c != EOF)
			;

		// Richiesta e normalizzazione dei dati inseriti dall'utente
		do {
			printf(
					"Inserisci il nome del tutor da cancellare (può contenere spazi): ");
			fgets(nome, MAX_CARATTERI, stdin);
			nome[strcspn(nome, "\n")] = '\0';
			trim(nome);
			normalizza_nome(nome);
		} while (!validazione_stringa_nome(nome));

		do {
			printf(
					"Inserisci il cognome del tutor da cancellare (può contenere spazi): ");
			fgets(cognome, MAX_CARATTERI, stdin);
			cognome[strcspn(cognome, "\n")] = '\0';
			trim(cognome);
			normalizza_nome(cognome);
		} while (!validazione_stringa_nome(cognome));

		do {
			printf("Inserisci la materia insegnata dal tutor da cancellare: ");
			fgets(materia, MAX_CARATTERI, stdin);
			materia[strcspn(materia, "\n")] = '\0';
			trim(materia);
			normalizza_nome(materia);
		} while (!validazione_materia(materia));

		rewind(file_tutor);

		while (fread(&tutor_esistente, sizeof(tutor_t), 1, file_tutor) == 1
				&& trovato == 0 && errore == 0) {
			if (!tutor_esistente.cancellato) {
				// Creazione e normalizzazione delle copie temporanee
				strcpy(temp_nome, tutor_esistente.nome);
				strcpy(temp_cognome, tutor_esistente.cognome);
				strcpy(temp_materia, tutor_esistente.materia);
				trim(temp_nome);
				trim(temp_cognome);
				trim(temp_materia);
				normalizza_nome(temp_nome);
				normalizza_nome(temp_cognome);
				normalizza_nome(temp_materia);

				if (strcmp(temp_nome, nome) == 0
						&& strcmp(temp_cognome, cognome) == 0
						&& strcmp(temp_materia, materia) == 0) {

					// Calcola l'offset del record da cancellare
					offset = ftell(file_tutor) - sizeof(tutor_t);

					// Imposta il flag cancellato su 1
					tutor_esistente.cancellato = 1;

					// Torna indietro e sovrascrivi il record modificato
					if (fseek(file_tutor, offset, SEEK_SET) != 0) {
						perror("Errore in fseek");
						errore = 1;
					} else if (fwrite(&tutor_esistente, sizeof(tutor_t), 1,
							file_tutor) != 1) {
						perror("Errore in fwrite");
						errore = 1;
					} else {
						fflush(file_tutor);
						printf("Cancellazione completata con successo!\n");
						trovato = 1;
					}
				}
			}
		}

		if (trovato == 0 && errore == 0) {
			printf("Errore: Tutor non trovato.\n");
		}

		// Chiedi all'utente se vuole cancellare un altro tutor
		if (errore == 0) {
			do {
				printf("Vuoi cancellare un altro tutor? (sì/no): ");
				fgets(scelta, sizeof(scelta), stdin);
				scelta[strcspn(scelta, "\n")] = '\0';
				trim(scelta);
				stringa_to_lowercase(scelta);
			} while (strcmp(scelta, "sì") != 0 && strcmp(scelta, "si") != 0
					&& strcmp(scelta, "no") != 0);
		} else {
			// Se c'è stato un errore, usciamo dal ciclo
			strcpy(scelta, "no");
		}

	} while ((strcmp(scelta, "sì") == 0 || strcmp(scelta, "si") == 0)
			&& errore == 0);

	if (errore == 0) {
		// Dopo che l'utente ha finito di cancellare, compattiamo il file
		fclose(file_tutor);

		compatta_file_tutor("tutor.bin", "tutor_temp.bin");

		// Riapriamo il file in modalità aggiornamento
		file_tutor = fopen("tutor.bin", "rb+");
		if (file_tutor == NULL) {
			perror("Errore nella riapertura del file");
			errore = 1;
		} else {
			// Aggiorniamo il puntatore nel chiamante
			*file_tutor_ptr = file_tutor;
			printf("Le modifiche sono state rese effettive.\n");
		}
	}
}

/**
 * @brief Visualizza tutti i tutor nel file.
 *
 * Questa funzione legge tutti i record dei tutor non cancellati dal file e
 * visualizza le loro informazioni in una tabella.
 *
 * @param file_tutor Il puntatore al file contenente i dati dei tutor.
 */
void visualizza_tutor(FILE *file_tutor) {
	tutor_t tutor_esistente;

	// Torna all'inizio del file
	rewind(file_tutor);

	// Stampa dell'intestazione della tabella
	printf("%-20s | %-20s | %-15s | %-10s\n", "Nome", "Cognome", "Materia",
			"Modalità");
	printf("%-20s-+-%-20s-+-%-15s-+-%-10s\n", "--------------------",
			"--------------------", "---------------", "----------");

	// Ciclo per la lettura e visualizzazione dei tutor
	while (fread(&tutor_esistente, sizeof(tutor_t), 1, file_tutor)) {
		if (!tutor_esistente.cancellato) {
			// Determina la modalità (Online o Presenza)
			char *modalita =
					(tutor_esistente.modalita == MODALITA_ONLINE) ?
							"Online" : "Presenza";

			// Stampa i dettagli del tutor
			printf("%-20s | %-20s | %-15s | %-10s\n", tutor_esistente.nome,
					tutor_esistente.cognome, tutor_esistente.materia, modalita);
		}
	}
}

