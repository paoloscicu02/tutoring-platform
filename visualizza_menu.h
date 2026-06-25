#ifndef VISUALIZZA_MENU_H
#define VISUALIZZA_MENU_H

#include <stdio.h>

/**
 * @file visualizza_menu.h
 * @brief Header per la gestione dei menu della piattaforma.
 *
 * Contiene le dichiarazioni delle funzioni necessarie per visualizzare
 * il menu principale e i sottomenù per tutor e studenti.
 */

/**
 * @brief Gestisce il menu principale della piattaforma.
 *
 * Mostra il menu principale dove gli utenti possono scegliere
 * di accedere come tutor, studente o uscire dal programma.
 *
 * @param file_tutor Il file binario contenente i dati dei tutor.
 * @param file_lezioni Il file binario contenente i dati delle lezioni.
 */
void visualizza_menu(FILE *file_tutor, FILE *file_lezioni);

/**
 * @brief Gestisce il menu per i tutor.
 *
 * Mostra il menu dedicato ai tutor, permettendo di visualizzare,
 * aggiungere, modificare o eliminare i profili tutor. Include anche
 * opzioni per la gestione delle lezioni.
 *
 * @param file_tutor Il file binario contenente i dati dei tutor.
 * @param file_lezioni Il file binario contenente i dati delle lezioni.
 */
void gestisci_menu_tutor(FILE *file_tutor, FILE *file_lezioni);

/**
 * @brief Gestisce il menu per gli studenti.
 *
 * Permette agli studenti di visualizzare le lezioni disponibili, cercare
 * lezioni in base a determinati criteri e prenotare una lezione.
 *
 * @param file_lezioni Il file binario contenente i dati delle lezioni.
 */
void gestisci_menu_studente(FILE *file_lezioni);

#endif // VISUALIZZA_MENU_H
