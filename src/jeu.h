#pragma once
#define MAX_COMMAND 256
#define FIRST_CARD 0
#define PREMIER_JOUEUR 1
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "podium.h"
#include "cartes.h"
#include "joueur.h"
#include "partie.h"
#include "ordres.h"

/**
 * @brief Structure principale du jeu contenant tous les éléments
 */
typedef struct
{
     Podium podium_rouge; /**< Podium rouge pour les animaux */
     Podium podium_bleu; /**< Podium bleu pour les animaux */
     Cartes pioche; /**< Pioche de cartes */
     Cartes defausse; /**< Défausse de cartes */
     Joueurs tab_joueurs; /**< Tableau des joueurs */
     Ordres ordres; /**< Ordres autorisés */
     int current_id; /**< ID du joueur actuel */
} Jeu;

/**
 * @brief Initialise une nouvelle partie de jeu
 * @param jeu Pointeur vers la structure Jeu à initialiser
 */
void initJeu(Jeu *jeu);

/**
 * @brief Lit les noms des joueurs depuis l'entrée
 * @param jeu Pointeur vers la structure Jeu
 */
void lireNomsJoueurs(Jeu *jeu);

/**
 * @brief Joue un tour de jeu pour le joueur actuel
 * @param jeu Pointeur vers la structure Jeu
 * @return 1 si le tour a réussi, 0 si échec
 */
int jouerTour(Jeu *jeu);

/**
 * @brief Vérifie si le tour joué est valide selon les règles
 * @param carte Pointeur vers la carte jouée
 * @param podium_rouge Pointeur vers le podium rouge
 * @param podium_bleu Pointeur vers le podium bleu
 * @param joueur Pointeur vers le joueur qui joue
 */
void verifieSiLeTourEstValide(Carte *carte, Podium *podium_rouge, Podium *podium_bleu, Joueur *joueur);
