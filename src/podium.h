#pragma once
#define SIZE_PODIUM 3
#define MAX_ANIMAL_NAME 20
#include <stdio.h>
#include <string.h>
#include "dynamic_array.h"

/**
 * @brief Type représentant un nom d'animal
 */
typedef char Animal[MAX_ANIMAL_NAME];

/**
 * @brief Structure représentant un podium d'animaux
 */
typedef struct
{
     DynamicArray *animals; /**< Tableau dynamique d'animaux */
} Podium;

/**
 * @brief Initialise un podium vide
 * @param podium Pointeur vers le podium à initialiser
 */
void initPodium(Podium *podium);

/**
 * @brief Ajoute un animal au podium
 * @param podium Pointeur vers le podium
 * @param animal Nom de l'animal à ajouter
 */
void addAnimal(Podium *podium, char *animal);

/**
 * @brief Récupère le premier animal du podium
 * @param podium Pointeur vers le podium
 * @return Pointeur vers le nom du premier animal
 */
char *getFirstAnimal(Podium *podium);

/**
 * @brief Récupère le dernier animal du podium
 * @param podium Pointeur vers le podium
 * @return Pointeur vers le nom du dernier animal
 */
char *getLastAnimal(Podium *podium);

/**
 * @brief Déplace un animal d'un podium à un autre
 * @param src Pointeur vers le podium source
 * @param dest Pointeur vers le podium destination
 */
void moveAnimal(Podium *src, Podium *dest);

/**
 * @brief Échange les animaux entre deux podiums
 * @param podium1 Pointeur vers le premier podium
 * @param podium2 Pointeur vers le deuxième podium
 */
void swapAnimal(Podium *podium1, Podium *podium2);

/**
 * @brief Affiche l'animal au sommet du podium
 * @param podium Pointeur vers le podium
 */
void topAnimal(Podium *podium);

/**
 * @brief Compare deux podiums
 * @param podium_actuel Pointeur vers le podium actuel
 * @param podium_carte Pointeur vers le podium de la carte
 * @return 1 si identiques, 0 sinon
 */
int comparePodiums(Podium *podium_actuel, Podium *podium_carte);

/**
 * @brief Affiche le contenu du podium
 * @param podium Pointeur vers le podium à afficher
 */
void afficherPodium(Podium *podium);
