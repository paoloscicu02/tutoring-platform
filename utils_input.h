#ifndef UTILS_INPUT_H
#define UTILS_INPUT_H

/**
 * @file utils_input.h
 * @brief Header delle funzioni per la gestione degli input.
 *
 * Questo file contiene le dichiarazioni delle funzioni che permettono la gestione
 * degli input dell'utente, come la pulizia del buffer, la lettura delle scelte e
 * l'attesa di un tasto per continuare.
 */

/**
 * @brief Pulisce il buffer di input.
 *
 * Questa funzione viene utilizzata per svuotare il buffer di input, eliminando
 * i caratteri rimanenti nel buffer fino a quando non viene trovato un '\n' o EOF.
 */
void pulisci_buffer_input();

/**
 * @brief Legge la scelta dell'utente.
 *
 * Questa funzione legge un singolo carattere dall'input dell'utente e pulisce
 * il buffer dopo la lettura.
 *
 * @return Il carattere scelto dall'utente.
 */
char leggi_scelta();

/**
 * @brief Mostra un messaggio e attende l'input dell'utente per continuare.
 *
 * Visualizza un messaggio che chiede all'utente di premere un tasto per
 * continuare, quindi attende effettivamente un input.
 */
void premi_un_tasto_per_continuare();

#endif // UTILS_INPUT_H
