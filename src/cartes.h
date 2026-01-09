#pragma once
#define MAX_CARTES 24
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "podium.h"
#include "dynamic_array.h"

/**
 * @brief Structure représentant une carte du jeu
 */
typedef struct
{
     Podium rouge; /**< Podium rouge de la carte */
     Podium bleu; /**< Podium bleu de la carte */
} Carte;

/**
 * @brief Structure représentant une collection de cartes
 */
typedef struct
{
     DynamicArray *cartes; /**< Tableau dynamique de cartes */
}Cartes;

/**
 * @brief Initialise une pioche vide
 * @param cartes Pointeur vers la collection de cartes à initialiser
 */
void initPioche(Cartes *cartes);

/**
 * @brief Remplit la pioche avec toutes les cartes
 * @param cartes Pointeur vers la collection de cartes
 */
void remplirPioche(Cartes *cartes);

/**
 * @brief Initialise une défausse vide
 * @param cartes Pointeur vers la collection de cartes à initialiser
 */
void initDefausse(Cartes *cartes);

/**
 * @brief Ajoute une carte à la collection
 * @param cartes Pointeur vers la collection de cartes
 * @param carte Carte à ajouter
 */
void addCarte(Cartes *cartes, Carte carte);

/**
 * @brief Récupère une carte à un index donné
 * @param cartes Pointeur vers la collection de cartes
 * @param index Index de la carte à récupérer
 * @return Carte à l'index spécifié
 */
Carte getCarte(Cartes *cartes, int index);

/**
 * @brief Compte le nombre de cartes dans la collection
 * @param cartes Pointeur vers la collection de cartes
 * @return Nombre de cartes
 */
int nbCartes(Cartes *cartes);

/**
 * @brief Mélange les cartes de la collection
 * @param cartes Pointeur vers la collection de cartes à mélanger
 */
void melangerCartes(Cartes *cartes);

/**
 * @brief Tire une carte du dessus de la collection
 * @param cartes Pointeur vers la collection de cartes
 * @return Carte tirée
 */
Carte tirerCarte(Cartes *cartes);

