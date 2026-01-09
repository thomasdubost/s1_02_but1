#pragma once
#define MAX_ORDRES 5
#define MAX_NOM_ORDRE 3
#include <stdio.h>
#include <string.h>
#include "dynamic_array.h"

/**
 * @brief Structure représentant les ordres autorisés dans le jeu
 */
typedef struct
{
     char ordres[MAX_ORDRES][MAX_NOM_ORDRE]; /**< Tableau des ordres autorisés */
     int nb_ordres; /**< Nombre d'ordres autorisés */
} Ordres;

/**
 * @brief Initialise la structure des ordres
 * @param ordres Pointeur vers la structure Ordres à initialiser
 */
void initOrdres(Ordres *ordres);

/**
 * @brief Vérifie si un ordre est autorisé
 * @param ordres Pointeur vers la structure des ordres
 * @param ordre Ordre à vérifier
 * @return 1 si autorisé, 0 sinon
 */
int isOrdreAutorise(Ordres *ordres, char *ordre);

/**
 * @brief Affiche les ordres disponibles
 * @param ordres Pointeur vers la structure des ordres
 */
void afficherOrdresDisponibles(Ordres *ordres);
