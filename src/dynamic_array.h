#pragma once
#include <stdlib.h>

/**
 * @brief Structure représentant un tableau dynamique générique
 */
typedef struct
{
    void *data; /**< Pointeur vers les données */
    int size; /**< Nombre d'éléments actuels */
    int capacity; /**< Capacité maximale du tableau */
    size_t element_size; /**< Taille d'un élément en octets */
} DynamicArray;

/**
 * @brief Crée un nouveau tableau dynamique
 * @param element_size Taille d'un élément en octets
 * @param initial_capacity Capacité initiale du tableau
 * @return Pointeur vers le tableau dynamique créé
 */
DynamicArray *dynamicArrayCreate(size_t element_size, int initial_capacity);

/**
 * @brief Détruit un tableau dynamique et libère la mémoire
 * @param array Pointeur vers le tableau à détruire
 */
void dynamicArrayDestroy(DynamicArray *array);

/**
 * @brief Ajoute un élément au tableau dynamique
 * @param array Pointeur vers le tableau dynamique
 * @param element Pointeur vers l'élément à ajouter
 */
void dynamicArrayAdd(DynamicArray *array, void *element);

/**
 * @brief Récupère un élément à un index donné
 * @param array Pointeur vers le tableau dynamique
 * @param index Index de l'élément à récupérer
 * @return Pointeur vers l'élément à l'index spécifié
 */
void *dynamicArrayGet(DynamicArray *array, int index);

/**
 * @brief Supprime le dernier élément du tableau
 * @param array Pointeur vers le tableau dynamique
 */
void dynamicArrayRemoveLast(DynamicArray *array);

/**
 * @brief Retourne la taille actuelle du tableau
 * @param array Pointeur vers le tableau dynamique
 * @return Nombre d'éléments dans le tableau
 */
int dynamicArraySize(DynamicArray *array);
