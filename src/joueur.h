#pragma once
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "dynamic_array.h"
#define MAX_NOM_JOUEUR 3

/**
 * @brief Structure représentant un joueur
 */
typedef struct
{
     char nom[MAX_NOM_JOUEUR]; /**< Nom du joueur */
     int id; /**< Identifiant unique du joueur */
     int score; /**< Score du joueur */
} Joueur;

/**
 * @brief Structure représentant une collection de joueurs
 */
typedef struct
{
     DynamicArray *joueurs; /**< Tableau dynamique de joueurs */
} Joueurs;

/**
 * @brief Initialise une collection de joueurs vide
 * @param joueurs Pointeur vers la collection de joueurs à initialiser
 */
void init_joueurs(Joueurs *joueurs);

/**
 * @brief Ajoute un joueur à la collection
 * @param joueurs Pointeur vers la collection de joueurs
 * @param nom Nom du joueur à ajouter
 */
void add_joueur(Joueurs *joueurs, char *nom);

/**
 * @brief Supprime un joueur de la collection
 * @param joueurs Pointeur vers la collection de joueurs
 * @param joueur Pointeur vers le joueur à supprimer
 */
void remove_joueur(Joueurs *joueurs, Joueur *joueur);

/**
 * @brief Récupère un joueur à un index donné
 * @param joueurs Pointeur vers la collection de joueurs
 * @param index Index du joueur à récupérer
 * @return Joueur à l'index spécifié
 */
Joueur getJoueur(Joueurs *joueurs, int index);

/**
 * @brief Compte le nombre de joueurs dans la collection
 * @param joueurs Pointeur vers la collection de joueurs
 * @return Nombre de joueurs
 */
int nbJoueurs(Joueurs *joueurs);
