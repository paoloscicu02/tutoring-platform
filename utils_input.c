/**
 * @file utils_input.c
 * @brief Implementazione delle funzioni utili per la gestione degli input da tastiera.
 *
 * Questo file contiene le funzioni per la pulizia del buffer, la lettura
 * dell'input dell'utente e la gestione dell'attesa per continuare.
 */

#include <stdio.h>
#include "utils_input.h"

/**
 * @brief Pulisce il buffer di input.
 *
 * Questa funzione viene utilizzata per svuotare il buffer di input, eliminando
 * i caratteri rimanenti nel buffer fino a quando non viene trovato un '\n' o EOF.
 */
void pulisci_buffer_input() {
	int c;
	while ((c = getchar()) != '\n' && c != EOF)
		;
}

/**
 * @brief Legge la scelta dell'utente e valida l'input
 *
 * Questa funzione legge un intero input dall'utente. Se l'input è lungo più di un carattere,
 * viene trattato come input errato e viene mostrato un messaggio di errore.
 *
 * @return char La scelta valida dell'utente (un solo carattere)
 */
char leggi_scelta() {
    char scelta[10];  // Usa un buffer più grande per catturare input più lunghi
    fgets(scelta, sizeof(scelta), stdin);

    // Rimuove il carattere di newline, se presente
    scelta[strcspn(scelta, "\n")] = '\0';
    // Se l'input ha più di un carattere, considera l'input non valido
    if (strlen(scelta) != 1) {
        return '0';  // Ritorna '0' come indicazione di scelta errata
    }

    return scelta[0];  // Ritorna il primo carattere come scelta valida
}


/**
 * @brief Mostra un messaggio e attende l'input dell'utente per continuare.
 *
 * Visualizza un messaggio che chiede all'utente di premere un tasto per
 * continuare, quindi attende effettivamente un input.
 */
void premi_un_tasto_per_continuare() {
	printf("\nPremi un tasto per continuare...\n");
	pulisci_buffer_input();
	getchar();  // Aspetta effettivamente l'input
}
