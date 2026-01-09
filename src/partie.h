#pragma once
#include <string.h>
#include <stdio.h>
#include "joueur.h"
#include "podium.h"
#include "ordres.h"

/**
 * @brief Énumération pour les états de parsing de commande
 */
enum
{
     FIRST_LETTER, /**< Première lettre de la commande */
     SECOND_LETTER, /**< Deuxième lettre de la commande */
     END_OF_LINE /**< Fin de la ligne */
};

/**
 * @brief Parse une ligne de commande
 * @param command_line Ligne de commande à parser
 * @return Pointeur vers la commande parsée
 */
char *parseCommand(char *command_line);

/**
 * @brief Vérifie si c'est le tour du joueur
 * @param joueurs Pointeur vers la collection de joueurs
 * @param joueur Nom du joueur à vérifier
 * @param current_id ID du joueur actuel
 * @return 1 si c'est son tour, 0 sinon
 */
int assertItsYourTurn(Joueurs *joueurs, const char *joueur, int current_id);

/**
 * @brief Exécute un ordre sur les podiums
 * @param podium_rouge Pointeur vers le podium rouge
 * @param podium_bleu Pointeur vers le podium bleu
 * @param ordre Ordre à exécuter
 */
void executeOrdre(Podium *podium_rouge, Podium *podium_bleu, char *ordre);

/**
 * @brief Affiche l'état des podiums
 * @param saved_podium_rouge Pointeur vers le podium rouge sauvegardé
 * @param saved_podium_bleu Pointeur vers le podium bleu sauvegardé
 * @param podium_rouge Pointeur vers le podium rouge actuel
 * @param podium_bleu Pointeur vers le podium bleu actuel
 */
void afficherPodiums(Podium *saved_podium_rouge, Podium *saved_podium_bleu, Podium *podium_rouge, Podium *podium_bleu);

/**
 * @brief Gère un mouvement de jeu
 * @param command_line Ligne de commande du mouvement
 * @param joueurs Pointeur vers la collection de joueurs
 * @param podium_rouge Pointeur vers le podium rouge
 * @param podium_bleu Pointeur vers le podium bleu
 * @param current_id ID du joueur actuel
 * @param ordres Pointeur vers les ordres autorisés
 * @return 1 si mouvement valide, 0 sinon
 */
int handleMove(char *command_line, Joueurs *joueurs, Podium *podium_rouge, Podium *podium_bleu, int current_id, Ordres *ordres);

/**
 * @brief Affiche le résultat de la partie
 * @param joueurs Pointeur vers la collection de joueurs
 */
void afficherResultatPartie(Joueurs *joueurs);

