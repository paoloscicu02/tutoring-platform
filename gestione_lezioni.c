/**
 * @file gestione_lezioni.c
 * @brief Funzioni per la gestione delle lezioni: inserimento, modifica, ricerca e prenotazione.
 *
 * Questo file contiene tutte le funzioni necessarie per gestire le lezioni, inclusa la validazione
 * delle date e degli orari, la gestione dei tutor, e le operazioni sulle lezioni come inserimento,
 * modifica, cancellazione e prenotazione.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "gestione_tutor.h"
#include "strutture.h"
#include "utils_stringhe.h"
#include "validazioni.h"
#include "utils_input.h"

/**
 * @brief Controlla la validità di una data fornita.
 *
 * @param giorno Il giorno della data.
 * @param mese Il mese della data.
 * @param anno L'anno della data.
 * @return int Restituisce 1 se la data è valida, 0 altrimenti.
 */int controlla_data(int giorno, int mese, int anno) {
	int giorni_in_mese[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
	int isValid = 1;  // Assume che la data sia valida

	// Verifica che il mese sia corretto
	if (mese < 1 || mese > 12) {
		printf("Errore: Il mese deve essere compreso tra 1 e 12.\n");
		isValid = 0;
	}

	// Controlla l'anno (non può essere inferiore al 2024)
	if (isValid && anno < 2024) {
		printf("Errore: L'anno non può essere inferiore al 2024.\n");
		isValid = 0;
	}

	// Controlla se è un anno bisestile
	if (isValid && ((anno % 4 == 0 && anno % 100 != 0) || (anno % 400 == 0))) {
		giorni_in_mese[2] = 29;  // Febbraio ha 29 giorni negli anni bisestili
	}

	// Verifica che il giorno sia valido per il mese
	if (isValid && (giorno < 1 || giorno > giorni_in_mese[mese])) {
		printf("Errore: Il giorno inserito non è valido per il mese %d.\n",
				mese);
		isValid = 0;
	}

	return isValid;  // Restituisce 1 se la data è valida, altrimenti 0
}

/**
 * @brief Controlla la validità di un orario fornito.
 *
 * Verifica che le ore e i minuti siano validi.
 *
 * @param ore Le ore dell'orario (0-23).
 * @param minuti I minuti dell'orario (0-59).
 * @return int Restituisce 1 se l'orario è valido, 0 altrimenti.
 */int controlla_orario(int ore, int minuti) {
	int isValid = 1;  // Assume che l'orario sia valido

	if (ore < 0 || ore > 23) {
		printf("Errore: Le ore devono essere comprese tra 0 e 23.\n");
		isValid = 0;
	}

	if (minuti < 0 || minuti > 59) {
		printf("Errore: I minuti devono essere compresi tra 0 e 59.\n");
		isValid = 0;
	}

	return isValid;  // Restituisce 1 se l'orario è valido, altrimenti 0
}

/**
 * @brief Estrae e valida una data dal formato stringa "gg/mm/aaaa".
 *
 * Converte una stringa di input nel formato "gg/mm/aaaa" in giorno, mese e anno,
 * verificando la validità della data.
 *
 * @param input La stringa di input contenente la data.
 * @param giorno Puntatore a un intero dove memorizzare il giorno.
 * @param mese Puntatore a un intero dove memorizzare il mese.
 * @param anno Puntatore a un intero dove memorizzare l'anno.
 * @return int Restituisce 1 se la data è valida, 0 altrimenti.
 */int estrai_data(const char *input, int *giorno, int *mese, int *anno) {
	int isValid = 0;  // Assume che la data sia invalida di default

	// Controlliamo se il formato è corretto (due cifre per giorno, mese e quattro per anno)
	if (sscanf(input, "%d/%d/%d", giorno, mese, anno) == 3) {
		isValid = controlla_data(*giorno, *mese, *anno);
	} else {
		printf("Errore: La data deve essere nel formato gg/mm/aaaa.\n");
		isValid = 0;
	}

	return isValid;  // Restituisce 1 se la data è valida, altrimenti 0
}

/**
 * @brief Estrae e valida un orario dal formato stringa "hh:mm".
 *
 * Converte una stringa di input nel formato "hh:mm" in ore e minuti, verificando la validità dell'orario.
 *
 * @param input La stringa di input contenente l'orario.
 * @param ore Puntatore a un intero dove memorizzare le ore.
 * @param minuti Puntatore a un intero dove memorizzare i minuti.
 * @return int Restituisce 1 se l'orario è valido, 0 altrimenti.
 */
int estrai_orario(const char *input, int *ore, int *minuti) {
	int isValid = 0;  // Assume che l'orario sia invalido di default

	// Controlliamo se il formato è corretto (due cifre per ore e minuti)
	if (sscanf(input, "%d:%d", ore, minuti) == 2) {
		isValid = controlla_orario(*ore, *minuti);
	} else {
		printf("Errore: L'orario deve essere nel formato hh:mm.\n");
		isValid = 0;
	}

	return isValid;  // Restituisce 1 se l'orario è valido, altrimenti 0
}

/**
 * @brief Genera un codice lezione incrementale.
 *
 * Scansiona il file delle lezioni per trovare l'ultimo codice lezione e ne genera uno nuovo incrementale.
 *
 * @param file_lezioni Il file binario contenente le lezioni.
 * @return int Il codice univoco della nuova lezione.
 */
int genera_codice_lezione(FILE *file_lezioni) {
	lezione_t lezione_corrente;
	int max_codice = 0;

	rewind(file_lezioni); // Torna all'inizio del file

	// Cerca l'ultimo codice lezione nel file
	while (fread(&lezione_corrente, sizeof(lezione_t), 1, file_lezioni)) {
		if (!lezione_corrente.cancellato
				&& lezione_corrente.codice_lezione > max_codice) {
			max_codice = lezione_corrente.codice_lezione;
		}
	}

	// Incrementa il codice lezione
	return max_codice + 1;
}

/**
 * @brief Inserisce una nuova lezione nel file delle lezioni.
 *
 * Permette a un tutor di loggarsi e inserire una nuova lezione con dettagli come prezzo, data, orario, ecc.
 *
 * @param file_tutor Il file binario contenente i dati dei tutor.
 * @param file_lezioni Il file binario contenente i dati delle lezioni.
 */
void inserisci_lezione(FILE *file_tutor, FILE *file_lezioni) {
	tutor_t tutor_loggato;  // La struttura per memorizzare il tutor trovato
	lezione_t nuova_lezione;
	int tutor_trovato = 0; // Variabile per verificare se il tutor è stato trovato
	char nome[MAX_STRING_LENGTH], cognome[MAX_STRING_LENGTH],
			materia[MAX_STRING_LENGTH];
	char risposta[4];  // Buffer per la risposta "sì" o "no"
	char input_data[11], input_orario[6]; // Buffer per l'input della data e dell'orario
	int giorno, mese, anno, ore, minuti;
	int tutor_esiste = 1; // Variabile di controllo per continuare l'inserimento delle lezioni
    float prezzo;  // Variabile per il prezzo


	// "Login" del tutor tramite nome, cognome e materia
	printf("--- Login come Tutor ---\n");
	do {
		printf("Inserisci il tuo nome: ");
		fgets(nome, MAX_STRING_LENGTH, stdin);
		nome[strcspn(nome, "\n")] = '\0';
		trim(nome);
		normalizza_nome(nome);
	} while (!validazione_stringa_nome(nome));

	do {
		printf("Inserisci il tuo cognome: ");
		fgets(cognome, MAX_STRING_LENGTH, stdin);
		cognome[strcspn(cognome, "\n")] = '\0';
		trim(cognome);
		normalizza_nome(cognome);
	} while (!validazione_stringa_nome(cognome));

	do {
		printf("Inserisci la tua materia: ");
		fgets(materia, MAX_STRING_LENGTH, stdin);
		materia[strcspn(materia, "\n")] = '\0';
		trim(materia);
		normalizza_nome(materia);
	} while (!validazione_materia(materia));

	// Cerchiamo se il tutor esiste (passiamo tutor_loggato tramite puntatore)
	tutor_trovato = ricerca_tutor(file_tutor, nome, cognome, materia,
			&tutor_loggato);

	if (!tutor_trovato) {
		printf(
				"Errore: Tutor non trovato. Verifica nome, cognome e materia.\n");
		tutor_esiste = 0;  // Non procediamo con l'inserimento delle lezioni
	}

	// Inserimento delle lezioni solo se il tutor è stato trovato
	if (tutor_esiste) {
		do {
			printf("\n--- Inserimento Nuova Lezione ---\n");

			// Inizializza la nuova lezione con i dati del tutor loggato
			nuova_lezione.tutor = tutor_loggato;
			strcpy(nuova_lezione.materia, tutor_loggato.materia); // Assegniamo la materia del tutor alla lezione
			nuova_lezione.prenotata = 0;  // La lezione è disponibile all'inizio
			nuova_lezione.cancellato = 0; // La lezione non è cancellata

			// Assegna il codice lezione incrementale
			nuova_lezione.codice_lezione = genera_codice_lezione(file_lezioni);

	           // Validazione del prezzo come numero decimale positivo
	            do {
	                printf("Inserisci il prezzo della lezione: ");
	                if (scanf("%f", &prezzo) != 1 || prezzo <= 0) {
	                    printf("Errore: Inserisci un numero valido maggiore di 0.\n");
	                    pulisci_buffer_input(); // Pulisce il buffer in caso di errore
	                } else {
	                    nuova_lezione.prezzo = prezzo;
	                }
	            } while (prezzo <= 0);

			pulisci_buffer_input();

			// Inserimento della data nel formato gg/mm/aaaa
			do {
				printf("Inserisci la data (gg/mm/aaaa): ");
				fgets(input_data, sizeof(input_data), stdin);
				input_data[strcspn(input_data, "\n")] = '\0';
			} while (!estrai_data(input_data, &giorno, &mese, &anno));

			nuova_lezione.data.giorno = giorno;
			nuova_lezione.data.mese = mese;
			nuova_lezione.data.anno = anno;

			pulisci_buffer_input();

			// Inserimento dell'orario nel formato hh:mm
			do {
				printf("Inserisci l'orario (hh:mm): ");
				fgets(input_orario, sizeof(input_orario), stdin);
				input_orario[strcspn(input_orario, "\n")] = '\0';
			} while (!estrai_orario(input_orario, &ore, &minuti));

			nuova_lezione.orario.ore = ore;
			nuova_lezione.orario.minuti = minuti;

			// Scriviamo la nuova lezione nel file binario
			fseek(file_lezioni, 0, SEEK_END);
			fwrite(&nuova_lezione, sizeof(lezione_t), 1, file_lezioni);
			fflush(file_lezioni);  // Forziamo la scrittura su disco
			printf("Lezione inserita con successo! Codice lezione: %03d\n",
					nuova_lezione.codice_lezione);

			// Chiediamo se si vuole inserire un'altra lezione
			do {
				printf("Vuoi inserire un'altra lezione come %s %s? (sì/no): ",
						tutor_loggato.nome, tutor_loggato.cognome);
				fgets(risposta, sizeof(risposta), stdin);
				risposta[strcspn(risposta, "\n")] = '\0';
				trim(risposta);
				stringa_to_lowercase(risposta);
			} while (strcmp(risposta, "sì") != 0 && strcmp(risposta, "si") != 0
					&& strcmp(risposta, "no") != 0);

		} while (strcmp(risposta, "sì") == 0 || strcmp(risposta, "si") == 0);
	}
}

/**
 * @brief Visualizza tutte le lezioni presenti nel file, con la possibilità di mostrare solo le non prenotate.
 *
 * @param file_lezioni Il file binario contenente i dati delle lezioni.
 * @param solo_non_prenotate Se 1, visualizza solo le lezioni non prenotate.
 */
void visualizza_lezioni(FILE *file_lezioni, int solo_non_prenotate) {
	lezione_t lezione_corrente;
	int visualizza;  // Flag per decidere se visualizzare la lezione o meno

	// Torna all'inizio del file
	rewind(file_lezioni);

	// Stampa dell'intestazione della tabella
	printf("%-15s | %-21s | %-17s | %-15s | %-10s | %-10s | %-9s\n",
			"Codice Lezione", "Tutor", "Materia", "Data", "Orario", "Prezzo",
			"Prenotata");

	// Stampa di una linea orizzontale sotto l'intestazione
	printf(
			"----------------+-----------------------+-------------------+-----------------+------------+------------+-----------\n");

	// Ciclo per la lettura e visualizzazione delle lezioni
	while (fread(&lezione_corrente, sizeof(lezione_t), 1, file_lezioni)) {
		visualizza = 1; // Di default, impostiamo il flag di visualizzazione a 1

		// Se l'argomento passato è 1, visualizza solo le lezioni non prenotate
		if (solo_non_prenotate == 1 && lezione_corrente.prenotata) {
			visualizza = 0; // Non visualizzare se è prenotata e l'argomento è 1
		}

		// Mostra solo se il flag visualizza è impostato a 1 e la lezione non è cancellata
		if (visualizza && !lezione_corrente.cancellato) {
			// Composizione della stringa per tutor (nome + cognome)
			char tutor[40];
			snprintf(tutor, sizeof(tutor), "%s %s", lezione_corrente.tutor.nome,
					lezione_corrente.tutor.cognome);

			// Stampa dei dettagli della lezione
			printf(
					"%-15d | %-21s | %-17s | %02d/%02d/%d      | %02d:%02d      | %-10.2f | %-9s\n",
					lezione_corrente.codice_lezione, tutor,
					lezione_corrente.materia, lezione_corrente.data.giorno,
					lezione_corrente.data.mese, lezione_corrente.data.anno,
					lezione_corrente.orario.ore, lezione_corrente.orario.minuti,
					lezione_corrente.prezzo,
					lezione_corrente.prenotata ? "Sì" : "No");
		}
	}
}

/**
 * @brief Ricerca una lezione nel file delle lezioni tramite codice.
 * @param file_lezioni Il file contenente le lezioni.
 * @param codice_lezione Il codice della lezione da cercare.
 * @param lezione_trovata Puntatore alla struttura dove memorizzare i dati della lezione trovata.
 * @return int 1 se la lezione è stata trovata, 0 altrimenti.
 */
int ricerca_lezione(FILE *file_lezioni, int codice_lezione,
		lezione_t *lezione_trovata) {
	lezione_t lezione_corrente;
	int trovato = 0;  // Flag per indicare se la lezione è stata trovata

	rewind(file_lezioni);  // Torna all'inizio del file

	// Scansione del file per trovare la lezione tramite il codice
	while (!trovato
			&& fread(&lezione_corrente, sizeof(lezione_t), 1, file_lezioni)) {
		if (lezione_corrente.codice_lezione == codice_lezione
				&& !lezione_corrente.cancellato) {
			// Se la lezione è stata trovata, copiamo i dati nella struttura puntata da lezione_trovata
			*lezione_trovata = lezione_corrente;
			trovato = 1;  // Segna che la lezione è stata trovata
		}
	}

	return trovato; // Restituisce 1 se la lezione è stata trovata, altrimenti 0
}

/**
 * @brief Modifica i dettagli di una lezione esistente.
 *
 * Permette di modificare la data, l'orario e il prezzo di una lezione esistente tramite il codice lezione.
 *
 * @param file_lezioni Il file binario contenente le lezioni.
 */
void modifica_lezione(FILE *file_lezioni) {
	lezione_t lezione_trovata;
	long offset;
	int codice_lezione;
	char input_data[11], input_orario[6];
	int giorno, mese, anno, ore, minuti;

	// Richiesta del codice della lezione da modificare
	printf("Inserisci il codice della lezione da modificare: ");
	scanf("%d", &codice_lezione);

	pulisci_buffer_input();

	// Ricerca della lezione tramite codice
	if (ricerca_lezione(file_lezioni, codice_lezione, &lezione_trovata)) {
		// Calcola l'offset del record da modificare
		offset = ftell(file_lezioni) - sizeof(lezione_t);

		// Modifica i dettagli della lezione
		printf("Modifica la data (gg/mm/aaaa): ");
		do {
			fgets(input_data, sizeof(input_data), stdin);
			input_data[strcspn(input_data, "\n")] = '\0';
		} while (!estrai_data(input_data, &giorno, &mese, &anno));
		lezione_trovata.data.giorno = giorno;
		lezione_trovata.data.mese = mese;
		lezione_trovata.data.anno = anno;

		printf("Modifica l'orario (hh:mm): ");
		do {
			fgets(input_orario, sizeof(input_orario), stdin);
			input_orario[strcspn(input_orario, "\n")] = '\0';
		} while (!estrai_orario(input_orario, &ore, &minuti));
		lezione_trovata.orario.ore = ore;
		lezione_trovata.orario.minuti = minuti;

		printf("Modifica il prezzo: ");
		scanf("%f", &lezione_trovata.prezzo);

		// Pulizia del buffer
		pulisci_buffer_input();

		// Sovrascrivi il record modificato
		fseek(file_lezioni, offset, SEEK_SET);
		fwrite(&lezione_trovata, sizeof(lezione_t), 1, file_lezioni);
		fflush(file_lezioni);

		printf("Modifica completata con successo!\n");
	} else {
		printf("Errore: Lezione non trovata.\n");
	}
}

/**
 * @brief Compatta il file delle lezioni, rimuovendo i record cancellati.
 *
 * Crea un nuovo file temporaneo senza i record cancellati e sostituisce il file originale.
 *
 * @param nome_file_originale Il nome del file originale.
 * @param nome_file_temp Il nome del file temporaneo per la compattazione.
 */
void compatta_file_lezioni(const char *nome_file_originale,
		const char *nome_file_temp) {
	FILE *file_originale = fopen(nome_file_originale, "rb");
	FILE *file_temp = fopen(nome_file_temp, "wb");

	if (!file_originale || !file_temp) {
		perror("Errore nell'apertura dei file per la compattazione");
		return;
	}

	lezione_t lezione_corrente;

	// Copia solo le lezioni non cancellate nel file temporaneo
	while (fread(&lezione_corrente, sizeof(lezione_t), 1, file_originale)) {
		if (!lezione_corrente.cancellato) {
			fwrite(&lezione_corrente, sizeof(lezione_t), 1, file_temp);
		}
	}

	// Chiude i file
	fclose(file_originale);
	fclose(file_temp);

	// Rimpiazza il file originale con il file compatto
	remove(nome_file_originale);
	rename(nome_file_temp, nome_file_originale);

	printf("Compattazione completata con successo.\n");
}

/**
 * @brief Cancella una lezione dal file delle lezioni.
 *
 * Imposta il flag di cancellazione di una lezione su 1 e compatta il file successivamente.
 *
 * @param file_lezioni_ptr Il puntatore al file delle lezioni.
 */
void cancella_lezione(FILE **file_lezioni_ptr) {
	lezione_t lezione_trovata;
	long offset;
	int codice_lezione;
	char scelta[4];  // Buffer per la risposta "sì" o "no"

	FILE *file_lezioni = *file_lezioni_ptr;

	do {
		// Richiesta del codice della lezione da cancellare
		printf("Inserisci il codice della lezione da cancellare: ");
		scanf("%d", &codice_lezione);

		// Pulizia del buffer
		pulisci_buffer_input();

		// Ricerca della lezione tramite codice
		if (ricerca_lezione(file_lezioni, codice_lezione, &lezione_trovata)) {
			// Calcola l'offset del record da cancellare
			offset = ftell(file_lezioni) - sizeof(lezione_t);

			// Imposta il flag di cancellazione su 1
			lezione_trovata.cancellato = 1;

			// Torna indietro e sovrascrivi il record cancellato
			fseek(file_lezioni, offset, SEEK_SET);
			fwrite(&lezione_trovata, sizeof(lezione_t), 1, file_lezioni);
			fflush(file_lezioni);

			printf("Cancellazione completata con successo!\n");
		} else {
			printf("Errore: Lezione non trovata.\n");
		}

		// Chiedi all'utente se vuole cancellare un'altra lezione
		do {
			printf("Vuoi cancellare un'altra lezione? (sì/no): ");
			fgets(scelta, sizeof(scelta), stdin);
			scelta[strcspn(scelta, "\n")] = '\0'; // Rimuove il carattere di newline
			trim(scelta);  // Rimuove spazi all'inizio e alla fine
			stringa_to_lowercase(scelta);  // Converte la risposta in minuscolo
		} while (strcmp(scelta, "sì") != 0 && strcmp(scelta, "si") != 0
				&& strcmp(scelta, "no") != 0);

	} while (strcmp(scelta, "sì") == 0 || strcmp(scelta, "si") == 0);

	// Alla fine del loop, compattiamo il file per rimuovere i record cancellati
	fclose(file_lezioni);

	// Procediamo con la compattazione del file
	compatta_file_lezioni("lezioni.bin", "lezioni_temp.bin");

	// Riapriamo il file in modalità aggiornamento
	file_lezioni = fopen("lezioni.bin", "rb+");
	if (!file_lezioni) {
		perror("Errore nella riapertura del file");
	} else {
		// Aggiorniamo il puntatore nel chiamante
		*file_lezioni_ptr = file_lezioni;
		printf("Le modifiche sono state rese effettive.\n");
	}
}

/**
 * @brief Prenota una lezione tramite il codice.
 * @param file_lezioni_ptr Il puntatore al file delle lezioni.
 */
void prenota_lezione(FILE *file_lezioni) {
	lezione_t lezione_trovata;
	long offset;
	int codice_lezione;

	// Richiesta del codice della lezione da prenotare
	printf("Inserisci il codice della lezione da prenotare: ");
	scanf("%d", &codice_lezione);

	// Pulizia del buffer
	pulisci_buffer_input();

	// Ricerca della lezione tramite codice
	if (ricerca_lezione(file_lezioni, codice_lezione, &lezione_trovata)) {
		// Calcola l'offset del record da modificare
		offset = ftell(file_lezioni) - sizeof(lezione_t);

		// Verifica se la lezione è già prenotata
		if (lezione_trovata.prenotata) {
			printf("Errore: La lezione è già prenotata.\n");
		} else {
			// Imposta il flag di prenotazione su 1
			lezione_trovata.prenotata = 1;

			// Sovrascrivi il record modificato
			fseek(file_lezioni, offset, SEEK_SET);
			fwrite(&lezione_trovata, sizeof(lezione_t), 1, file_lezioni);
			fflush(file_lezioni);

			printf("Lezione prenotata con successo!\n");
		}
	} else {
		printf("Errore: Lezione non trovata.\n");
	}
}

/**
 * @brief Cerca lezioni in base al nome e cognome del tutor.
 *
 * Cerca lezioni che corrispondono (anche parzialmente) al nome e cognome del tutor specificati.
 *
 * @param file_lezioni Il file binario contenente le lezioni.
 * @param nome_cerca Il nome (o parte di esso) del tutor da cercare.
 * @param cognome_cerca Il cognome (o parte di esso) del tutor da cercare.
 * @param risultati Puntatore a un array dinamico dove verranno memorizzati i risultati.
 * @param num_risultati Il numero di lezioni trovate.
 */
void cerca_lezioni_per_tutor(FILE *file_lezioni, const char *nome_cerca,
		const char *cognome_cerca, lezione_t **risultati, int *num_risultati) {
	lezione_t lezione_corrente;
	int capacity = 10;
	int count = 0;
	char nome_tutor[MAX_STRING_LENGTH];
	char cognome_tutor[MAX_STRING_LENGTH];

	*risultati = malloc(capacity * sizeof(lezione_t));

	rewind(file_lezioni); // Torna all'inizio del file

	while (fread(&lezione_corrente, sizeof(lezione_t), 1, file_lezioni) == 1) {
		if (!lezione_corrente.cancellato) {
			strcpy(nome_tutor, lezione_corrente.tutor.nome);
			strcpy(cognome_tutor, lezione_corrente.tutor.cognome);
			stringa_to_lowercase(nome_tutor);
			stringa_to_lowercase(cognome_tutor);

			if (strstr(nome_tutor, nome_cerca) != NULL
					&& strstr(cognome_tutor, cognome_cerca) != NULL) {
				if (count >= capacity) {
					capacity *= 2;
					lezione_t *temp = realloc(*risultati,
							capacity * sizeof(lezione_t));
					if (temp != NULL) {
						*risultati = temp;
					} else {
						printf("Errore nella riallocazione della memoria.\n");
						return;
					}
				}
				(*risultati)[count] = lezione_corrente;
				count++;
			}
		}
	}
	*num_risultati = count;
}

/**
 * @brief Cerca lezioni in base alla materia specificata.
 *
 * Cerca nel file delle lezioni tutte quelle che contengono la stringa della materia specificata,
 * ignorando i record cancellati. I risultati vengono salvati dinamicamente in un array.
 *
 * @param file_lezioni Il file binario contenente le lezioni.
 * @param materia_cerca La materia da cercare (o una parte di essa).
 * @param risultati Puntatore all'array dove memorizzare i risultati della ricerca.
 * @param num_risultati Puntatore alla variabile che memorizzerà il numero di risultati trovati.
 */
void cerca_lezioni_per_materia(FILE *file_lezioni, const char *materia_cerca,
		lezione_t **risultati, int *num_risultati) {
	lezione_t lezione_corrente;
	int capacity = 10;
	int count = 0;
	char materia_lezione[MAX_STRING_LENGTH];

	*risultati = malloc(capacity * sizeof(lezione_t));

	rewind(file_lezioni);

	while (fread(&lezione_corrente, sizeof(lezione_t), 1, file_lezioni) == 1) {
		if (!lezione_corrente.cancellato) {
			strcpy(materia_lezione, lezione_corrente.materia);
			stringa_to_lowercase(materia_lezione);

			if (strstr(materia_lezione, materia_cerca) != NULL) {
				if (count >= capacity) {
					capacity *= 2;
					lezione_t *temp = realloc(*risultati,
							capacity * sizeof(lezione_t));
					if (temp != NULL) {
						*risultati = temp;
					} else {
						printf("Errore nella riallocazione della memoria.\n");
						return;
					}
				}
				(*risultati)[count] = lezione_corrente;
				count++;
			}
		}
	}
	*num_risultati = count;
}

/**
 * @brief Cerca lezioni per una data specifica.
 *
 * Cerca tutte le lezioni che si svolgono esattamente nella data specificata (giorno, mese, anno),
 * ignorando i record cancellati. I risultati vengono salvati in un array allocato dinamicamente.
 *
 * @param file_lezioni Il file binario contenente le lezioni.
 * @param giorno Il giorno della data di ricerca.
 * @param mese Il mese della data di ricerca.
 * @param anno L'anno della data di ricerca.
 * @param risultati Puntatore all'array dove memorizzare i risultati della ricerca.
 * @param num_risultati Puntatore alla variabile che memorizzerà il numero di risultati trovati.
 */
void cerca_lezioni_per_data(FILE *file_lezioni, int giorno, int mese, int anno,
		lezione_t **risultati, int *num_risultati) {
	lezione_t lezione_corrente;
	int capacity = 10;
	int count = 0;

	*risultati = malloc(capacity * sizeof(lezione_t));

	rewind(file_lezioni);

	while (fread(&lezione_corrente, sizeof(lezione_t), 1, file_lezioni) == 1) {
		if (!lezione_corrente.cancellato) {
			if (lezione_corrente.data.giorno == giorno
					&& lezione_corrente.data.mese == mese
					&& lezione_corrente.data.anno == anno) {

				if (count >= capacity) {
					capacity *= 2;
					lezione_t *temp = realloc(*risultati,
							capacity * sizeof(lezione_t));
					if (temp != NULL) {
						*risultati = temp;
					} else {
						printf("Errore nella riallocazione della memoria.\n");
						return;
					}
				}
				(*risultati)[count] = lezione_corrente;
				count++;
			}
		}
	}
	*num_risultati = count;
}

/**
 * @brief Converte una data in numero di giorni trascorsi dall'inizio dell'anno.
 *
 * Calcola il numero di giorni a partire dal primo giorno dell'anno, ignorando gli anni bisestili.
 *
 * @param data La struttura contenente giorno, mese e anno.
 * @return int Il numero di giorni trascorsi dall'inizio dell'anno.
 */
int data_to_giorni(data_t data) {
	int giorni_in_mese[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 }; // Giorni esatti per ogni mese
	int giorni_totali = 0;

	// Aggiungiamo i giorni degli anni precedenti
	giorni_totali += data.anno * 365;

	// Aggiungiamo i giorni dei mesi precedenti all'anno corrente
	for (int i = 0; i < data.mese - 1; i++) {
		giorni_totali += giorni_in_mese[i];
	}

	// Aggiungiamo i giorni nel mese corrente
	giorni_totali += data.giorno;

	return giorni_totali;
}


/**
 * @brief Cerca lezioni a partire da una data specifica.
 *
 * Cerca tutte le lezioni che si svolgono a partire da una data specifica (inclusa), ignorando i record cancellati.
 * I risultati vengono salvati in un array allocato dinamicamente. Se la memoria per l'array esaurisce,
 * viene riallocata dinamicamente per gestire un numero maggiore di lezioni.
 *
 * @param file_lezioni Il file binario contenente le lezioni.
 * @param giorno Il giorno di inizio della ricerca.
 * @param mese Il mese di inizio della ricerca.
 * @param anno L'anno di inizio della ricerca.
 * @param risultati Puntatore all'array dove memorizzare i risultati della ricerca.
 * @param num_risultati Puntatore alla variabile che memorizzerà il numero di risultati trovati.
 */
void cerca_lezioni_da_data(FILE *file_lezioni, int giorno, int mese, int anno,
		lezione_t **risultati, int *num_risultati) {
	lezione_t lezione_corrente;
	int capacity = 10;
	int count = 0;
	int errore_allocazione = 0; // Flag per gestire l'errore di allocazione
	data_t data_inizio = { giorno, mese, anno };

	*risultati = malloc(capacity * sizeof(lezione_t));

	// Controllo iniziale dell'allocazione della memoria
	if (*risultati != NULL) {
		rewind(file_lezioni);

		while (fread(&lezione_corrente, sizeof(lezione_t), 1, file_lezioni) == 1 && !errore_allocazione) {
			if (!lezione_corrente.cancellato) {
				int data_lezione = data_to_giorni(lezione_corrente.data);
				int data_inizio_giorni = data_to_giorni(data_inizio);

				if (data_lezione >= data_inizio_giorni) {
					// Raddoppia la capacità se necessario
					if (count >= capacity) {
						capacity *= 2;
						lezione_t *temp = realloc(*risultati, capacity * sizeof(lezione_t));
						if (temp != NULL) {
							*risultati = temp;
						} else {
							// Gestione dell'errore di allocazione
							printf("Errore nella riallocazione della memoria.\n");
							errore_allocazione = 1; // Imposta il flag di errore e continua il ciclo
						}
					}
					if (!errore_allocazione) {
						(*risultati)[count] = lezione_corrente;
						count++;
					}
				}
			}
		}
	} else {
		// Gestione dell'errore di allocazione della memoria
		printf("Errore nell'allocazione della memoria.\n");
	}

	*num_risultati = count;
}



/**
 * @brief Ricerca lezioni secondo diversi criteri.
 * @param file_lezioni Il file contenente le lezioni.
 * @param risultati Un array dinamico dove verranno memorizzati i risultati.
 * @param num_risultati Il numero di lezioni trovate.
 */
void ricerca_lezioni(FILE *file_lezioni, lezione_t **risultati,
		int *num_risultati) {
	int criterio;
	char input[MAX_STRING_LENGTH];
	int giorno, mese, anno;

	*num_risultati = 0; // Inizializziamo il numero di risultati a 0

	printf("Seleziona il criterio di ricerca:\n\n");
	printf("\t[1] - Nome e Cognome del tutor\n");
	printf("\t[2] - Materia\n");
	printf("\t[3] - Data specifica\n");
	printf("\t[4] - A partire da una determinata data\n");
	printf("Scelta: ");
	scanf("%d", &criterio);

	// Pulizia del buffer di input
	pulisci_buffer_input();

	if (criterio == 1) {
		char nome_cerca[MAX_STRING_LENGTH];
		char cognome_cerca[MAX_STRING_LENGTH];

		printf("Inserisci il nome del tutor (o parte di esso): ");
		fgets(nome_cerca, MAX_STRING_LENGTH, stdin);
		nome_cerca[strcspn(nome_cerca, "\n")] = '\0';
		stringa_to_lowercase(nome_cerca);

		printf("Inserisci il cognome del tutor (o parte di esso): ");
		fgets(cognome_cerca, MAX_STRING_LENGTH, stdin);
		cognome_cerca[strcspn(cognome_cerca, "\n")] = '\0';
		stringa_to_lowercase(cognome_cerca);

		cerca_lezioni_per_tutor(file_lezioni, nome_cerca, cognome_cerca,
				risultati, num_risultati);

	} else if (criterio == 2) {
		char materia_cerca[MAX_STRING_LENGTH];

		printf("Inserisci la materia (o parte di essa): ");
		fgets(materia_cerca, MAX_STRING_LENGTH, stdin);
		materia_cerca[strcspn(materia_cerca, "\n")] = '\0';
		stringa_to_lowercase(materia_cerca);

		cerca_lezioni_per_materia(file_lezioni, materia_cerca, risultati,
				num_risultati);

	} else if (criterio == 3) {
		printf("Inserisci la data (gg/mm/aaaa): ");
		fgets(input, sizeof(input), stdin);
		input[strcspn(input, "\n")] = '\0';

		if (estrai_data(input, &giorno, &mese, &anno)) {
			cerca_lezioni_per_data(file_lezioni, giorno, mese, anno, risultati,
					num_risultati);
		} else {
			printf("Data non valida.\n");
		}

	} else if (criterio == 4) {
		printf("Inserisci la data di inizio (gg/mm/aaaa): ");
		fgets(input, sizeof(input), stdin);
		input[strcspn(input, "\n")] = '\0';

		if (estrai_data(input, &giorno, &mese, &anno)) {
			cerca_lezioni_da_data(file_lezioni, giorno, mese, anno, risultati,
					num_risultati);
		} else {
			printf("Data non valida.\n");
		}

	} else {
		printf("Criterio non valido.\n");
	}
}



/**
 * @brief Ordina le lezioni in base alla data, in ordine crescente.
 *
 * Utilizza l'algoritmo di ordinamento Bubble Sort per ordinare le lezioni in base alla data.
 *
 * @param lezioni L'array delle lezioni da ordinare.
 * @param num_lezioni Il numero totale di lezioni nell'array.
 */
void ordina_lezioni_per_data(lezione_t *lezioni, int num_lezioni) {
	int i, j;
	int scambiato = 1;

	for (i = 0; i < num_lezioni - 1 && scambiato; i++) {
		scambiato = 0;
		for (j = 0; j < num_lezioni - i - 1; j++) {
			int data1 = data_to_giorni(lezioni[j].data);
			int data2 = data_to_giorni(lezioni[j + 1].data);

			if (data1 > data2) {
				lezione_t temp = lezioni[j];
				lezioni[j] = lezioni[j + 1];
				lezioni[j + 1] = temp;
				scambiato = 1;
			}
		}
	}
}

/**
 * @brief Ordina le lezioni in base al prezzo in ordine decrescente.
 *
 * Utilizza l'algoritmo di ordinamento Bubble Sort per ordinare le lezioni in base al prezzo.
 * in base al prezzo, disponendole dal prezzo più alto al più basso.

 *
 * @param lezioni L'array delle lezioni da ordinare.
 * @param num_lezioni Il numero totale di lezioni nell'array.
 */
void ordina_lezioni_per_prezzo_crescente(lezione_t *lezioni, int num_lezioni) {
	int i, j;
	int scambiato = 1;

	for (i = 0; i < num_lezioni - 1 && scambiato; i++) {
		scambiato = 0;
		for (j = 0; j < num_lezioni - i - 1; j++) {
			if (lezioni[j].prezzo > lezioni[j + 1].prezzo) {
				lezione_t temp = lezioni[j];
				lezioni[j] = lezioni[j + 1];
				lezioni[j + 1] = temp;
				scambiato = 1;
			}
		}
	}
}

/**
 * @brief Ordina le lezioni in base al prezzo in ordine decrescente.
 *
 * Utilizza l'algoritmo di ordinamento Bubble Sort per ordinare un array di lezioni
 * in base al prezzo, disponendole dal prezzo più basso al più alto.
 *
 * @param lezioni Array di lezioni da ordinare.
 * @param num_lezioni Il numero totale di lezioni nell'array.
 */
void ordina_lezioni_per_prezzo_decrescente(lezione_t *lezioni, int num_lezioni) {
	int i, j;
	int scambiato = 1;

	for (i = 0; i < num_lezioni - 1 && scambiato; i++) {
		scambiato = 0;
		for (j = 0; j < num_lezioni - i - 1; j++) {
			if (lezioni[j].prezzo < lezioni[j + 1].prezzo) {
				lezione_t temp = lezioni[j];
				lezioni[j] = lezioni[j + 1];
				lezioni[j + 1] = temp;
				scambiato = 1;
			}
		}
	}
}

/**
 * @brief Gestisce l'ordinamento delle lezioni trovate in base alla scelta dell'utente.
 *
 * L'utente può scegliere di ordinare le lezioni trovate per data o per prezzo, in ordine crescente o decrescente.
 *
 * @param risultati L'array di lezioni da ordinare.
 * @param num_risultati Il numero totale di lezioni nell'array.
 */
void gestisci_ordinamento(lezione_t *risultati, int num_risultati) {
	char scelta[2];

	if (num_risultati > 0) {
		printf("Vuoi ordinare i risultati?\n\n");
		printf("\t[1] - Per data\n");
		printf("\t[2] - Per prezzo crescente\n");
		printf("\t[3] - Per prezzo decrescente\n");
		printf("\tQualsiasi altro tasto per non ordinare): ");
		fgets(scelta, sizeof(scelta), stdin);

		if (scelta[0] == '1') {
			ordina_lezioni_per_data(risultati, num_risultati);
		} else if (scelta[0] == '2') {
			ordina_lezioni_per_prezzo_crescente(risultati, num_risultati);
		} else if (scelta[0] == '3') {
			ordina_lezioni_per_prezzo_decrescente(risultati, num_risultati);
		}
	}
}

/**
 * @brief Visualizza i risultati delle lezioni trovate.
 *
 * Stampa una tabella con i dettagli delle lezioni trovate. Se non ci sono lezioni,
 * viene stampato un messaggio che informa l'utente che non sono stati trovati risultati.
 *
 * Mostra solo le lezioni che non sono già prenotate.
 *
 * @param risultati Array delle lezioni trovate.
 * @param num_risultati Numero di lezioni trovate e presenti nell'array.
 */
void visualizza_risultati(lezione_t *risultati, int num_risultati) {
    int lezioni_mostrate = 0;  // Contatore per verificare se sono state mostrate lezioni

    printf("\n--- Risultati della ricerca (solo lezioni non prenotate) ---\n");
    printf("%-15s | %-21s | %-17s | %-15s | %-10s | %-10s | %-9s\n",
           "Codice Lezione", "Tutor", "Materia", "Data", "Orario",
           "Prezzo", "Prenotata");
    printf(
           "----------------+-----------------------+-------------------+-----------------+------------+------------+-----------\n");

    for (int i = 0; i < num_risultati; i++) {
        lezione_t lezione = risultati[i];

        // Mostra solo lezioni non prenotate
        if (!lezione.prenotata) {
            char tutor[40];
            snprintf(tutor, sizeof(tutor), "%s %s", lezione.tutor.nome, lezione.tutor.cognome);

            printf("%-15d | %-21s | %-17s | %02d/%02d/%d      | %02d:%02d      | %-10.2f | %-9s\n",
                   lezione.codice_lezione, tutor, lezione.materia,
                   lezione.data.giorno, lezione.data.mese, lezione.data.anno,
                   lezione.orario.ore, lezione.orario.minuti, lezione.prezzo,
                   lezione.prenotata ? "Sì" : "No");
            lezioni_mostrate++;
        }
    }

    // Se non ci sono lezioni non prenotate, mostra un messaggio
    if (lezioni_mostrate == 0) {
        printf("Nessuna lezione non prenotata trovata con i criteri specificati.\n");
    }
    printf("\n");
}


/**
 * @brief Gestisce la ricerca, l'ordinamento e la prenotazione delle lezioni.
 *
 * Questa funzione permette di eseguire la ricerca delle lezioni in base a criteri
 * definiti dall'utente, ordinare i risultati e visualizzarli. Inoltre, permette
 * all'utente di prenotare una lezione dopo la ricerca.
 *
 * @param file_lezioni Puntatore al file binario contenente le lezioni.
 */
void gestisci_ricerca_e_ordinamento(FILE *file_lezioni) {
	lezione_t *risultati = NULL;
	int num_risultati = 0;

	ricerca_lezioni(file_lezioni, &risultati, &num_risultati);

	if (num_risultati > 0) {
		gestisci_ordinamento(risultati, num_risultati);
		visualizza_risultati(risultati, num_risultati);

		// Chiedi all'utente se vuole prenotare una lezione
		char scelta_prenotazione[4];
		printf("\nVuoi prenotare una lezione? (sì/no): ");
		fgets(scelta_prenotazione, sizeof(scelta_prenotazione), stdin);
		scelta_prenotazione[strcspn(scelta_prenotazione, "\n")] = '\0';
		stringa_to_lowercase(scelta_prenotazione);

		if (strcmp(scelta_prenotazione, "sì") == 0
				|| strcmp(scelta_prenotazione, "si") == 0) {
			prenota_lezione(file_lezioni);
		}
	} else {
		printf("\nNessuna lezione trovata con i criteri specificati.\n");
	}

	// Libera la memoria allocata
	if (risultati != NULL) {
		free(risultati);
	}
}

